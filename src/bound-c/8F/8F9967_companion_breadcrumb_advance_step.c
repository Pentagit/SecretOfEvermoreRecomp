/*
 * $8F:9967 companion_breadcrumb_advance_step (knowledge/routines/companion_breadcrumb_advance_step.md), RTL, 16-bit A and X.
 *
 * A follower walks the leader's trail of breadcrumbs: 3-byte nodes (position x and y bytes, then the layer) in the
 * follower's list record X = DP $4E, from $3BC9 + X up to the list end rec[$3BFF]. rec[$3C01], the anchor, is the
 * offset Y of the node the follower is heading for. Each pass of this routine:
 *
 *   1. keeps the anchor at least two nodes into the list (X + 6) and stops when it reaches the end: rec[$3C10] =
 *      $FFFF, A = $FFFF;
 *   2. aims three headings, each the 16-way direction from one node toward the next older one, with its distance
 *      in the high byte ($8F:AA51 on the two byte deltas, turned round with EOR #$08) and that node's position copied
 *      beside it:
 *        rec[$3C0E] = node Y-6 toward Y-3, target rec[$3C06..$3C08] = node Y-6;
 *        rec[$3C0C] = node Y-9 toward Y-6, target rec[$3C03..$3C05] = node Y-9 (0 while the anchor is at X + 6);
 *        rec[$3C10] = node Y toward Y-3,   target rec[$3C09..$3C0B] = node Y;
 *      a heading of distance 0 (two nodes on the same spot) deletes a node ($8F:9E49) and starts over;
 *   3. compares the headings: when the trail ahead bends back by less than the steps tested at $9A40, the node is
 *      dropped and the pass starts over; when the old and new headings agree (bit 3 of the turn, $9A6C) and the
 *      distances are 0, the anchor moves one node on and the pass starts over;
 *   4. otherwise sets the two steering bits of rec[$3C12] (bit 7, bit 6, or neither) from the parity of the three
 *      directions and returns.
 *
 * The loop ends: every restart moves the anchor on or deletes a node. The head $9967 is a SOE_AT_LOOP (one pass
 * with node deletes can take 30,000 clocks: the recomp may hand the rest to the ROM there). Bits 7 and 6 of rec[$3C12] are read by the
 * follower's steering; which side each means is not proven yet.
 *
 * Leaves 16-bit A (high byte: the distance of the new heading, on the steering returns), X = DP $4E, Y = the
 * anchor; N Z from the last 8-bit AND or the LDA #$FFFF, C and V from the turn's SBC (or the end test's CMP and ADC).
 * DP $12 holds the turn between the old and new heading (bits 1-3). The three PHA / PLA pairs leave the low delta below S.
 */

/*
 * Routine Rating & Verification:
 * - Target Routine:   companion_breadcrumb_advance_step ($8F9967) [RTL]
 * - Test Method:      G1 differential testing (trampoline + 4th MB bridge in snes9x / cpu65816)
 * - Initial ROM ASM:  159 instructions (351 bytes)
 * - Compiled C ASM:   1135 instructions [Calypsi 65816 -O1 --speed]
 * - Code Expansion:   7.1x instructions vs ROM
 * - ASM Closeness:    100% state parity per call (A, X, Y, S, D, DB, P, WRAM, I/O order match ROM)
 * - Rating Hash:      1c469046fe623d14
 * - Rating Status:    VALID (unmodified since rating)
 */
#include "soe.h"
#include "soe_ram.h"

void direction_index_from_signed_byte_pair_bind(soe_regs r);
void companion_breadcrumb_fifo_delete_node_bind(soe_regs r);

/* A node of the trail, `back` nodes before the anchor Y (3 bytes each): bytes x, y, then the layer. */
#define NODE(back) (COMPANION_WAYPOINTS_BUF_ADDR - 3u * (back))

/* The follower record's fields (indexed by X). A heading word is the direction (low byte) and its distance. */
#define REC_HEADING_DIST     (COMPANION_HEADING_DIR_ADDR + 1u)
#define REC_SUB_HEADING_DIST (COMPANION_SUB_HEADING_ADDR + 1u)
#define REC_NEXT_TARGET      0x3C09u   /* node Y: x, y bytes */
#define REC_NEXT_HEADING     COMPANION_STEP_COUNT_ADDR    /* $FFFF: the trail has ended */

#define DP_TURN 0x12                   /* the turn from the old heading to the new one, bits 1-3 */

#define TURN_SMALL_MASK   0x06u        /* bits the turn must have, else the node behind is dropped */
#define TURN_OPPOSITE_BIT 0x08u
#define STEER_BIT_7       0x80u
#define STEER_BIT_6       0x40u

/*
 * One heading: LDA from,y; STA target,x; SEP; SEC; SBC back,y; XBA; SEC; SBC back+1,y; XBA; PHA; LDA from+2,y;
 * STA target+2,x; PLA; JSL $8F:AA51; EOR #$08; REP #$20; STA heading,x; XBA.
 * @param from    the node whose position is copied and aimed from
 * @param back    the node aimed at (the deltas are from - back, the direction is turned round)
 * @param target  the record field that gets the node's position (word) and layer (byte)
 * @param heading the record field that gets the direction and distance word
 * @param push_pc the PHA's address
 * @return the distance is not 0 (Z of the XBA). A = direction << 8 | distance, 16-bit.
 */
static inline bool breadcrumb_heading(soe_regs r, uint16_t x, uint16_t y, uint16_t from, uint16_t back,
                                      uint16_t target, uint16_t heading, uint16_t push_pc)
{
    uint16_t pos = ABSI16(r, from, y);
    uint8_t dx, dy, dir, dist;

    ABSI16(r, target, x) = pos;
    r->p |= SOE_M | SOE_C;
    dx = soe_sbc8(r, (uint8_t)pos, ABSI8(r, back, y));
    soe_carry(r, true);
    dy = soe_sbc8(r, (uint8_t)(pos >> 8), ABSI8(r, back + 1u, y));
    SOE_PUSH(push_pc, dx);
    ABSI8(r, target + 2u, x) = ABSI8(r, from + 2u, y);
    soe_nz8(r, dx);                                          /* PLA */
    r->a = (uint16_t)((uint16_t)dy << 8 | dx);
    direction_index_from_signed_byte_pair_bind(r);
    dir = (uint8_t)((uint8_t)r->a ^ 0x08);
    dist = (uint8_t)(r->a >> 8);
    r->p &= (uint8_t)~SOE_M;
    ABSI16(r, heading, x) = (uint16_t)((uint16_t)dist << 8 | dir);
    r->a = (uint16_t)((uint16_t)dir << 8 | dist);           /* XBA */
    soe_nz8(r, dist);
    return dist != 0;
}

/* Y back by one node (DEY x3), N Z of the last DEY. */
static inline uint16_t node_before(soe_regs r, uint16_t y)
{
    y = (uint16_t)(y - 3u);
    r->y = y;
    soe_nz16(r, y);
    return y;
}

SOE_BIND(companion_breadcrumb_advance_step, 0x8F9967, RTL)
{
    for (;;) {
        SOE_AT_LOOP(0x9967, r);                              /* every restart: the registers are the asm's here */
        uint16_t x = DP16(r, 0x4E), y, a;
        uint8_t turn, v;
        bool steer;

        /* 1. the anchor: at least two nodes in, and not at the end */
        r->x = x;
        soe_carry(r, false);
        a = soe_adc16(r, x, 0x0003);
        soe_cmp16(r, a, ABSI16(r, COMPANION_ANCHOR_ADDR, x));
        if (r->p & SOE_C) {
            ABSI16(r, COMPANION_ANCHOR_ADDR, x) = soe_adc16(r, a, 0x0002);   /* the CMP's carry: X + 6 */
        } else {
            SOE_AT(0x9979);
        }
        a = ABSI16(r, COMPANION_ANCHOR_ADDR, x);
        SOE_LOAD(0x9979, a);                                 /* Y comes from it: $8F:9E49 pushes Y (PHY) */
        soe_cmp16(r, a, ABSI16(r, BREADCRUMB_QUEUE_TAIL_ADDR, x));
        if (r->p & SOE_C) {
            r->a = 0xFFFF;
            soe_nz16(r, 0xFFFF);
            ABSI16(r, REC_NEXT_HEADING, x) = 0xFFFF;
            return;
        }
        SOE_AT(0x9988);
        y = a;
        r->y = y;

        /* 2. the three headings */
        if (!breadcrumb_heading(r, x, y, NODE(2), NODE(1), COMPANION_TARGET_X_ADDR, COMPANION_HEADING_DIR_ADDR, 0x999A)) {
            y = node_before(r, y);
            r->a = y;                                        /* TYA */
            ABSI16(r, COMPANION_ANCHOR_ADDR, x) = y;
            companion_breadcrumb_fifo_delete_node_bind(r);
            continue;                                        /* JMP $9967 */
        }
        SOE_AT(0x99BE);
        soe_carry(r, false);
        a = soe_adc16(r, DP16(r, 0x4E), 0x0006);
        r->a = a;
        soe_cmp16(r, a, ABSI16(r, COMPANION_ANCHOR_ADDR, x));
        if (r->p & SOE_C) {
            ABSI16(r, COMPANION_SUB_HEADING_ADDR, x) = 0;    /* BRA $9A09 */
        } else {
            SOE_AT(0x99CE);
            if (!breadcrumb_heading(r, x, y, NODE(3), NODE(2), COMPANION_SUB_TARGET_X_ADDR, COMPANION_SUB_HEADING_ADDR,
                                    0x99E0)) {
                /* $99F6, never recorded: the anchor and Y one node back each */
                soe_carry(r, true);
                a = soe_sbc16(r, y, 0x0003);
                ABSI16(r, COMPANION_ANCHOR_ADDR, x) = a;
                a = soe_sbc16(r, a, 0x0003);
                y = a;
                r->y = y;
                r->a = a;
                companion_breadcrumb_fifo_delete_node_bind(r);
                continue;
            }
        }
        SOE_AT(0x9A09);
        if (!breadcrumb_heading(r, x, y, NODE(0), NODE(1), REC_NEXT_TARGET, REC_NEXT_HEADING, 0x9A1B)) {
            companion_breadcrumb_fifo_delete_node_bind(r);
            continue;
        }

        /* 3. the turn from the old heading to the new one */
        SOE_AT(0x9A38);
        r->a = (uint16_t)(r->a << 8 | r->a >> 8);            /* XBA: the direction back in the low byte */
        r->p |= SOE_M;
        turn = (uint8_t)((uint8_t)r->a ^ 0x09);
        turn = soe_sbc8(r, turn, ABSI8(r, COMPANION_HEADING_DIR_ADDR, x));
        soe_set_a8(r, turn);
        soe_bit_imm(r, turn, TURN_SMALL_MASK);
        if ((turn & TURN_SMALL_MASK) == 0) {
            y = node_before(r, y);
            soe_set_a8(r, (uint8_t)y);                       /* TYA, 8-bit */
            soe_nz8(r, (uint8_t)y);
            ABSI8(r, COMPANION_ANCHOR_ADDR, x) = (uint8_t)y; /* an 8-bit store: the anchor's low byte only */
            r->p &= (uint8_t)~SOE_M;
            companion_breadcrumb_fifo_delete_node_bind(r);
            continue;
        }
        SOE_AT(0x9A54);
        v = (uint8_t)(turn & 0x0E);
        DP8(r, DP_TURN) = v;
        v = soe_adc8(r, v, 0x02);
        soe_set_a8(r, v);
        soe_bit_imm(r, v, 0x0A);
        if (v & 0x0A) {
            SOE_AT(0x9A61);
        } else {
            ABSI8(r, REC_HEADING_DIST, x) = 0;
        }
        soe_carry(r, true);
        v = soe_sbc8(r, ABSI8(r, COMPANION_HEADING_DIR_ADDR, x), ABSI8(r, COMPANION_SUB_HEADING_ADDR, x));
        v = (uint8_t)((v & 0x0E) ^ DP8(r, DP_TURN));
        soe_set_a8(r, v);
        soe_nz8(r, v);
        soe_bit_imm(r, v, TURN_OPPOSITE_BIT);
        if (v & TURN_OPPOSITE_BIT) {
            ABSI8(r, REC_SUB_HEADING_DIST, x) = 0;
            v = ABSI8(r, REC_HEADING_DIST, x);
            steer = v != 0;
            if (steer) SOE_AT(0x9A8F); else SOE_AT(0x9A82);
        } else {
            SOE_AT(0x9A7A);
            v = (uint8_t)(ABSI8(r, REC_SUB_HEADING_DIST, x) | ABSI8(r, REC_HEADING_DIST, x));
            steer = v != 0;
            if (steer) SOE_AT(0x9A8F);
        }
        soe_set_a8(r, v);
        soe_nz8(r, v);
        if (!steer) {
            /* both distances 0: on to the next node */
            r->p &= (uint8_t)~SOE_M;
            soe_carry(r, false);
            a = soe_adc16(r, y, 0x0003);
            r->a = a;
            ABSI16(r, COMPANION_ANCHOR_ADDR, x) = a;
            continue;
        }

        /* 4. the steering bits */
        v = (uint8_t)((ABSI8(r, COMPANION_SUB_HEADING_ADDR, x) ^ ABSI8(r, REC_NEXT_HEADING, x))
                      & ABSI8(r, COMPANION_HEADING_DIR_ADDR, x) & 0x02);
        if (v == 0) {
            SOE_AT(0x9ABB);
            v = (uint8_t)(ABSI8(r, COMPANION_NAV_FLAGS_ADDR, x) & 0x3F);
        } else if (v & ABSI8(r, COMPANION_SUB_HEADING_ADDR, x)) {
            SOE_AT(0x9AAE);
            v = (uint8_t)((ABSI8(r, COMPANION_NAV_FLAGS_ADDR, x) | STEER_BIT_7) & (uint8_t)~STEER_BIT_6);
        } else {
            v = (uint8_t)((ABSI8(r, COMPANION_NAV_FLAGS_ADDR, x) | STEER_BIT_6) & (uint8_t)~STEER_BIT_7);
        }
        ABSI8(r, COMPANION_NAV_FLAGS_ADDR, x) = v;
        soe_set_a8(r, v);
        soe_nz8(r, v);
        r->p &= (uint8_t)~SOE_M;
        return;
    }
}
