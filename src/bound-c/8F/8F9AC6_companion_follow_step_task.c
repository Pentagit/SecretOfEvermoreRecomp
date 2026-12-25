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

#include "soe.h"
#include "soe_ram.h"

void companion_dog_pathfinding_elevation_step_solver_bind(soe_regs r);   /* $8F:A458 */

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

SOE_ENTRY_DB(companion_follow_step_task, 0x8F9967, 0x8F9937, 0x8F9E77)

/* The body is a draft (tools/c-to-rom/draft.mts --replace): the hand-written one was off where the recordings do not go
 * (the recomp's bind check: registers, flags or clocks). */
SOE_BIND(companion_follow_step_task, 0x8F9AC6, RTL)
{
    uint8_t saved_p;
    uint8_t saved_p_2;

    for (;;) {
        SOE_AT_LOOP(0x9AC6, r);
        r->x = DP16(r, 0x4Eu);
        r->a = (uint16_t)(ABSI16(r, COMPANION_STEP_COUNT_ADDR, r->x) << 8 | ABSI16(r, COMPANION_STEP_COUNT_ADDR, r->x) >> 8);
        soe_nz8(r, (uint8_t)(ABSI16(r, COMPANION_STEP_COUNT_ADDR, r->x) >> 8));
        if ((uint8_t)(ABSI16(r, COMPANION_STEP_COUNT_ADDR, r->x) >> 8) != 0) {
            break;
        }
        SOE_AT(0x9ACE);
        soe_carry(r, false);
        r->a = soe_adc16(r, ABSI16(r, COMPANION_ANCHOR_ADDR, r->x), 3u);
        ABSI16(r, COMPANION_ANCHOR_ADDR, r->x) = r->a;
        soe_call_rtl(0x8F9967u, r);   /* companion_breadcrumb_advance_step */
    }
    SOE_AT(0x9ADE);
    if (!(r->p & SOE_N)) {
        SOE_AT(0x9AE1);
        r->p |= SOE_M;
        soe_set_a8(r, ABSI8(r, COMPANION_STEP_COUNT_ADDR + 1u, r->x));
        soe_cmp8(r, SOE_A8(r), ABSI8(r, COMPANION_HEADING_DIR_ADDR + 1u, r->x));
        if (SOE_A8(r) < ABSI8(r, COMPANION_HEADING_DIR_ADDR + 1u, r->x)) {
            SOE_AT(0x9AEB);
            r->y = ABSI16(r, COMPANION_TARGET_X_ADDR, r->x);
            DP16(r, 0x66u) = r->y;
            soe_set_a8(r, ABSI8(r, COMPANION_TARGET_Y_ADDR, r->x));
            DP8(r, 0x68u) = SOE_A8(r);
            soe_nz8(r, SOE_A8(r));
            for (;;) {
                SOE_AT_LOOP(0x9AF5, r);
                soe_set_a8(r, ABSI8(r, COMPANION_HEADING_DIR_ADDR, r->x));
                soe_nz8(r, SOE_A8(r));
                companion_dog_pathfinding_elevation_step_solver_bind(soe_pass(r));
                r->x = DP16(r, 0x4Eu);
                soe_set_a8(r, (uint8_t)(ABSI8(r, COMPANION_HEADING_DIR_ADDR + 1u, r->x) - 1u));
                ABSI8(r, COMPANION_HEADING_DIR_ADDR + 1u, r->x) = SOE_A8(r);
                soe_cmp8(r, SOE_A8(r), ABSI8(r, COMPANION_STEP_COUNT_ADDR + 1u, r->x));
                if (SOE_A8(r) == ABSI8(r, COMPANION_STEP_COUNT_ADDR + 1u, r->x)) {
                    break;
                }
                SOE_AT(0x9B0A);
                if (!(r->p & SOE_C)) {
                    break;
                }
            }
            SOE_AT(0x9B0C);
            saved_p = r->p;
            SOE_PUSH(0x9B0C, saved_p);
            ABSI8(r, COMPANION_TARGET_X_ADDR, r->x) = DP8(r, 0x66u);
            ABSI8(r, COMPANION_TARGET_X_ADDR + 1u, r->x) = DP8(r, 0x67u);
            soe_set_a8(r, DP8(r, 0x68u));
            ABSI8(r, COMPANION_TARGET_Y_ADDR, r->x) = SOE_A8(r);
            r->p = saved_p;
        }
        SOE_AT(0x9B1D);
        if (r->p & SOE_Z) {
            SOE_AT(0x9B1F);
            DP16(r, 0x66u) = ABSI16(r, COMPANION_TARGET_X_ADDR, r->x);
            DP16(r, 0x68u) = ABSI16(r, COMPANION_TARGET_Y_ADDR, r->x);
            r->y = ABSI16(r, COMPANION_INTERP_DIST_ADDR, r->x);
            DP16(r, 0x6Au) = r->y;
            soe_nz16(r, r->y);
            soe_call_rtl(0x8F9EA3u, r);   /* companion_waypoint_raycast_probe */
            r->x = DP16(r, 0x4Eu);
            if (r->p & SOE_C) {
                SOE_AT(0x9B36);
                r->p &= (uint8_t)~SOE_M;
                soe_carry(r, false);
                r->a = soe_adc16(r, r->x, 0x002Du);
                soe_cmp16(r, r->a, ABSI16(r, BREADCRUMB_QUEUE_TAIL_ADDR, r->x));
                if (r->a >= ABSI16(r, BREADCRUMB_QUEUE_TAIL_ADDR, r->x)) {
                    SOE_AT(0x9B45);
                    r->y = ABSI16(r, COMPANION_ANCHOR_ADDR, r->x);
                    soe_nz16(r, r->y);
                    companion_breadcrumb_fifo_insert_node_bind(soe_pass(r));
                    r->x = DP16(r, 0x4Eu);
                    r->y = ABSI16(r, COMPANION_ANCHOR_ADDR, r->x);
                    ABSI16(r, SCRIPT_TASK_SELECTOR_ADDR + 1u, r->y) = ABSI16(r, COMPANION_TARGET_X_ADDR, r->x);
                    ABSI16(r, ENTITY_FREE_LIST_HEAD_ADDR + 1u, r->y) = ABSI16(r, COMPANION_TARGET_Y_ADDR, r->x);
                    r->a = ABSI16(r, COMPANION_INTERP_DIST_ADDR, r->x);
                    ABSI16(r, COMPANION_WAYPOINTS_BUF_ADDR + 1u, r->y) = r->a;
                    soe_nz16(r, r->a);
                    soe_call_rtl(0x8F9967u, r);   /* companion_breadcrumb_advance_step */
                    return;
                }
                SOE_AT(0x9B42);
                companion_waypoint_anchor_init_bind(soe_pass(r));
                return;
            }
        }
        SOE_AT(0x9B66);
        r->x = DP16(r, 0x4Eu);
        r->y = ABSI16(r, COMPANION_SUB_TARGET_X_ADDR, r->x);
        DP16(r, 0x66u) = r->y;
        soe_set_a8(r, ABSI8(r, COMPANION_SUB_TARGET_LAYER_ADDR, r->x));
        DP8(r, 0x68u) = SOE_A8(r);
        soe_nz8(r, SOE_A8(r));
        for (;;) {
            SOE_AT_LOOP(0x9B72, r);
            soe_set_a8(r, ABSI8(r, COMPANION_SUB_HEADING_ADDR + 1u, r->x));
            if ((ABSI8(r, COMPANION_NAV_FLAGS_ADDR, r->x) & 0x40u) != 0) {
                SOE_AT(0x9B7A);
                soe_set_a8(r, (uint8_t)(SOE_A8(r) << 1));
            }
            SOE_AT(0x9B7B);
            DP8(r, 0x12u) = SOE_A8(r);
            soe_set_a8(r, ABSI8(r, COMPANION_STEP_COUNT_ADDR + 1u, r->x));
            soe_bit8(r, SOE_A8(r), ABSI8(r, COMPANION_NAV_FLAGS_ADDR, r->x));
            if (r->p & SOE_N) {
                SOE_AT(0x9B85);
                soe_set_a8(r, (uint8_t)(SOE_A8(r) << 1));
            }
            SOE_AT(0x9B86);
            soe_cmp8(r, SOE_A8(r), DP8(r, 0x12u));
            if (SOE_A8(r) >= DP8(r, 0x12u)) {
                break;
            }
            SOE_AT(0x9B8A);
            soe_set_a8(r, ABSI8(r, COMPANION_SUB_HEADING_ADDR, r->x));
            soe_nz8(r, SOE_A8(r));
            companion_dog_pathfinding_elevation_step_solver_bind(soe_pass(r));
            r->x = DP16(r, 0x4Eu);
            ABSI8(r, COMPANION_SUB_HEADING_ADDR + 1u, r->x)--;
            soe_nz8(r, ABSI8(r, COMPANION_SUB_HEADING_ADDR + 1u, r->x));
        }
        SOE_AT(0x9B98);
        saved_p_2 = r->p;
        SOE_PUSH(0x9B98, saved_p_2);
        ABSI8(r, COMPANION_SUB_TARGET_X_ADDR, r->x) = DP8(r, 0x66u);
        ABSI8(r, COMPANION_SUB_TARGET_X_ADDR + 1u, r->x) = DP8(r, 0x67u);
        soe_set_a8(r, DP8(r, 0x68u));
        ABSI8(r, COMPANION_SUB_TARGET_LAYER_ADDR, r->x) = SOE_A8(r);
        r->p = saved_p_2;
        if (r->p & SOE_Z) {
            SOE_AT(0x9BAB);
            r->y = ABSI16(r, COMPANION_TARGET_Y_ADDR + 1u, r->x);
            DP16(r, 0x69u) = r->y;
            soe_set_a8(r, ABSI8(r, COMPANION_INTERP_DIST_ADDR + 1u, r->x));
            DP8(r, 0x6Bu) = SOE_A8(r);
            soe_nz8(r, SOE_A8(r));
            soe_call_rtl(0x8F9EA3u, r);   /* companion_waypoint_raycast_probe */
            r->x = DP16(r, 0x4Eu);
            if (r->p & SOE_C) {
                SOE_AT(0x9BBD);
                r->p &= (uint8_t)~SOE_M;
                r->a = soe_sbc16(r, ABSI16(r, COMPANION_ANCHOR_ADDR, r->x), 6u);
                ABSI16(r, COMPANION_ANCHOR_ADDR, r->x) = r->a;
                ABSI16(r, COMPANION_WAYPOINTS_BUF_ADDR, r->a) = ABSI16(r, COMPANION_SUB_TARGET_X_ADDR, r->x);
                r->y = r->a;
                r->a = ABSI16(r, COMPANION_TARGET_Y_ADDR + 1u, r->x);
                ABSI16(r, COMPANION_WAYPOINTS_BUF_ADDR + 3u, r->y) = r->a;
                r->p |= SOE_M;
                ABSI8(r, COMPANION_WAYPOINTS_BUF_ADDR + 2u, r->y) = ABSI8(r, COMPANION_SUB_TARGET_LAYER_ADDR, r->x);
                soe_set_a8(r, ABSI8(r, COMPANION_INTERP_DIST_ADDR + 1u, r->x));
                ABSI8(r, COMPANION_WAYPOINTS_BUF_ADDR + 5u, r->y) = SOE_A8(r);
                r->p &= (uint8_t)~SOE_M;
                soe_nz8(r, SOE_A8(r));
                soe_call_rtl(0x8F9967u, r);   /* companion_breadcrumb_advance_step */
                return;
            }
        }
        SOE_AT(0x9BE8);
        ABSI8(r, COMPANION_STEP_COUNT_ADDR + 1u, r->x)--;
        soe_nz8(r, ABSI8(r, COMPANION_STEP_COUNT_ADDR + 1u, r->x));
        if (ABSI8(r, COMPANION_STEP_COUNT_ADDR + 1u, r->x) == 0) {
            SOE_AT(0x9C12);
            r->p &= (uint8_t)~SOE_M;
            return;
        }
        SOE_AT(0x9BED);
        r->y = ABSI16(r, COMPANION_ANCHOR_ADDR, r->x);
        DP8(r, 0x68u) = ABSI8(r, ENTITY_FREE_LIST_HEAD_ADDR + 1u, r->y);
        soe_set_a8(r, ABSI8(r, ENTITY_FREE_LIST_HEAD_ADDR + 1u, r->y));
        r->p &= (uint8_t)~SOE_M;
        DP16(r, 0x66u) = ABSI16(r, SCRIPT_TASK_SELECTOR_ADDR + 1u, r->y);
        r->a = ABSI16(r, COMPANION_STEP_COUNT_ADDR, r->x) ^ 8u;
        soe_nz16(r, r->a);
        soe_call_rts(0x8F9F05u, r);   /* companion_metatile_raycast_line_stepper */
        r->x = DP16(r, 0x4Eu);
        ABSI16(r, COMPANION_TARGET_Y_ADDR + 1u, r->x) = DP16(r, 0x66u);
        r->a = DP16(r, 0x67u);
        ABSI16(r, COMPANION_INTERP_DIST_ADDR, r->x) = r->a;
        soe_nz16(r, r->a);
        return;
    }
    SOE_AT(0x9AE0);
}
