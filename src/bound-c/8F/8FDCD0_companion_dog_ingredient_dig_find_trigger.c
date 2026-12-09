/*
 * $8F:DCD0 companion_dog_ingredient_dig_find_trigger (knowledge/routines/companion_dog_ingredient_dig_find_trigger.md),
 * RTL, 16-bit A, X, Y (8-bit A inside).
 *
 * Keeps the Dog's roam target, a metatile cell near it that the Dog may wander to (DB-relative, $7E from its caller):
 *   $1459 = a target is set, $145B = its cell's offset in the room grid ($7F:0000), $1453 / $1455 = its centre in
 *   pixels, $1457 = its plane (DP $44 from $8F:A933).
 * A cell qualifies by its collision word ($7F:0004 + the cell's metatile): bits 11-8 (the gate) not 0 and not 2, or
 * bits 11-8 = 0 with bit 15 set.
 *   1. With a target: it stays while its cell still qualifies and the Dog is within $7F pixels of it on both axes
 *      (|d| from the asm's DEC; EOR, CMP's N); then, when the Dog's +$78 is 9, nothing else happens. A target that no
 *      longer holds is dropped ($1459 = 0); a kept one with +$78 not 9 also draws a new candidate.
 *   2. A candidate: the random word & $1F0F gives dx 0..$F and dy 0..$1F; the cell = the Dog's cell (+$62 / +$63)
 *      + dx - 8, + dy / 2 - 8 (8-bit ADCs, the first with the generator's C), which must lie inside the room
 *      ($08EE x $08F0, unsigned); a cell that qualifies becomes the target.
 */

/*
 * Routine Rating & Verification:
 * - Target Routine:   companion_dog_ingredient_dig_find_trigger ($8FDCD0) [RTL]
 * - Test Method:      G1 differential testing (trampoline + 4th MB bridge in snes9x / cpu65816)
 * - Initial ROM ASM:  101 instructions (227 bytes)
 * - Compiled C ASM:   814 instructions [Calypsi 65816 -O1 --speed]
 * - Code Expansion:   8.1x instructions vs ROM
 * - ASM Closeness:    100% state parity per call (A, X, Y, S, D, DB, P, WRAM, I/O order match ROM)
 * - Rating Hash:      9787856794744dcb
 * - Rating Status:    VALID (unmodified since rating)
 */
#include "soe.h"
#include "soe_ram.h"

void spawn_eval_tile_plane_elevation_bind(soe_regs r);

#define CELL_METATILE      0x7F0000u   /* + the cell offset: the metatile */
#define METATILE_COLLISION 0x7F0004u   /* + the metatile: its collision word */
#define GATE_BITS          0x0F00u
#define GATE_TWO           0x0200u
#define OPEN_GROUND        0x8000u
#define NEAR               0x0080u
#define CANDIDATE_MASK     0x1F0Fu
#define CANDIDATE_BIAS     0xF8u       /* - 8 */

#define DOG                ENTITY_COMPANION_DOG_ADDR
#define ENT_X              0x1Au
#define ENT_Y              0x1Cu
#define ENT_CELL_X         0x62u
#define ENT_CELL_Y         0x63u
#define ENT_STATE_78       0x78u       /* 9: the target is kept as it is */

#define DP_CAND_X 0x12
#define DP_CAND_Y 0x13
#define DP_PLANE  0x44

/** LDA $7F0000,x; TAX; LDA $7F0004,x: the collision word of the cell. */
static uint16_t cell_word(soe_regs r, uint16_t cell)
{
    uint16_t metatile = LONG16(CELL_METATILE + cell), w;

    r->x = metatile;
    w = LONG16(METATILE_COLLISION + metatile);
    r->a = w;
    soe_nz16(r, w);
    return w;
}

/** |position - target| as the asm makes it (SEC; SBC; BPL; DEC; EOR #$FFFF), then CMP #$80: true when < $80 by N. */
static bool near(soe_regs r, uint16_t position, uint16_t target, bool vertical)
{
    uint16_t d;

    soe_carry(r, true);
    d = soe_sbc16(r, position, target);
    if (d & 0x8000) {                                        /* the join: the DEC is marked when it runs */
        if (vertical) SOE_AT(0xDD10); else SOE_AT(0xDCFE);
        d = (uint16_t)((d - 1u) ^ 0xFFFF);
    } else {
        if (vertical) SOE_AT(0xDD14); else SOE_AT(0xDD02);
    }
    r->a = d;
    soe_cmp16(r, d, NEAR);
    return (r->p & SOE_N) != 0;
}

SOE_BIND(companion_dog_ingredient_dig_find_trigger, 0x8FDCD0, RTL)
{
    uint16_t a, w, cell;
    uint8_t v;

    SOE_AT(0xDCD0);
    a = ABS16(r, DOG_ROAM_WAYPOINT_ACTIVE_ADDR);
    r->a = a;
    soe_nz16(r, a);
    if (a == 0) {
        SOE_AT(0xDD25);
        goto candidate;
    }
    SOE_AT(0xDCD5);
    cell = ABS16(r, DOG_ROAM_TARGET_TILE_INDEX_ADDR);
    w = cell_word(r, cell);
    soe_bit_imm(r, w, GATE_BITS);
    if (!(w & GATE_BITS)) {
        SOE_AT(0xDCF0);
        soe_bit_imm(r, w, OPEN_GROUND);
        if (!(w & OPEN_GROUND)) { SOE_AT(0xDD22); goto drop; }
        SOE_AT(0xDCF5);
    } else {
        SOE_AT(0xDCE6);
        w = (uint16_t)(w ^ GATE_TWO);
        r->a = w;
        soe_nz16(r, w);
        soe_bit_imm(r, w, GATE_BITS);
        if (w & GATE_BITS) goto drop;                        /* BRA $DD22 */
        SOE_AT(0xDCF5);
    }
    if (!near(r, ABS16(r, DOG + ENT_X), ABS16(r, DOG_ROAM_TARGET_X_ADDR), false)) { SOE_AT(0xDD22); goto drop; }
    SOE_AT(0xDD07);
    if (!near(r, ABS16(r, DOG + ENT_Y), ABS16(r, DOG_ROAM_TARGET_Y_ADDR), true)) { SOE_AT(0xDD22); goto drop; }
    SOE_AT(0xDD19);
    a = ABS16(r, DOG + ENT_STATE_78);
    r->a = a;
    soe_cmp16(r, a, 0x0009);
    if (a == 0x0009) return;
    SOE_AT(0xDD25);
    goto candidate;

drop:
    ABS16(r, DOG_ROAM_WAYPOINT_ACTIVE_ADDR) = 0;             /* STZ $1459, falls into $DD25 */

candidate:
    soe_call_rtl(0x80859Bu, r);                              /* random_number_generator */
    a = (uint16_t)(r->a & CANDIDATE_MASK);
    r->a = a;
    soe_nz16(r, a);
    DP16(r, DP_CAND_X) = a;
    r->p |= SOE_M;                                           /* SEP #$20 */
    v = ABS8(r, DOG + ENT_CELL_X);
    v = soe_adc8(r, v, DP8(r, DP_CAND_X));                   /* C from the generator */
    v = soe_adc8(r, v, CANDIDATE_BIAS);
    soe_set_a8(r, v);
    soe_cmp8(r, v, ABS8(r, ROOM_METATILE_WIDTH_ADDR));
    if (r->p & SOE_C) {
        SOE_AT(0xDD81);
        r->p &= (uint8_t)~(SOE_M | SOE_X);                   /* REP #$30 */
        return;
    }
    SOE_AT(0xDD3C);
    DP8(r, DP_CAND_X) = v;
    v = DP8(r, DP_CAND_Y);
    soe_carry(r, (v & 1) != 0);                              /* LSR A */
    v = (uint8_t)(v >> 1);
    v = soe_adc8(r, v, ABS8(r, DOG + ENT_CELL_Y));
    v = soe_adc8(r, v, CANDIDATE_BIAS);
    soe_set_a8(r, v);
    soe_cmp8(r, v, ABS8(r, ROOM_METATILE_HEIGHT_ADDR));
    if (r->p & SOE_C) {
        SOE_AT(0xDD81);
        r->p &= (uint8_t)~(SOE_M | SOE_X);
        return;
    }
    SOE_AT(0xDD4B);
    DP8(r, DP_CAND_Y) = v;
    r->a = (uint16_t)((uint16_t)v << 8 | (r->a >> 8));       /* XBA */
    soe_set_a8(r, ABS8(r, ROOM_METATILE_WIDTH_ADDR));        /* LDA $08EE */
    r->p &= (uint8_t)~(SOE_M | SOE_X | SOE_C);               /* REP #$31 */
    soe_io_write16(0x004202, r->a);                          /* the width x the row */
    a = (uint16_t)(DP16(r, DP_CAND_X) & 0x00FF);
    a = soe_adc16(r, a, soe_io_read16(0x004216));
    soe_carry(r, (a & 0x8000) != 0);                         /* ASL A */
    cell = (uint16_t)(a << 1);
    r->y = cell;                                             /* TAX; TAY */
    w = cell_word(r, cell);
    soe_bit_imm(r, w, GATE_BITS);
    if (!(w & GATE_BITS)) {
        SOE_AT(0xDD7B);
        soe_bit_imm(r, w, OPEN_GROUND);
        if (!(w & OPEN_GROUND)) return;                      /* $DD80 */
        SOE_AT(0xDD84);
    } else {
        SOE_AT(0xDD71);
        w = (uint16_t)(w ^ GATE_TWO);
        r->a = w;
        soe_nz16(r, w);
        soe_bit_imm(r, w, GATE_BITS);
        if (w & GATE_BITS) return;                           /* BRA $DD80 */
        SOE_AT(0xDD84);
    }

    /* the new target */
    ABS16(r, DOG_ROAM_TARGET_TILE_INDEX_ADDR) = cell;
    soe_carry(r, true);
    a = (uint16_t)((uint16_t)((DP16(r, DP_CAND_X) & 0x00FF) << 1 | 1u) << 3);   /* SEC; ROL; ASL x3 */
    r->x = a;
    ABS16(r, DOG_ROAM_TARGET_X_ADDR) = a;
    a = (uint16_t)((uint16_t)((DP16(r, DP_CAND_Y) & 0x00FF) << 1 | 1u) << 3);
    soe_carry(r, false);                                     /* the last ASL shifts out a 0 */
    soe_nz16(r, a);
    r->a = a;
    r->y = a;
    ABS16(r, DOG_ROAM_TARGET_Y_ADDR) = a;
    spawn_eval_tile_plane_elevation_bind(r);                 /* X, Y = the centre: DP $44 = the plane */
    ABS16(r, DOG_ROAM_TARGET_PLANE_ADDR) = DP16(r, DP_PLANE);
    r->a = 0x0001;
    soe_nz16(r, 0x0001);
    ABS16(r, DOG_ROAM_WAYPOINT_ACTIVE_ADDR) = 0x0001;
}
