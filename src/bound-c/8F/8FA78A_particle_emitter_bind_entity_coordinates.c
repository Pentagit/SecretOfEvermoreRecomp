/**
 * Routine: $8F:A78A (particle_emitter_bind_entity_coordinates)
 * Bank: $8F (ROM Offset: $0FA78A)
 * Calling convention: RTL
 */

#include "soe.h"
#include "soe_dp.h"
#include "soe_ram.h"

void companion_waypoint_history_poll_bind(soe_regs r);

/**
 * Copies the target entity's pixel and coarse tile coordinates into the
 * companion waypoint / emitter record at $4E, clears its active timer, and
 * tail-jumps into the proximity evaluation helper ($8F:A723).
 */
SOE_ENTRY_DB(particle_emitter_bind_entity_coordinates, 0x8FA723)

/* The body is a draft (tools/c-to-rom/draft.mts --replace): the hand-written one was off where the recordings do not go
 * (the recomp's bind check: registers, flags or clocks). */
SOE_BIND(particle_emitter_bind_entity_coordinates, 0x8FA78A, RTL)
{
    SOE_AT(0xA78A);
    r->x = DP16(r, 0x4Eu);
    ABSI16(r, COMPANION_WAYPOINT_TARGET_X_ADDR, r->x) = ABSI16(r, 0x001Au, r->y);
    ABSI16(r, COMPANION_WAYPOINT_TARGET_Y_ADDR, r->x) = ABSI16(r, 0x001Cu, r->y);
    ABSI16(r, COMPANION_WAYPOINT_16_COORDS_ADDR + 1u, r->x) = ABSI16(r, 0x0017u, r->y);
    r->a = ABSI16(r, 0x0062u, r->y);
    ABSI16(r, COMPANION_WAYPOINT_16_COORDS_ADDR, r->x) = r->a;
    ABSI16(r, ACTOR_PARENT_LINKS_ADDR + 2u, r->x) = 0u;
    soe_nz16(r, r->a);
    companion_waypoint_history_poll_bind(soe_pass(r));
}
