/**
 * Routine: $8F:A7AA (waypoint_set_target_coordinates)
 * Bank: $8F (ROM Offset: $0FA7AA)
 * Calling convention: RTL
 */

#include "soe.h"
#include "soe_dp.h"
#include "soe_ram.h"

void companion_waypoint_history_poll_bind(soe_regs r);

/**
 * Stores destination coordinates from DP $46/$48/$44 into the waypoint slot at
 * $4E (both pixel coordinates and 16px tile coordinates), clears $3C16,x, and
 * tail-jumps to the proximity evaluation helper ($8F:A723).
 */
SOE_ENTRY_DB(waypoint_set_target_coordinates, 0x8FA723)

/* The body is a draft (tools/c-to-rom/draft.mts --replace): the hand-written one was off where the recordings do not go
 * (the recomp's bind check: registers, flags or clocks). */
SOE_BIND(waypoint_set_target_coordinates, 0x8FA7AA, RTL)
{
    bool kept;

    SOE_AT(0xA7AA);
    r->a = DP16(r, 0x46u);
    r->x = DP16(r, 0x4Eu);
    ABSI16(r, COMPANION_WAYPOINT_TARGET_X_ADDR, r->x) = r->a;
    ABSI16(r, COMPANION_WAYPOINT_16_COORDS_ADDR, r->x) = r->a >> 4;
    r->a = DP16(r, 0x48u);
    ABSI16(r, COMPANION_WAYPOINT_TARGET_Y_ADDR, r->x) = r->a;
    kept = ((r->a >> 3) & 1u) != 0;
    r->a = r->a >> 4;
    ABSI8(r, COMPANION_WAYPOINT_16_COORDS_ADDR + 1u, r->x) = SOE_A8(r);
    soe_set_a8(r, DP8(r, 0x44u));
    ABSI8(r, COMPANION_WAYPOINT_16_COORDS_ADDR + 2u, r->x) = SOE_A8(r);
    ABSI16(r, ACTOR_PARENT_LINKS_ADDR + 2u, r->x) = 0u;
    soe_nz8(r, SOE_A8(r));
    soe_carry(r, kept);
    companion_waypoint_history_poll_bind(soe_pass(r));
}
