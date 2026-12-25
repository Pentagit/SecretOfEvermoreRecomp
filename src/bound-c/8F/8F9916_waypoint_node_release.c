/*
 * $8F:9916 waypoint_node_release (knowledge/routines/waypoint_node_release.md), RTL, 16-bit A and X.
 *
 * Push a waypoint node X back onto the free list:
 * Clears node state $3C14,x, sets $3BC9,x to current free head $3BC7, updates head $3BC7 = X.
 * Returns A = $FFFF.
 */

#include "soe.h"
#include "soe_ram.h"

SOE_WRAM_DB(waypoint_node_release)

/* The body is a draft (tools/c-to-rom/draft.mts --replace): the hand-written one was off where the recordings do not go
 * (the recomp's bind check: registers, flags or clocks). */
SOE_BIND(waypoint_node_release, 0x8F9916, RTL)
{
    SOE_AT(0x9916);
    ABSI16(r, ACTOR_PARENT_LINKS_ADDR, r->x) = 0u;
    ABSI16(r, COMPANION_WAYPOINTS_BUF_ADDR, r->x) = ABS16(r, ENTITY_FREE_LIST_HEAD_ADDR);
    ABS16(r, ENTITY_FREE_LIST_HEAD_ADDR) = r->x;
    r->a = 0xFFFFu;
    soe_nz16(r, r->a);
}
