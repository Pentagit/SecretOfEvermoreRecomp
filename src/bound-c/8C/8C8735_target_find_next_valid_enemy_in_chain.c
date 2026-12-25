/*
 * $8C:8735 target_find_next_valid_enemy_in_chain, RTL, 16-bit A, 16-bit X and Y.
 * Find next valid target candidate in active entity list.
 *
 * Finds next valid target candidate in active entity list. Asserts search bit `$0100` in `$05AD`. If incoming Y is zero,
 * starts at head `$3DDF`; otherwise advances to `+$5E,Y`. Filters each entity with `target_candidate_filter`
 * (`$8C:8658`). If candidate found, stores into `$0,X`, clears `$2,X`, and returns with carry clear; returns carry set
 * if end of list reached.
 *
 * Drafted from the asm by tools/c-to-rom/draft.mts; the description is the knowledge entry's (confirmed).
 */
#include "soe.h"
#include "soe_ram.h"

SOE_WRAM_DB(target_find_next_valid_enemy_in_chain)

SOE_ENTRY_DB(target_find_next_valid_enemy_in_chain, 0x8C8658)

SOE_BIND(target_find_next_valid_enemy_in_chain, 0x8C8735, RTL)
{
    SOE_AT(0x8735);
    ABS16(r, TARGET_REQUEST_MASK_ADDR) |= 0x0100u;
    r->a = r->y;
    r->x = ABS16(r, TARGET_SELECTION_ACTOR_LIST_PTR_ADDR);
    soe_nz16(r, r->a);
    if (r->a != 0) {
        goto at_8746;
    }
    SOE_AT(0x8741);
    r->y = ABS16(r, ACTIVE_ENTITY_HEAD_ADDR);
    soe_nz16(r, r->y);
    goto at_874A;
at_8746:
    SOE_AT_LOOP(0x8746, r);
    r->a = ABSI16(r, 0x005Eu, r->y);
    r->y = r->a;
    soe_nz16(r, r->y);
at_874A:
    SOE_AT(0x874A);
    if (r->p & SOE_Z) {
        goto at_875A;
    }
    SOE_AT(0x874C);
    soe_call_rtl(0x8C8658u, r);   /* target_candidate_filter */
    if (r->p & SOE_C) {
        goto at_8746;
    }
    SOE_AT(0x8752);
    ABSI16(r, DIRECT_PAGE_BLOCK_ADDR, r->x) = r->y;
    ABSI16(r, 0x0002u, r->x) = 0u;
    r->a = r->y;
    soe_nz16(r, r->a);
    return;
at_875A:
    SOE_AT(0x875A);
    ABSI16(r, DIRECT_PAGE_BLOCK_ADDR, r->x) = 0u;
    ABSI16(r, 0x0002u, r->x) = 0u;
    soe_carry(r, true);
}
