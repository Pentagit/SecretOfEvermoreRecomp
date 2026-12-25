/**
 * Routine: $8F:9DA6 (sub_8F9DA6)
 * Bank: $8F (ROM Offset: $0F9DA6)
 * Calling convention: RTL
 */

#include "soe.h"
#include "soe_ram.h"

void entity_cardinal_facing_direction_resolve_bind(soe_regs r);   /* $8F:9DBD */
void entity_release_waypoint_node_and_signal_bind(soe_regs r);   /* $8F:A8E2 */


SOE_ENTRY_DB(sub_8F9DA6, 0x8F9DBD, 0x8FA8E2)

/* The body is a draft (tools/c-to-rom/draft.mts --replace): the hand-written one was off where the recordings do not go
 * (the recomp's bind check: registers, flags or clocks). */
SOE_BIND(sub_8F9DA6, 0x8F9DA6, RTL)
{
    SOE_AT(0x9DA6);
    r->y = DP16(r, 0x4Eu);
    r->a = ABSI16(r, COMPANION_WAYPOINT_TARGET_Y_ADDR, r->y);
    r->x = ABSI16(r, COMPANION_WAYPOINT_TARGET_X_ADDR, r->y);
    r->y = DP16(r, 0x4Cu);
    soe_nz16(r, r->y);
    entity_cardinal_facing_direction_resolve_bind(soe_pass(r));
    r->a = ABSI16(r, 0x0064u, r->y);
    soe_nz16(r, r->a);
    if (r->a != 0) {
        SOE_AT(0x9DBC);
        return;
    }
    SOE_AT(0x9DB8);
    entity_release_waypoint_node_and_signal_bind(soe_pass(r));
    SOE_AT(0x9DBC);
}
