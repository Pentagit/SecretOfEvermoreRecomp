/*
 * $8F:9C24 companion_waypoint_prune_and_steer (knowledge/routines/companion_waypoint_prune_and_steer.md), RTL,
 * 16-bit A, X, Y on entry and exit (8-bit A inside).
 *
 * The follower's steering step. DP $4E = its follow record (the $3BC3.. breadcrumb block), DP $4C = its entity.
 *   - record +$3C12 bit 9: the step goes on at $8F:9DA6 (through the ROM, a tail);
 *   - else without bit 5: the entity's +$10 bit 11 is cleared, DP $46 / $48 = the record's target (+$3C1C / +$3C1E),
 *     and $8F:AB92 finishes (a tail);
 *   - else, when the breadcrumb FIFO is empty (record + 3 >= its +$3BFF end) or the entity's cell (+$62, x and y bytes)
 *     already is the next node's ($3BCC / $3BCD: the direction from the cell to it is 0): release, +$64 = 0 and +$10
 *     bit 11 cleared;
 *   - else steer: entity +$12 bit 2 set; DP $66 / $67 = the node's cell, DP $68 = its plane byte; DP $0E = the direction
 *     index from there to the next node ($8F:AA51); then $8F:9EC3 asks whether that one step is free:
 *       free: the aim is the next node's centre (cell x 16 + 8 via ROL/ASL with C set), minus the entity's position;
 *       blocked: the aim is the node's cell plus the offset of the blocked edge ($8F:9D8C / $8F:9D99, by DP $08, the
 *       way the stepper's step went);
 *     DP $12 / $13 = the aim (dx, dy, signed bytes). With DP $0E bit 1 clear (a straight direction): +$22 = the
 *     direction of the aim ($8F:AA51) and +$64 = the larger of |dx|, |dy| ($8F:A963) or, for a straight result, the
 *     byte the direction routine leaves; with bit 1 set (a diagonal): +$22 = the octant of the aim chosen by the
 *     compares below and +$64 = $8F:A97D's distance (straight octants) or |dx| (diagonal octants).
 * The octant compares are the asm's (unsigned CMP of |dy| and dx bytes), kept as they are.
 */

/*
 * Routine Rating & Verification:
 * - Target Routine:   companion_waypoint_prune_and_steer ($8F9C24) [RTL]
 * - Test Method:      G1 differential testing (trampoline + 4th MB bridge in snes9x / cpu65816)
 * - Initial ROM ASM:  226 instructions (474 bytes)
 * - Compiled C ASM:   2013 instructions [Calypsi 65816 -O1 --speed]
 * - Code Expansion:   8.9x instructions vs ROM
 * - ASM Closeness:    100% state parity per call (A, X, Y, S, D, DB, P, WRAM, I/O order match ROM)
 * - Rating Hash:      f74612cf5173a06d
 * - Rating Status:    VALID (unmodified since rating)
 */
#include "soe.h"
#include "soe_ram.h"

void direction_index_from_signed_byte_pair_bind(soe_regs r);
void companion_neighbor_cell_collision_test_bind(soe_regs r);
void elevation_vector_shear_step_bind(soe_regs r);
void elevation_manhattan_distance_eval_bind(soe_regs r);

#define REC_FLAGS        0x3C12u   /* + the follow record (DP $4E) */
#define REC_TARGET_X     0x3C1Cu
#define REC_TARGET_Y     0x3C1Eu
#define REC_FIFO_END     0x3BFFu
#define REC_NODE_CELL    0x3BC9u   /* the node the follower is on: cell x, y, plane */
#define REC_NODE_PLANE   0x3BCBu
#define REC_NEXT_X       0x3BCCu   /* the next node's cell */
#define REC_NEXT_Y       0x3BCDu
#define REC_HOLD         0x0200u
#define REC_STEERING     0x0020u

#define ENT_FLAGS        0x10u
#define ENT_STATE        0x12u
#define ENT_X            0x1Au
#define ENT_Y            0x1Cu
#define ENT_FACING       0x22u
#define ENT_CELL         0x62u
#define ENT_STEPS        0x64u
#define ENT_FOLLOWING    0xF7FFu   /* AND: clears +$10 bit 11 */
#define ENT_STEERING     0x04u     /* ORA into +$12 */

#define EDGE_OFFSET_X    0x8F9D8Cu /* by the stepper's way DP $08 */
#define EDGE_OFFSET_Y    0x8F9D99u

#define DP_ENTITY  0x4C
#define DP_RECORD  0x4E
#define DP_WAY     0x08
#define DP_DIR     0x0E
#define DP_AIM_X   0x12
#define DP_AIM_Y   0x13
#define DP_DIR_OUT 0x14
#define DP_CELL_X  0x66
#define DP_CELL_Y  0x67
#define DP_PLANE   0x68

static uint8_t lda8(soe_regs r, uint8_t v)
{
    soe_set_a8(r, v);
    soe_nz8(r, v);
    return v;
}

static void xba(soe_regs r)
{
    r->a = (uint16_t)(r->a << 8 | r->a >> 8);
    soe_nz8(r, (uint8_t)r->a);
}

static uint8_t asl8(soe_regs r, uint8_t v)
{
    soe_carry(r, (v & 0x80) != 0);
    v = (uint8_t)(v << 1);
    soe_nz8(r, v);
    return v;
}

static uint8_t rol8(soe_regs r, uint8_t v)
{
    uint8_t in = (r->p & SOE_C) ? 1u : 0u;

    soe_carry(r, (v & 0x80) != 0);
    v = (uint8_t)(v << 1 | in);
    soe_nz8(r, v);
    return v;
}

/** LDA; SEC; SBC: the signed byte to the next node on one axis. */
static uint8_t to_next(soe_regs r, uint8_t node, uint8_t from)
{
    lda8(r, node);
    soe_carry(r, true);
    return lda8(r, soe_sbc8(r, node, from));
}

/** LDA #octant (BRA $9D73). */
static uint8_t octant(soe_regs r, uint8_t v)
{
    return lda8(r, v);
}

SOE_BIND(companion_waypoint_prune_and_steer, 0x8F9C24, RTL)
{
    uint16_t rec, ent, a;
    uint8_t v, dir;

    SOE_AT(0x9C24);
    rec = DP16(r, DP_RECORD);
    r->x = rec;
    ent = DP16(r, DP_ENTITY);
    r->y = ent;
    a = ABSI16(r, REC_FLAGS, rec);
    r->a = a;
    soe_nz16(r, a);
    soe_bit_imm(r, a, REC_HOLD);
    if (a & REC_HOLD) {
        SOE_AT(0x9C30);
        soe_call_rtl(0x8F9DA6u, r);                          /* JMP $9DA6 */
        return;
    }
    SOE_AT(0x9C33);
    soe_bit_imm(r, a, REC_STEERING);
    if (!(a & REC_STEERING)) {
        SOE_AT(0x9C38);
        a = (uint16_t)(ABSI16(r, ENT_FLAGS, ent) & ENT_FOLLOWING);
        ABSI16(r, ENT_FLAGS, ent) = a;
        DP16(r, 0x46) = ABSI16(r, REC_TARGET_X, rec);
        a = ABSI16(r, REC_TARGET_Y, rec);
        DP16(r, 0x48) = a;
        r->a = a;
        soe_nz16(r, a);
        soe_call_rtl(0x8FAB92u, r);                          /* JMP $AB92 */
        return;
    }
    SOE_AT(0x9C4E);
    soe_carry(r, false);
    a = soe_adc16(r, rec, 0x0003);                           /* TXA; CLC; ADC #3 */
    r->a = a;
    soe_cmp16(r, a, ABSI16(r, REC_FIFO_END, rec));
    if (r->p & SOE_C) {
        SOE_AT(0x9C77);
        goto release;
    }
    SOE_AT(0x9C58);
    a = ABSI16(r, ENT_CELL, ent);
    r->a = a;
    soe_nz16(r, a);
    DP16(r, DP_AIM_X) = a;
    r->p |= SOE_M;                                           /* SEP #$20 */
    to_next(r, ABSI8(r, REC_NEXT_Y, rec), DP8(r, DP_AIM_Y));
    xba(r);
    to_next(r, ABSI8(r, REC_NEXT_X, rec), DP8(r, DP_AIM_X));
    direction_index_from_signed_byte_pair_bind(r);
    DP8(r, DP_DIR_OUT) = (uint8_t)r->a;
    xba(r);
    if ((uint8_t)r->a == 0) {
        SOE_AT(0x9C75);
        r->p &= (uint8_t)~SOE_M;                             /* REP #$20; falls into $9C77 */
        goto release;
    }

    /* steer */
    SOE_AT(0x9C86);
    v = lda8(r, (uint8_t)(ABSI8(r, ENT_STATE, ent) | ENT_STEERING));
    ABSI8(r, ENT_STATE, ent) = v;
    rec = DP16(r, DP_RECORD);
    r->x = rec;
    soe_nz16(r, rec);
    a = ABSI16(r, REC_NODE_CELL, rec);
    r->y = a;
    soe_nz16(r, a);
    DP16(r, DP_CELL_X) = a;
    DP8(r, DP_PLANE) = lda8(r, ABSI8(r, REC_NODE_PLANE, rec));
    to_next(r, ABSI8(r, REC_NEXT_Y, rec), DP8(r, DP_CELL_Y));
    xba(r);
    to_next(r, ABSI8(r, REC_NEXT_X, rec), DP8(r, DP_CELL_X));
    direction_index_from_signed_byte_pair_bind(r);
    DP8(r, DP_DIR) = (uint8_t)r->a;
    r->p &= (uint8_t)~SOE_M;                                 /* REP #$20 */
    a = (uint16_t)(r->a & 0x000E);
    r->a = a;
    soe_nz16(r, a);
    companion_neighbor_cell_collision_test_bind(r);          /* JSR $9EC3 */
    ent = DP16(r, DP_ENTITY);
    r->y = ent;
    soe_nz16(r, ent);
    if (!(r->p & SOE_C)) {
        /* free: the next node's centre */
        SOE_AT(0x9CB9);
        r->p |= SOE_M | SOE_C;                               /* SEP #$21 */
        rec = DP16(r, DP_RECORD);
        r->x = rec;
        soe_nz16(r, rec);
        v = lda8(r, ABSI8(r, REC_NEXT_Y, rec));
        v = rol8(r, v);
        v = asl8(r, v);
        v = asl8(r, v);
        v = asl8(r, v);
        soe_carry(r, true);
        v = lda8(r, soe_sbc8(r, v, ABSI8(r, ENT_Y, ent)));
        DP8(r, DP_AIM_Y) = v;
        xba(r);
        v = lda8(r, ABSI8(r, REC_NEXT_X, rec));
        v = rol8(r, v);                                      /* C from the SBC above */
        v = asl8(r, v);
        v = asl8(r, v);
        v = asl8(r, v);
        soe_carry(r, true);
        v = lda8(r, soe_sbc8(r, v, ABSI8(r, ENT_X, ent)));
        DP8(r, DP_AIM_X) = v;
        /* BRA $9D01 */
    } else {
        /* blocked: the node's cell and the blocked edge */
        uint16_t way;

        SOE_AT(0x9CDA);
        way = DP16(r, DP_WAY);
        r->x = way;
        soe_nz16(r, way);
        r->p |= SOE_M;                                       /* SEP #$20 */
        v = lda8(r, DP8(r, DP_CELL_Y));
        v = asl8(r, v);
        v = asl8(r, v);
        v = asl8(r, v);
        v = asl8(r, v);
        soe_carry(r, false);
        v = soe_adc8(r, v, ROM8(EDGE_OFFSET_Y + way));
        soe_carry(r, true);
        v = lda8(r, soe_sbc8(r, v, ABSI8(r, ENT_Y, ent)));
        DP8(r, DP_AIM_Y) = v;
        xba(r);
        v = lda8(r, DP8(r, DP_CELL_X));
        v = asl8(r, v);
        v = asl8(r, v);
        v = asl8(r, v);
        v = asl8(r, v);
        soe_carry(r, false);
        v = soe_adc8(r, v, ROM8(EDGE_OFFSET_X + way));
        soe_carry(r, true);
        v = lda8(r, soe_sbc8(r, v, ABSI8(r, ENT_X, ent)));
        DP8(r, DP_AIM_X) = v;
    }

    /* $9D01: face the aim */
    v = lda8(r, DP8(r, DP_DIR));
    soe_bit_imm(r, v, 0x02);                                 /* BIT #$02: a diagonal */
    if (!(v & 0x02)) {
        SOE_AT(0x9D07);
        lda8(r, DP8(r, DP_AIM_X));
        direction_index_from_signed_byte_pair_bind(r);
        ABSI8(r, ENT_FACING, ent) = (uint8_t)r->a;
        soe_bit_imm(r, (uint8_t)r->a, 0x02);
        if (!(r->a & 0x02)) {
            SOE_AT(0x9D19);
            xba(r);
        } else {
            SOE_AT(0x9D14);
            elevation_vector_shear_step_bind(r);             /* JSR $A963 */
        }
        ABSI8(r, ENT_STEPS, ent) = (uint8_t)r->a;
        r->p &= (uint8_t)~SOE_M;                             /* REP #$20 */
        return;
    }

    /* $9D20: a diagonal step: the octant of the aim (A low = dx, A high = dy) */
    SOE_AT(0x9D20);
    v = lda8(r, DP8(r, DP_AIM_X));
    if (v == 0) {
        SOE_AT(0x9D42);
        xba(r);
        if (!(r->a & 0x80)) { SOE_AT(0x9D3E); dir = octant(r, 0x08); }
        else { SOE_AT(0x9D45); dir = octant(r, 0x00); }
    } else if (!(v & 0x80)) {
        /* dx > 0 */
        SOE_AT(0x9D49);
        xba(r);
        v = (uint8_t)r->a;
        if (v == 0) { SOE_AT(0x9D61); dir = octant(r, 0x04); }
        else if (!(v & 0x80)) {
            SOE_AT(0x9D5B);
            soe_cmp8(r, v, DP8(r, DP_AIM_X));
            if (r->p & SOE_Z) { SOE_AT(0x9D69); dir = octant(r, 0x06); }
            else if (r->p & SOE_C) { SOE_AT(0x9D5F); SOE_AT(0x9D3E); dir = octant(r, 0x08); }
            else { SOE_AT(0x9D5F); SOE_AT(0x9D61); dir = octant(r, 0x04); }
        } else {
            SOE_AT(0x9D4E);
            v = lda8(r, (uint8_t)((v ^ 0xFF) + 1u));         /* EOR #$FF; INC A */
            soe_cmp8(r, v, DP8(r, DP_AIM_X));
            if (r->p & SOE_Z) { SOE_AT(0x9D65); dir = octant(r, 0x02); }
            else if (!(r->p & SOE_C)) { SOE_AT(0x9D55); SOE_AT(0x9D61); dir = octant(r, 0x04); }
            else { SOE_AT(0x9D55); SOE_AT(0x9D57); dir = octant(r, 0x00); }
        }
    } else {
        /* dx < 0 */
        SOE_AT(0x9D24);
        SOE_AT(0x9D26);
        xba(r);
        v = (uint8_t)r->a;
        if (v == 0) { SOE_AT(0x9D31); dir = octant(r, 0x0C); }
        else if (!(v & 0x80)) {
            SOE_AT(0x9D35);
            v = lda8(r, (uint8_t)((v ^ 0xFF) + 1u));
            soe_cmp8(r, v, DP8(r, DP_AIM_X));
            if (r->p & SOE_Z) { SOE_AT(0x9D6D); dir = octant(r, 0x0A); }
            else if (r->p & SOE_C) { SOE_AT(0x9D3C); SOE_AT(0x9D31); dir = octant(r, 0x0C); }
            else { SOE_AT(0x9D3C); SOE_AT(0x9D3E); dir = octant(r, 0x08); }
        } else {
            SOE_AT(0x9D29);
            SOE_AT(0x9D2B);
            soe_cmp8(r, v, DP8(r, DP_AIM_X));
            if (!(r->p & SOE_C)) { SOE_AT(0x9D45); dir = octant(r, 0x00); }
            else if (r->p & SOE_Z) { SOE_AT(0x9D2F); SOE_AT(0x9D71); dir = octant(r, 0x0E); }
            else { SOE_AT(0x9D2F); SOE_AT(0x9D31); dir = octant(r, 0x0C); }
        }
    }

    /* $9D73 */
    ABSI8(r, ENT_FACING, ent) = dir;
    soe_bit_imm(r, dir, 0x02);
    if (!(dir & 0x02)) {
        SOE_AT(0x9D7A);
        elevation_manhattan_distance_eval_bind(r);           /* JSR $A97D */
    } else {
        SOE_AT(0x9D7F);
        v = lda8(r, DP8(r, DP_AIM_X));
        if (!(v & 0x80)) {
            SOE_AT(0x9D86);
        } else {
            SOE_AT(0x9D83);
            lda8(r, (uint8_t)((uint8_t)(v - 1u) ^ 0xFF));    /* DEC A; EOR #$FF */
        }
    }
    ABSI8(r, ENT_STEPS, ent) = (uint8_t)r->a;
    r->p &= (uint8_t)~SOE_M;                                 /* REP #$20 */
    return;

release:
    {
        uint16_t e = DP16(r, DP_ENTITY);

        r->x = e;
        ABSI16(r, ENT_STEPS, e) = 0;                         /* STZ $64,x */
        a = (uint16_t)(ABSI16(r, ENT_FLAGS, e) & ENT_FOLLOWING);
        ABSI16(r, ENT_FLAGS, e) = a;
        r->a = a;
        soe_nz16(r, a);
    }
}
