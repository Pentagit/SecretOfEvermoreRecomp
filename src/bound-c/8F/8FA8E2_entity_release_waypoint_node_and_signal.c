/**
 * Routine: $8F:A8E2 (entity_release_waypoint_node_and_signal)
 * Bank: $8F (ROM Offset: $0FA8E2)
 * Calling convention: RTL
 */

#include "soe.h"
#include "soe_ram.h"

void wram_word_or_mask_at_x_plus_9_bind(soe_regs r);   /* $8C:CFF4 */
void waypoint_node_release_bind(soe_regs r);   /* $8F:9916 */


SOE_ENTRY_DB(entity_release_waypoint_node_and_signal, 0x8F9916)

/* The body is a draft (tools/c-to-rom/draft.mts --replace): the hand-written one was off where the recordings do not go
 * (the recomp's bind check: registers, flags or clocks). */
SOE_BIND(entity_release_waypoint_node_and_signal, 0x8FA8E2, RTL)
{
    SOE_AT(0xA8E2);
    r->y = DP16(r, 0x4Cu);
    r->x = ABSI16(r, 0x006Cu, r->y);
    if ((int16_t)r->x < 0) {
        SOE_AT(0xA902);
        r->a = ABSI16(r, 0x0014u, r->y) & 0xF7FFu;
        ABSI16(r, 0x0014u, r->y) = r->a;
        soe_nz16(r, r->a);
        return;
    }
    SOE_AT(0xA8E9);
    r->a = ABSI16(r, WAYPOINT_NODE_COORDS_PRE_PAD_ADDR + 2u, r->x);
    soe_nz16(r, r->a);
    if (r->a != 0) {
        SOE_AT(0xA8EE);
        r->y = ABSI16(r, WAYPOINT_NODE_COORDS_PRE_PAD_ADDR, r->x);
        r->x = r->y;
        soe_nz16(r, r->x);
        wram_word_or_mask_at_x_plus_9_bind(soe_pass(r));
        r->y = DP16(r, 0x4Cu);
        r->x = ABSI16(r, 0x006Cu, r->y);
        soe_nz16(r, r->x);
    }
    SOE_AT(0xA8FB);
    waypoint_node_release_bind(soe_pass(r));
    ABSI16(r, 0x006Cu, r->y) = r->a;
    SOE_AT(0xA902);
    r->a = ABSI16(r, 0x0014u, r->y) & 0xF7FFu;
    ABSI16(r, 0x0014u, r->y) = r->a;
    soe_nz16(r, r->a);
}

SOE_BIND(sub_8FA8C0, 0x8FA8C0, RTL) {
    SOE_AT(0xA8C0);
    uint16_t a = r->y;
    r->a = a;
    soe_nz16(r, a);
    uint16_t target = ABSI16(r, 0x006Cu, r->x);
    soe_cmp16(r, a, target);
    if (a == target) {
        entity_release_waypoint_node_and_signal_bind(r);
        return;
    }
    SOE_AT(0xA8CA);
    soe_carry(r, false);
    a = soe_adc16(r, a, 0x0003u);
    r->a = a;
    ABSI16(r, 0x3BFFu, r->y) = a;
    ABSI16(r, 0x3C10u, r->y) = 0xFFFFu;
    ABSI16(r, 0x3BC9u, r->y) = DP16(r, 0x66u);
    uint16_t val67 = DP16(r, 0x67u);
    ABSI16(r, 0x3BCAu, r->y) = val67;
    r->a = val67;
    soe_nz16(r, val67);
}
