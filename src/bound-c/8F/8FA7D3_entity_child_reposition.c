/*
 * $8F:A7D3 entity_child_reposition (knowledge/routines/entity_child_reposition.md),
 * RTL, 16-bit A, X, Y on entry and exit.
 *
 * Updates a companion's breadcrumb trail when the follower or leader moves to a new tile cell.
 * Checks arrival at the target ($3C1C/$3C1E or $3BF9/$3BFB -> sub_8FA8C0), prunes the head
 * waypoint if reached, interpolates the tail cell toward the next node, or inserts a new
 * waypoint when the neighbor cell is reachable.
 */
#include "soe.h"
#include "soe_dp.h"
#include "soe_ram.h"

void sub_8FA8C0_bind(soe_regs r);
void companion_waypoint_anchor_init_bind(soe_regs r);
void companion_breadcrumb_fifo_delete_node_bind(soe_regs r);
void companion_breadcrumb_fifo_insert_node_bind(soe_regs r);
void direction_index_from_signed_byte_pair_bind(soe_regs r);
void companion_neighbor_cell_collision_test_bind(soe_regs r);
void companion_breadcrumb_advance_step_bind(soe_regs r);

#define DP_CELL_X          0x66
#define DP_CELL_Y          0x67
#define DP_PLANE           0x68

#define COMP_FLAG_HOLD     0x0200u
#define REC_NODE_CELL      0x3BC9u
#define REC_NODE_Y_HI      0x3BCAu
#define REC_NEXT_X         0x3BCCu
#define REC_NEXT_Y         0x3BCDu
#define REC_TARGET_CELL    0x3BF9u
#define REC_TARGET_PLANE   0x3BFBu
#define REC_FIFO_END       0x3BFFu
#define REC_ANCHOR         0x3C01u
#define REC_STEP_COUNT     0x3C10u
#define REC_FLAGS          0x3C12u
#define REC_TARGET_X       0x3C1Cu
#define REC_TARGET_Y       0x3C1Eu

#define ENT_PLANE_SUB      0x0017u
#define ENT_PLANE          0x0018u
#define ENT_POS_X          0x001Au
#define ENT_POS_Y          0x001Cu
#define ENT_CELL           0x0062u

SOE_ENTRY_DB(entity_child_reposition, 0x8FA8C0, 0x8F9937, 0x8F9E49, 0x8F9E77, 0x8F9967)

/* The body is a draft (tools/c-to-rom/draft.mts --replace): the hand-written one was off where the recordings do not go
 * (the recomp's bind check: registers, flags or clocks). */
SOE_BIND(entity_child_reposition, 0x8FA7D3, RTL)
{
    SOE_AT(0xA7D3);
    r->y = DP16(r, 0x4Eu);
    r->a = ABSI16(r, COMPANION_NAV_FLAGS_ADDR, r->y);
    r->x = DP16(r, 0x4Cu);
    if ((r->a & 0x0200u) == 0) {
        SOE_AT(0xA7F3);
        DP16(r, 0x66u) = ABSI16(r, 0x0062u, r->x);
        soe_set_a8(r, ABSI8(r, 0x0018u, r->x));
        DP8(r, 0x68u) = SOE_A8(r);
        if (SOE_A8(r) == ABSI8(r, COMPANION_WAYPOINT_16_COORDS_ADDR + 2u, r->y)) {
            SOE_AT(0xA806);
            r->a = DP16(r, 0x66u);
            soe_cmp16(r, r->a, ABSI16(r, COMPANION_WAYPOINT_16_COORDS_ADDR, r->y));
            if (r->a == ABSI16(r, COMPANION_WAYPOINT_16_COORDS_ADDR, r->y)) {
                SOE_AT(0xA80D);
                sub_8FA8C0_bind(soe_pass(r));
                return;
            }
        }
        SOE_AT(0xA810);
        soe_carry(r, false);
        r->a = soe_adc16(r, r->y, 3u);
        soe_cmp16(r, r->a, ABSI16(r, BREADCRUMB_QUEUE_TAIL_ADDR, r->y));
        if (r->a < ABSI16(r, BREADCRUMB_QUEUE_TAIL_ADDR, r->y)) {
            SOE_AT(0xA81D);
            r->a = DP16(r, 0x66u);
            soe_cmp16(r, r->a, ABSI16(r, COMPANION_WAYPOINTS_BUF_ADDR, r->y));
            if (r->a != ABSI16(r, COMPANION_WAYPOINTS_BUF_ADDR, r->y)) {
                SOE_AT(0xA825);
                soe_cmp16(r, r->a, ABSI16(r, COMPANION_WAYPOINTS_BUF_ADDR + 3u, r->y));
                if (r->a != ABSI16(r, COMPANION_WAYPOINTS_BUF_ADDR + 3u, r->y)) {
                    SOE_AT(0xA83F);
                    r->a = ABSI16(r, COMPANION_WAYPOINTS_BUF_ADDR, r->y);
                    soe_cmp8(r, SOE_A8(r), ABSI8(r, COMPANION_WAYPOINTS_BUF_ADDR + 3u, r->y));
                    if (SOE_A8(r) != ABSI8(r, COMPANION_WAYPOINTS_BUF_ADDR + 3u, r->y)) {
                        SOE_AT(0xA849);
                        if (!(r->p & SOE_C)) {
                            SOE_AT(0xA84B);
                            soe_set_a8(r, soe_adc8(r, SOE_A8(r), 2u));
                        }
                        SOE_AT(0xA84D);
                        soe_set_a8(r, (uint8_t)(SOE_A8(r) - 1u));
                    }
                    SOE_AT(0xA84E);
                    r->a = (uint16_t)(r->a << 8 | r->a >> 8);
                    soe_cmp8(r, SOE_A8(r), ABSI8(r, COMPANION_WAYPOINTS_BUF_ADDR + 4u, r->y));
                    if (SOE_A8(r) != ABSI8(r, COMPANION_WAYPOINTS_BUF_ADDR + 4u, r->y)) {
                        SOE_AT(0xA854);
                        if (!(r->p & SOE_C)) {
                            SOE_AT(0xA856);
                            soe_set_a8(r, soe_adc8(r, SOE_A8(r), 2u));
                        }
                        SOE_AT(0xA858);
                        soe_set_a8(r, (uint8_t)(SOE_A8(r) - 1u));
                    }
                    SOE_AT(0xA859);
                    r->a = (uint16_t)(r->a << 8 | r->a >> 8);
                    soe_cmp16(r, r->a, DP16(r, 0x66u));
                    if (r->a != DP16(r, 0x66u)) {
                        SOE_AT(0xA869);
                        soe_set_a8(r, (uint8_t)(ABSI8(r, COMPANION_WAYPOINTS_BUF_ADDR + 1u, r->y) - DP8(r, 0x67u)));
                        r->a = (uint16_t)(r->a << 8 | r->a >> 8);
                        soe_carry(r, true);
                        soe_set_a8(r, soe_sbc8(r, ABSI8(r, COMPANION_WAYPOINTS_BUF_ADDR, r->y), DP8(r, 0x66u)));
                        r->p |= SOE_M;
                        direction_index_from_signed_byte_pair_bind(soe_pass(r));
                        r->a &= 0x00FFu;
                        soe_nz16(r, r->a);
                        r->p &= (uint8_t)~SOE_M;
                        soe_call_rts(0x8F9EC3u, r);   /* companion_neighbor_cell_collision_test */
                        if (r->p & SOE_C) {
                            SOE_AT(0xA888);
                            r->y = DP16(r, 0x4Eu);
                            r->a = DP16(r, 0x66u);
                            soe_cmp16(r, r->a, ABSI16(r, COMPANION_WAYPOINTS_BUF_ADDR, r->y));
                            if (r->a != ABSI16(r, COMPANION_WAYPOINTS_BUF_ADDR, r->y)) {
                                SOE_AT(0xA885);
                                companion_waypoint_anchor_init_bind(soe_pass(r));
                                return;
                            }
                            SOE_AT(0xA891);
                            r->a = DP16(r, 0x67u);
                            soe_cmp16(r, r->a, ABSI16(r, COMPANION_WAYPOINTS_BUF_ADDR + 1u, r->y));
                            if (r->a != ABSI16(r, COMPANION_WAYPOINTS_BUF_ADDR + 1u, r->y)) {
                                SOE_AT(0xA885);
                                companion_waypoint_anchor_init_bind(soe_pass(r));
                                return;
                            }
                            SOE_AT(0xA898);
                            soe_carry(r, false);
                            r->a = soe_adc16(r, r->y, 0x002Du);
                            soe_cmp16(r, r->a, ABSI16(r, BREADCRUMB_QUEUE_TAIL_ADDR, r->y));
                            if (r->a < ABSI16(r, BREADCRUMB_QUEUE_TAIL_ADDR, r->y)) {
                                SOE_AT(0xA885);
                                companion_waypoint_anchor_init_bind(soe_pass(r));
                                return;
                            }
                            SOE_AT(0xA8A2);
                            companion_breadcrumb_fifo_insert_node_bind(soe_pass(r));
                            r->y = DP16(r, 0x4Cu);
                            r->x = DP16(r, 0x4Eu);
                            ABSI16(r, COMPANION_WAYPOINTS_BUF_ADDR + 1u, r->x) = ABSI16(r, 0x0017u, r->y);
                            ABSI16(r, COMPANION_WAYPOINTS_BUF_ADDR, r->x) = ABSI16(r, 0x0062u, r->y);
                            ABSI16(r, COMPANION_ANCHOR_ADDR, r->x) = r->x;
                            ABSI16(r, COMPANION_STEP_COUNT_ADDR, r->x) = 0u;
                            r->a = r->x;
                            soe_nz16(r, r->a);
                            soe_call_rtl(0x8F9967u, r);   /* companion_breadcrumb_advance_step */
                            return;
                        }
                        SOE_AT(0xA885);
                        companion_waypoint_anchor_init_bind(soe_pass(r));
                        return;
                    }
                    SOE_AT(0xA860);
                    ABSI16(r, COMPANION_WAYPOINTS_BUF_ADDR, r->y) = r->a;
                    r->a = DP16(r, 0x67u);
                    ABSI16(r, COMPANION_WAYPOINTS_BUF_ADDR + 1u, r->y) = r->a;
                    soe_nz16(r, r->a);
                    return;
                }
                SOE_AT(0xA82A);
                companion_breadcrumb_fifo_delete_node_bind(soe_pass(r));
                r->y = DP16(r, 0x4Eu);
                r->a = ABSI16(r, COMPANION_ANCHOR_ADDR, r->y);
                soe_cmp16(r, r->a, DP16(r, 0x4Eu));
                if (r->a == DP16(r, 0x4Eu)) {
                    SOE_AT(0xA83E);
                    return;
                }
                SOE_AT(0xA837);
                soe_carry(r, true);
                r->a = soe_sbc16(r, r->a, 3u);
                ABSI16(r, COMPANION_ANCHOR_ADDR, r->y) = r->a;
                SOE_AT(0xA83E);
                return;
            }
            SOE_AT(0xA824);
            return;
        }
        SOE_AT(0xA81A);
        companion_waypoint_anchor_init_bind(soe_pass(r));
        return;
    }
    SOE_AT(0xA7DF);
    r->a = ABSI16(r, COMPANION_WAYPOINT_TARGET_X_ADDR, r->y);
    soe_cmp16(r, r->a, ABSI16(r, 0x001Au, r->x));
    if (r->a != ABSI16(r, 0x001Au, r->x)) {
        SOE_AT(0xA7F2);
        return;
    }
    SOE_AT(0xA7E7);
    r->a = ABSI16(r, COMPANION_WAYPOINT_TARGET_Y_ADDR, r->y);
    soe_cmp16(r, r->a, ABSI16(r, 0x001Cu, r->x));
    if (r->a != ABSI16(r, 0x001Cu, r->x)) {
        SOE_AT(0xA7F2);
        return;
    }
    SOE_AT(0xA7EF);
    sub_8FA8C0_bind(soe_pass(r));
}
