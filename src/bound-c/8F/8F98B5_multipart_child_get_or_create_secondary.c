/*
 * $8F:98B5 — multipart_child_get_or_create_secondary (RTL)
 */

#include "soe.h"
#include "soe_ram.h"

void companion_waypoint_anchor_init_bind(soe_regs r);   /* $8F:9937 */

SOE_WRAM_DB(multipart_child_get_or_create_secondary)

SOE_ENTRY_DB(multipart_child_get_or_create_secondary, 0x8F9937)

/* The body is a draft (tools/c-to-rom/draft.mts --replace): the hand-written one was off where the recordings do not go
 * (the recomp's bind check: registers, flags or clocks). */
SOE_BIND(multipart_child_get_or_create_secondary, 0x8F98B5, RTL)
{
    SOE_AT(0x98B5);
    r->y = DP16(r, 0x4Cu);
    r->x = ABSI16(r, 0x006Cu, r->y);
    soe_nz16(r, r->x);
    if ((int16_t)r->x < 0) {
        SOE_AT(0x98C0);
        r->x = ABS16(r, ENTITY_FREE_LIST_HEAD_ADDR);
        if ((int16_t)r->x < 0) {
            SOE_AT(0x98DE);
            r->a = r->d;
            soe_nz16(r, r->a);
            for (;;) {
                SOE_AT_LOOP(0x98DF, r);
                r->y = ABSI16(r, ACTOR_PARENT_LINKS_ADDR, r->a);
                r->x = r->a;
                soe_cmp16(r, r->a, ABSI16(r, 0x006Au, r->y));
                if (r->a == ABSI16(r, 0x006Au, r->y)) {
                    goto at_98F4;
                }
                SOE_AT(0x98E8);
                soe_carry(r, false);
                r->a = soe_adc16(r, r->x, 0x0059u);
                soe_cmp16(r, r->a, 0x0216u);
                if (r->a == 0x0216u) {
                    break;
                }
            }
            SOE_AT(0x98F2);
            soe_carry(r, false);
            return;
        at_98F4:
            SOE_AT(0x98F4);
            ABSI16(r, 0x006Au, r->y) = 0xFFFFu;
            r->y = DP16(r, 0x4Cu);
        } else {
            SOE_AT(0x98C5);
            ABS16(r, ENTITY_FREE_LIST_HEAD_ADDR) = ABSI16(r, COMPANION_WAYPOINTS_BUF_ADDR, r->x);
        }
        SOE_AT(0x98CB);
        ABSI16(r, ACTOR_PARENT_LINKS_ADDR, r->x) = r->y;
        ABSI16(r, 0x006Cu, r->y) = r->x;
        DP16(r, 0x4Eu) = r->x;
        ABSI16(r, COMPANION_NAV_FLAGS_ADDR, r->x) = 0u;
        r->a = r->x;
        soe_nz16(r, r->a);
        companion_waypoint_anchor_init_bind(soe_pass(r));
        soe_carry(r, true);
        return;
    }
    SOE_AT(0x98BC);
    DP16(r, 0x4Eu) = r->x;
    soe_carry(r, true);
}
