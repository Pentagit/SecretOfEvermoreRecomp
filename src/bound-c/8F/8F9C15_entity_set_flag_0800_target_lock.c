/*
 * $8F:9C15 entity_set_flag_0800_target_lock
 * (knowledge/routines/entity_set_flag_0800_target_lock.md), RTL, 16-bit A, X, Y.
 *
 * Sets bit 11 ($0800) on the current entity's flags (+$10,y) and tail-branches into
 * companion_waypoint_prune_and_steer+$04 ($8F:9C28).
 */
#include "soe.h"
#include "soe_dp.h"

#define ENT_FLAGS        0x0010u
#define ENT_FLAG_TARGET  0x0800u

SOE_BIND(entity_set_flag_0800_target_lock, 0x8F9C15, RTL)
{
    SOE_AT(0x9C15);
    uint16_t x = DP16(r, DP_CHILD_RECORD);
    uint16_t y = DP16(r, DP_PARENT_ENTITY);
    r->x = x;
    r->y = y;

    uint16_t flags = (uint16_t)(ABSI16(r, ENT_FLAGS, y) | ENT_FLAG_TARGET);
    ABSI16(r, ENT_FLAGS, y) = flags;
    r->a = flags;
    soe_nz16(r, flags);
    soe_call_rtl(0x8F9C28u, r);
}
