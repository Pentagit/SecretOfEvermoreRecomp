/*
 * $8F:9AC6 companion_follow_step_task (knowledge/routines/companion_follow_step_task.md), RTL, 16-bit A and X.
 *
 * A child task of field_spare_time_loop, run with DP $4E = the follower's list record X (DP $4C its parent). It moves
 * the follower's targets along the breadcrumb trail that companion_breadcrumb_advance_step ($8F:9967) aims:
 *   1. while the next heading's distance (high byte of rec[$3C10]) is 0, the anchor moves one node on and $8F:9967
 *      aims again; $FF (the trail ended, rec[$3C10] = $FFFF) returns;
 *   2. while the heading's distance rec[$3C0F] is above the next one's rec[$3C11], the target rec[$3C06..$3C08] walks
 *      one step along the heading rec[$3C0E] ($8F:A458, on DP $66-$68) and the distance drops; when they meet, a line
 *      probe ($8F:9EA3) from the target to rec[$3C0A] that reaches it (C set) either restarts the list from the
 *      parent ($8F:9937, when the list is longer than 15 nodes) or inserts the target as a node ($8F:9E77) and
 *      aims again ($8F:9967);
 *   3. else the sub-target rec[$3C03..$3C05] walks along rec[$3C0C] while its distance rec[$3C0D] (doubled with
 *      rec[$3C12] bit 6) is below the next one's (doubled with bit 7); when they meet and a probe from it to the next
 *      target rec[$3C09..$3C0B] succeeds, the anchor moves back two nodes, the sub-target and next target become
 *      nodes and $8F:9967 aims again;
 *   4. else the next distance rec[$3C11] drops; at 0 the task returns; otherwise the next target rec[$3C09..$3C0A]
 *      becomes the point that many steps along the reversed next heading from the anchor's node ($8F:9F05).
 *
 * The tails ($8F:9937, $8F:9967) end the task with their RTL. Leaves 16-bit A and X (the final REP) and the flags
 * and registers of the last call or store.
 */

/*
 * Routine Rating & Verification:
 * - Target Routine:   companion_follow_step_task ($8F9AC6) [RTL]
 * - Test Method:      G1 differential testing (trampoline + 4th MB bridge in snes9x / cpu65816)
 * - Initial ROM ASM:  350 instructions (815 bytes)
 * - Compiled C ASM:   1517 instructions [Calypsi 65816 -O1 --speed]
 * - Code Expansion:   4.3x instructions vs ROM
 * - ASM Closeness:    100% state parity per call (A, X, Y, S, D, DB, P, WRAM, I/O order match ROM)
 * - Rating Hash:      1a8c4c6a143ac58c
 * - Rating Status:    VALID (unmodified since rating)
 */
#include "soe.h"
#include "soe_ram.h"

void companion_breadcrumb_advance_step_bind(soe_regs r);
void companion_waypoint_anchor_init_bind(soe_regs r);
void companion_waypoint_raycast_probe_bind(soe_regs r);
void companion_breadcrumb_fifo_insert_node_bind(soe_regs r);
void companion_metatile_raycast_line_stepper_bind(soe_regs r);

#define REC_ANCHOR        COMPANION_ANCHOR_ADDR          /* $3C01 */
#define REC_SUB_TARGET    COMPANION_SUB_TARGET_X_ADDR    /* $3C03: x, y, layer */
#define REC_TARGET        COMPANION_TARGET_X_ADDR        /* $3C06: x, y, layer */
#define REC_NEXT_TARGET   0x3C09u                        /* x, y, layer */
#define REC_SUB_DIR       COMPANION_SUB_HEADING_ADDR     /* $3C0C */
#define REC_SUB_DIST      (COMPANION_SUB_HEADING_ADDR + 1u)
#define REC_DIR           COMPANION_HEADING_DIR_ADDR     /* $3C0E */
#define REC_DIST          (COMPANION_HEADING_DIR_ADDR + 1u)
#define REC_NEXT_DIR      COMPANION_STEP_COUNT_ADDR      /* $3C10 */
#define REC_NEXT_DIST     (COMPANION_STEP_COUNT_ADDR + 1u)
#define REC_NAV_FLAGS     COMPANION_NAV_FLAGS_ADDR       /* $3C12: bit 7 doubles the next distance, bit 6 the sub one */
#define NODE_PREV         0x3BC6u                        /* the node before the anchor Y: x, y, layer */
#define NODE_AT(off)      (COMPANION_WAYPOINTS_BUF_ADDR + (off))
#define LIST_LONG         0x002Du                        /* 15 nodes */

/* the point the step routines move: DP $66 x, $67 y, $68 layer; the probe's goal $69-$6B */
#define DP_POINT     0x66
#define DP_POINT_Y   0x67
#define DP_LAYER     0x68
#define DP_GOAL      0x69
#define DP_GOAL_PAIR 0x6A
#define DP_GOAL_LAYR 0x6B
#define DP_LIMIT     0x12

static inline uint16_t load_record(soe_regs r)               /* LDX $4E */
{
    uint16_t x = DP16(r, 0x4E);
    r->x = x;
    soe_nz16(r, x);
    return x;
}

/* LDY abs,x; STY dp (16-bit index) */
static inline void copy_word_to_dp(soe_regs r, uint16_t field, uint16_t x, uint8_t dp)
{
    uint16_t v = ABSI16(r, field, x);
    r->y = v;
    soe_nz16(r, v);
    DP16(r, dp) = v;
}

/* LDA abs,x (8-bit) */
static inline uint8_t load8(soe_regs r, uint16_t field, uint16_t x)
{
    uint8_t v = ABSI8(r, field, x);
    soe_set_a8(r, v);
    soe_nz8(r, v);
    return v;
}

/* BIT abs,x (8-bit memory): N V from the byte, Z from A & byte */
static inline void bit_mem8(soe_regs r, uint8_t a, uint8_t m)
{
    r->p = (uint8_t)((r->p & ~(SOE_N | SOE_V | SOE_Z)) | (m & (SOE_N | SOE_V)) | ((a & m) == 0 ? SOE_Z : 0));
}

/* ASL A (8-bit) */
static inline uint8_t asl8(soe_regs r, uint8_t a)
{
    uint8_t v = (uint8_t)(a << 1);
    soe_carry(r, (a & 0x80) != 0);
    soe_set_a8(r, v);
    soe_nz8(r, v);
    return v;
}

/* PHP; three bytes of DP $66 to a record field; PLP */
static inline void store_point(soe_regs r, uint16_t field, uint16_t x, uint16_t push_pc)
{
    uint8_t p = r->p;
    SOE_PUSH(push_pc, p);
    soe_set_a8(r, DP8(r, DP_POINT));
    ABSI8(r, field, x) = DP8(r, DP_POINT);
    soe_set_a8(r, DP8(r, DP_POINT_Y));
    ABSI8(r, field + 1u, x) = DP8(r, DP_POINT_Y);
    soe_set_a8(r, DP8(r, DP_LAYER));
    ABSI8(r, field + 2u, x) = DP8(r, DP_LAYER);
    r->p = p;
}

SOE_BIND(companion_follow_step_task, 0x8F9AC6, RTL)
{
    uint16_t x, y, a;
    uint8_t v, limit;

    /* 1. */
    for (;;) {
        SOE_AT(0x9AC6);
        x = load_record(r);
        a = ABSI16(r, REC_NEXT_DIR, x);
        a = (uint16_t)(a << 8 | a >> 8);                     /* XBA */
        r->a = a;
        soe_nz8(r, (uint8_t)a);
        if ((uint8_t)a != 0) break;
        soe_carry(r, false);
        a = soe_adc16(r, ABSI16(r, REC_ANCHOR, x), 0x0003);
        ABSI16(r, REC_ANCHOR, x) = a;
        r->a = a;
        companion_breadcrumb_advance_step_bind(r);           /* JSL $8F:9967; BRA $9AC6 */
    }
    SOE_AT(0x9ADE);
    if (a & 0x0080) return;                                  /* the trail has ended */
    SOE_AT(0x9AE1);
    r->p |= SOE_M;

    /* 2. the target */
    v = load8(r, REC_NEXT_DIST, x);
    soe_cmp8(r, v, ABSI8(r, REC_DIST, x));
    if (r->p & SOE_C) {
        SOE_AT(0x9B1D);
    } else {
        copy_word_to_dp(r, REC_TARGET, x, DP_POINT);
        DP8(r, DP_LAYER) = load8(r, REC_TARGET + 2u, x);
        for (;;) {
            SOE_AT(0x9AF5);
            load8(r, REC_DIR, x);
            soe_call_rtl(0x8FA458u, r);                      /* companion_dog_pathfinding_elevation_step_solver */
            x = load_record(r);
            v = (uint8_t)(ABSI8(r, REC_DIST, x) - 1u);       /* LDA; DEC A; STA */
            soe_set_a8(r, v);
            ABSI8(r, REC_DIST, x) = v;
            soe_cmp8(r, v, ABSI8(r, REC_NEXT_DIST, x));
            if (r->p & SOE_Z) {
                SOE_AT(0x9B0C);
                break;
            }
            if (!(r->p & SOE_C)) break;                      /* falls into $9B0C */
        }
        store_point(r, REC_TARGET, x, 0x9B0C);
    }
    if (r->p & SOE_Z) {
        /* the distances met: probe from the target to the point after the next one */
        copy_word_to_dp(r, REC_TARGET, x, DP_POINT);
        copy_word_to_dp(r, REC_TARGET + 2u, x, DP_LAYER);
        copy_word_to_dp(r, REC_NEXT_TARGET + 1u, x, DP_GOAL_PAIR);
        companion_waypoint_raycast_probe_bind(r);
        x = load_record(r);
        if (r->p & SOE_C) {
            r->p &= (uint8_t)~SOE_M;
            r->a = x;                                        /* TXA */
            soe_carry(r, false);
            a = soe_adc16(r, x, LIST_LONG);
            r->a = a;
            soe_cmp16(r, a, ABSI16(r, BREADCRUMB_QUEUE_TAIL_ADDR, x));
            if (!(r->p & SOE_C)) {
                companion_waypoint_anchor_init_bind(r);      /* JMP $9937 */
                return;
            }
            SOE_AT(0x9B45);
            y = ABSI16(r, REC_ANCHOR, x);
            r->y = y;
            soe_nz16(r, y);
            companion_breadcrumb_fifo_insert_node_bind(r);
            x = load_record(r);
            y = ABSI16(r, REC_ANCHOR, x);
            r->y = y;
            ABSI16(r, NODE_PREV, y) = ABSI16(r, REC_TARGET, x);
            ABSI16(r, NODE_PREV + 2u, y) = ABSI16(r, REC_TARGET + 2u, x);
            a = ABSI16(r, REC_TARGET + 4u, x);
            ABSI16(r, NODE_PREV + 4u, y) = a;
            r->a = a;
            soe_nz16(r, a);
            companion_breadcrumb_advance_step_bind(r);       /* JMP $9967 */
            return;
        }
    }

    /* 3. the sub-target */
    SOE_AT(0x9B66);
    x = load_record(r);
    copy_word_to_dp(r, REC_SUB_TARGET, x, DP_POINT);
    DP8(r, DP_LAYER) = load8(r, REC_SUB_TARGET + 2u, x);
    for (;;) {
        SOE_AT(0x9B72);
        v = load8(r, REC_SUB_DIST, x);
        bit_mem8(r, v, ABSI8(r, REC_NAV_FLAGS, x));
        if (r->p & SOE_V) v = asl8(r, v); else SOE_AT(0x9B7B);
        limit = v;
        DP8(r, DP_LIMIT) = limit;
        v = load8(r, REC_NEXT_DIST, x);
        bit_mem8(r, v, ABSI8(r, REC_NAV_FLAGS, x));
        if (r->p & SOE_N) v = asl8(r, v); else SOE_AT(0x9B86);
        soe_cmp8(r, v, DP8(r, DP_LIMIT));
        if (r->p & SOE_C) {
            SOE_AT(0x9B98);
            break;
        }
        load8(r, REC_SUB_DIR, x);
        soe_call_rtl(0x8FA458u, r);                          /* companion_dog_pathfinding_elevation_step_solver */
        x = load_record(r);
        v = (uint8_t)(ABSI8(r, REC_SUB_DIST, x) - 1u);       /* DEC abs,x */
        ABSI8(r, REC_SUB_DIST, x) = v;
        soe_nz8(r, v);
    }
    store_point(r, REC_SUB_TARGET, x, 0x9B98);
    if (r->p & SOE_Z) {
        copy_word_to_dp(r, REC_NEXT_TARGET, x, DP_GOAL);
        DP8(r, DP_GOAL_LAYR) = load8(r, REC_NEXT_TARGET + 2u, x);
        companion_waypoint_raycast_probe_bind(r);
        x = load_record(r);
        if (r->p & SOE_C) {
            r->p &= (uint8_t)~SOE_M;
            a = soe_sbc16(r, ABSI16(r, REC_ANCHOR, x), 0x0006);   /* the probe's C: exactly 6 */
            ABSI16(r, REC_ANCHOR, x) = a;
            y = a;
            r->y = y;
            ABSI16(r, NODE_AT(0), y) = ABSI16(r, REC_SUB_TARGET, x);
            a = ABSI16(r, REC_NEXT_TARGET, x);
            ABSI16(r, NODE_AT(3), y) = a;
            r->p |= SOE_M;
            ABSI8(r, NODE_AT(2), y) = ABSI8(r, REC_SUB_TARGET + 2u, x);
            v = ABSI8(r, REC_NEXT_TARGET + 2u, x);
            ABSI8(r, NODE_AT(5), y) = v;
            r->a = (uint16_t)((a & 0xFF00) | v);
            soe_nz8(r, v);
            r->p &= (uint8_t)~SOE_M;
            companion_breadcrumb_advance_step_bind(r);       /* JMP $9967 */
            return;
        }
    }

    /* 4. the next target */
    SOE_AT(0x9BE8);
    v = (uint8_t)(ABSI8(r, REC_NEXT_DIST, x) - 1u);
    ABSI8(r, REC_NEXT_DIST, x) = v;
    soe_nz8(r, v);
    if (v == 0) {
        SOE_AT(0x9C12);
        r->p &= (uint8_t)~SOE_M;
        return;
    }
    y = ABSI16(r, REC_ANCHOR, x);
    r->y = y;
    DP8(r, DP_LAYER) = load8(r, NODE_PREV + 2u, y);
    r->p &= (uint8_t)~SOE_M;
    a = ABSI16(r, NODE_PREV, y);
    DP16(r, DP_POINT) = a;
    a = (uint16_t)(ABSI16(r, REC_NEXT_DIR, x) ^ 0x0008);
    r->a = a;
    soe_nz16(r, a);
    companion_metatile_raycast_line_stepper_bind(r);         /* JSR $9F05 */
    x = load_record(r);
    a = DP16(r, DP_POINT);
    ABSI16(r, REC_NEXT_TARGET, x) = a;
    a = DP16(r, DP_POINT_Y);
    ABSI16(r, REC_NEXT_TARGET + 1u, x) = a;
    r->a = a;
    soe_nz16(r, a);
}
