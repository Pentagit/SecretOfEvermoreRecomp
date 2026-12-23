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

SOE_BIND(entity_child_reposition, 0x8FA7D3, RTL)
{
    SOE_AT(0xA7D3);
    uint16_t rec = DP16(r, DP_CHILD_RECORD);
    uint16_t ent = DP16(r, DP_PARENT_ENTITY);
    r->y = rec;
    r->x = ent;

    uint16_t flags = ABSI16(r, REC_FLAGS, rec);
    if ((flags & COMP_FLAG_HOLD) != 0u) {
        uint16_t tx = ABSI16(r, REC_TARGET_X, rec);
        uint16_t ex = ABSI16(r, ENT_POS_X, ent);
        r->a = tx;
        soe_cmp16(r, tx, ex);
        if (tx != ex) {
            SOE_AT(0xA7F2);
            return;
        }
        SOE_AT(0xA7E7);
        uint16_t ty = ABSI16(r, REC_TARGET_Y, rec);
        uint16_t ey = ABSI16(r, ENT_POS_Y, ent);
        r->a = ty;
        soe_cmp16(r, ty, ey);
        if (ty != ey) {
            SOE_AT(0xA7F2);
            return;
        }
        SOE_AT(0xA7EF);
        r->p &= (uint8_t)~(SOE_M | SOE_X);
        sub_8FA8C0_bind(r);
        return;
    }

    SOE_AT(0xA7F3);
    uint16_t cell = ABSI16(r, ENT_CELL, ent);
    DP16(r, DP_CELL_X) = cell;
    uint8_t plane = ABSI8(r, ENT_PLANE, ent);
    DP8(r, DP_PLANE) = plane;

    uint8_t target_plane = ABSI8(r, REC_TARGET_PLANE, rec);
    if (plane == target_plane) {
        SOE_AT(0xA806);
        if (cell == ABSI16(r, REC_TARGET_CELL, rec)) {
            SOE_AT(0xA80D);
            r->a = cell;
            soe_nz16(r, cell);
            soe_carry(r, true);
            r->p &= (uint8_t)~(SOE_M | SOE_X);
            sub_8FA8C0_bind(r);
            return;
        }
    }

    SOE_AT(0xA810);
    r->p &= (uint8_t)~SOE_V;
    if ((uint16_t)(rec + 3u) >= ABSI16(r, REC_FIFO_END, rec)) {
        SOE_AT(0xA81A);
        r->a = (uint16_t)(rec + 3u);
        soe_nz16(r, r->a);
        soe_carry(r, true);
        r->p &= (uint8_t)~(SOE_M | SOE_X);
        companion_waypoint_anchor_init_bind(r);
        return;
    }

    SOE_AT(0xA81D);
    uint16_t head_cell = ABSI16(r, REC_NODE_CELL, rec);
    if (cell == head_cell) {
        r->a = cell;
        soe_cmp16(r, cell, head_cell);
        return;
    }

    SOE_AT(0xA825);
    uint16_t next_cell = ABSI16(r, REC_NEXT_X, rec);
    if (cell == next_cell) {
        r->a = cell;
        r->p &= (uint8_t)~(SOE_M | SOE_X);
        soe_nz16(r, cell);
        soe_carry(r, true);
        companion_breadcrumb_fifo_delete_node_bind(r);
        rec = DP16(r, DP_CHILD_RECORD);
        r->y = rec;
        uint16_t anchor = ABSI16(r, REC_ANCHOR, rec);
        r->a = anchor;
        soe_cmp16(r, anchor, rec);
        if (anchor != rec) {
            SOE_AT(0xA837);
            anchor = (uint16_t)(anchor - 3u);
            ABSI16(r, REC_ANCHOR, rec) = anchor;
            r->a = anchor;
            soe_nz16(r, anchor);
            soe_carry(r, true);
        } else {
            SOE_AT(0xA83E);
        }
        return;
    }

    SOE_AT(0xA83F);
    uint8_t hx = (uint8_t)head_cell;
    uint8_t hy = (uint8_t)(head_cell >> 8);
    uint8_t nx = (uint8_t)next_cell;
    uint8_t ny = (uint8_t)(next_cell >> 8);

    if (hx != nx) {
        if (hx < nx) {
            SOE_AT(0xA84B);
            hx = (uint8_t)(hx + 1u);
        } else {
            SOE_AT(0xA84D);
            hx = (uint8_t)(hx - 1u);
        }
    } else {
        SOE_AT(0xA84E);
    }

    if (hy != ny) {
        if (hy < ny) {
            SOE_AT(0xA856);
            hy = (uint8_t)(hy + 1u);
        } else {
            SOE_AT(0xA858);
            hy = (uint8_t)(hy - 1u);
        }
    } else {
        SOE_AT(0xA859);
    }

    uint16_t step_cell = (uint16_t)((uint16_t)hx | ((uint16_t)hy << 8));
    if (step_cell == cell) {
        ABSI16(r, REC_NODE_CELL, rec) = step_cell;
        uint16_t cy = DP16(r, DP_CELL_Y);
        ABSI16(r, REC_NODE_Y_HI, rec) = cy;
        r->a = cy;
        soe_nz16(r, cy);
        soe_carry(r, true);
        return;
    }

    SOE_AT(0xA869);
    uint8_t dy = (uint8_t)(ABSI8(r, REC_NODE_Y_HI, rec) - DP8(r, DP_CELL_Y));
    uint8_t dx = (uint8_t)(ABSI8(r, REC_NODE_CELL, rec) - DP8(r, DP_CELL_X));
    r->a = (uint16_t)(((uint16_t)dy << 8) | dx);
    soe_nz8(r, dx);
    soe_carry(r, ABSI8(r, REC_NODE_CELL, rec) >= DP8(r, DP_CELL_X));
    r->p |= SOE_M;
    direction_index_from_signed_byte_pair_bind(r);

    r->p &= (uint8_t)~(SOE_M | SOE_X);
    r->a &= 0x00FFu;
    soe_nz16(r, r->a);
    companion_neighbor_cell_collision_test_bind(r);
    if ((r->p & SOE_C) == 0u) {
        SOE_AT(0xA885);
        companion_waypoint_anchor_init_bind(r);
        return;
    }

    SOE_AT(0xA888);
    rec = DP16(r, DP_CHILD_RECORD);
    r->y = rec;
    if (DP16(r, DP_CELL_X) != ABSI16(r, REC_NODE_CELL, rec)) {
        SOE_AT(0xA885);
        r->a = DP16(r, DP_CELL_X);
        soe_cmp16(r, r->a, ABSI16(r, REC_NODE_CELL, rec));
        companion_waypoint_anchor_init_bind(r);
        return;
    }
    SOE_AT(0xA891);
    if (DP16(r, DP_CELL_Y) != ABSI16(r, REC_NODE_Y_HI, rec)) {
        SOE_AT(0xA885);
        r->a = DP16(r, DP_CELL_Y);
        soe_cmp16(r, r->a, ABSI16(r, REC_NODE_Y_HI, rec));
        companion_waypoint_anchor_init_bind(r);
        return;
    }
    SOE_AT(0xA898);
    if ((uint16_t)(rec + 0x002Du) < ABSI16(r, REC_FIFO_END, rec)) {
        SOE_AT(0xA885);
        r->a = (uint16_t)(rec + 0x002Du);
        soe_nz16(r, r->a);
        soe_carry(r, false);
        companion_waypoint_anchor_init_bind(r);
        return;
    }

    r->a = (uint16_t)(rec + 0x002Du);
    soe_nz16(r, r->a);
    soe_carry(r, true);
    companion_breadcrumb_fifo_insert_node_bind(r);

    uint16_t x = DP16(r, DP_CHILD_RECORD);
    uint16_t y = DP16(r, DP_PARENT_ENTITY);
    r->x = x;
    r->y = y;
    ABSI16(r, REC_NODE_Y_HI, x) = ABSI16(r, ENT_PLANE_SUB, y);
    ABSI16(r, REC_NODE_CELL, x) = ABSI16(r, ENT_CELL, y);
    ABSI16(r, REC_ANCHOR, x) = x;
    ABSI16(r, REC_STEP_COUNT, x) = 0u;
    r->a = x;
    soe_nz16(r, x);
    companion_breadcrumb_advance_step_bind(r);
}
