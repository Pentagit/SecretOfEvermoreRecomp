/**
 * Routine: $8F:CD4D (entity_unfreeze_mobilize)
 * Bank: $8F (ROM Offset: $0FCD4D)
 * Calling convention: RTL
 */

#include "soe.h"

void entity_release_waypoint_node_and_signal_bind(soe_regs r);   /* $8F:A8E2 */
void companion_waypoint_anchor_init_bind(soe_regs r);   /* $8F:9937 */


SOE_ENTRY_DB(entity_unfreeze_mobilize, 0x8FA8E2, 0x8F9937)

/* The body is a draft (tools/c-to-rom/draft.mts --replace): the hand-written one was off where the recordings do not go
 * (the recomp's bind check: registers, flags or clocks). */
SOE_BIND(entity_unfreeze_mobilize, 0x8FCD4D, RTL)
{
    SOE_AT(0xCD4D);
    entity_release_waypoint_node_and_signal_bind(soe_pass(r));
    ABSI16(r, 0x0010u, r->y) &= 0xDFDEu;
    ABSI16(r, 0x0012u, r->y) &= 0xFCFFu;
    ABSI16(r, 0x0078u, r->y) = r->d;
    r->a = r->d;
    soe_cmp16(r, r->y, 0x4E89u);
    if (r->y < 0x4E89u) {
        SOE_AT(0xCD77);
        return;
    }
    SOE_AT(0xCD6C);
    r->x = ABSI16(r, 0x0098u, r->y);
    soe_nz16(r, r->x);
    if ((int16_t)r->x < 0) {
        SOE_AT(0xCD77);
        return;
    }
    SOE_AT(0xCD71);
    DP16(r, 0x4Eu) = r->x;
    companion_waypoint_anchor_init_bind(soe_pass(r));
    SOE_AT(0xCD77);
}
