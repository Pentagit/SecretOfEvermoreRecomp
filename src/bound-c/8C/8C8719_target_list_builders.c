/*
 * $8C:8719 target_list_builders, RTL, 16-bit A, 16-bit X and Y.
 * Target list builders — current, next, previous, all (at most 8).
 *
 * Builds the list of entities a spell, item or cursor will act on. The game asks for one of four things: keep the
 * current target if it is still valid, step to the next or previous valid entity (the target cursor), or take every
 * valid entity at once (an "all enemies" spell). Valid means `target_candidate_filter` accepts it for the rules in
 * `$05AD`. Nothing here asks whether an entity is drawn, so an entity that is on screen but invisible can still be
 * picked.
 *
 * Drafted from the asm by tools/c-to-rom/draft.mts; the description is the knowledge entry's (confirmed).
 */
#include "soe.h"
#include "soe_ram.h"

SOE_WRAM_DB(target_list_builders)

SOE_ENTRY_DB(target_list_builders, 0x8C8658)

SOE_BIND(target_list_builders, 0x8C8719, RTL)
{
    SOE_AT(0x8719);
    ABS16(r, TARGET_REQUEST_MASK_ADDR) |= 0x0100u;
    r->a = 0x0100u;
    r->x = ABS16(r, TARGET_SELECTION_ACTOR_LIST_PTR_ADDR);
    soe_nz16(r, r->y);
    soe_carry(r, true);
    if (r->y != 0) {
        SOE_AT(0x8727);
        soe_call_rtl(0x8C8658u, r);   /* target_candidate_filter */
        if (!(r->p & SOE_C)) {
            SOE_AT(0x872D);
            ABSI16(r, DIRECT_PAGE_BLOCK_ADDR, r->x) = r->y;
            ABSI16(r, 0x0002u, r->x) = 0u;
            r->a = r->y;
            soe_nz16(r, r->a);
            return;
        }
    }
    SOE_AT(0x8741);
    r->y = ABS16(r, ACTIVE_ENTITY_HEAD_ADDR);
    soe_nz16(r, r->y);
    for (;;) {
        SOE_AT_LOOP(0x874A, r);
        if (r->p & SOE_Z) {
            SOE_AT(0x875A);
            ABSI16(r, DIRECT_PAGE_BLOCK_ADDR, r->x) = 0u;
            ABSI16(r, 0x0002u, r->x) = 0u;
            soe_carry(r, true);
            return;
        }
        SOE_AT(0x874C);
        soe_call_rtl(0x8C8658u, r);   /* target_candidate_filter */
        if (r->p & SOE_C) {
            SOE_AT(0x8746);
            r->a = ABSI16(r, 0x005Eu, r->y);
            r->y = r->a;
            soe_nz16(r, r->y);
        } else {
            SOE_AT(0x8752);
            ABSI16(r, DIRECT_PAGE_BLOCK_ADDR, r->x) = r->y;
            ABSI16(r, 0x0002u, r->x) = 0u;
            r->a = r->y;
            soe_nz16(r, r->a);
            return;
        }
    }
}
