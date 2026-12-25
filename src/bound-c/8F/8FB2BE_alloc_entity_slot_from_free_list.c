/*
 * $8F:B2BE — alloc_entity_slot_from_free_list (RTL)
 */

#include "soe.h"
#include "soe_ram.h"

SOE_WRAM_DB(alloc_entity_slot_from_free_list)

/* The body is a draft (tools/c-to-rom/draft.mts --replace): the hand-written one was off where the recordings do not go
 * (the recomp's bind check: registers, flags or clocks). */
SOE_BIND(alloc_entity_slot_from_free_list, 0x8FB2BE, RTL)
{
    SOE_AT(0xB2BE);
    r->x = ABS16(r, ENTITY_RECORD_FREE_HEAD_ADDR);
    soe_nz16(r, r->x);
    if (r->x == 0) {
        SOE_AT(0xB2DD);
        soe_stp();
        return;
    }
    SOE_AT(0xB2C3);
    DP16(r, 0x4Cu) = r->x;
    ABS16(r, ENTITY_RECORD_FREE_HEAD_ADDR) = ABSI16(r, 0x005Eu, r->x);
    ABSI16(r, 0x005Eu, r->x) = ABS16(r, ACTIVE_COMPANION_HEAD_ADDR);
    ABS16(r, ACTIVE_COMPANION_HEAD_ADDR) = r->x;
    ABSI16(r, 0x0010u, r->x) = 0x0200u;
    r->a = 0x0200u;
    r->y = DP16(r, 0x4Cu);
    soe_nz16(r, r->y);
}
