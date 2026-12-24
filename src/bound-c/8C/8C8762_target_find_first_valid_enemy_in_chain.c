/*
 * $8C:8762 target_find_first_valid_enemy_in_chain, RTL, 16-bit A, 16-bit X and Y.
 * Find first valid target candidate in active entity chain.
 *
 * Traverses the active entity linked list starting at `$3DDF` (following next pointer `+$5E,Y`) to find the first valid
 * targeting candidate. Sets flag bit `$0100` in `$05AD`, filters each entity with `target_candidate_filter`
 * (`$8C:8658`), and if valid, saves target pointer into `$0,X` and returns with carry clear; returns carry set if no
 * target satisfies candidate criteria.
 *
 * Drafted from the asm by tools/c-to-rom/draft.mts; the description is the knowledge entry's (confirmed).
 */
#include "soe.h"
#include "soe_ram.h"

SOE_WRAM_DB(target_find_first_valid_enemy_in_chain)

SOE_ENTRY_DB(target_find_first_valid_enemy_in_chain, 0x8C8658)

SOE_BIND(target_find_first_valid_enemy_in_chain, 0x8C8762, RTL)
{
    uint16_t saved_y;

    SOE_AT(0x8762);
    ABS16(r, TARGET_REQUEST_MASK_ADDR) |= 0x0100u;
    r->x = ABS16(r, TARGET_SELECTION_ACTOR_LIST_PTR_ADDR);
    ABSI16(r, DIRECT_PAGE_BLOCK_ADDR, r->x) = 0u;
    ABSI16(r, 0x0002u, r->x) = 0u;
    saved_y = r->y;
    r->y = ABS16(r, ACTIVE_ENTITY_HEAD_ADDR);
    if (r->y == 0) {
        SOE_AT(0x8798);
        r->a = saved_y;
        soe_nz16(r, r->a);
        soe_carry(r, true);
        return;
    }
    SOE_AT(0x8777);
    r->a = r->y;
    soe_cmp16(r, r->y, saved_y);
    if (r->y == saved_y) {
        SOE_AT(0x8798);
        r->a = saved_y;
        soe_nz16(r, r->a);
        soe_carry(r, true);
        return;
    }
    for (;;) {
        SOE_AT_LOOP(0x877C, r);
        soe_call_rtl(0x8C8658u, r);   /* target_candidate_filter */
        if (!(r->p & SOE_C)) {
            SOE_AT(0x8782);
            ABSI16(r, DIRECT_PAGE_BLOCK_ADDR, r->x) = r->y;
        }
        SOE_AT(0x8786);
        r->a = ABSI16(r, 0x005Eu, r->y);
        if (r->a == 0) {
            SOE_AT(0x8798);
            r->a = saved_y;
            soe_nz16(r, r->a);
            soe_carry(r, true);
            return;
        }
        SOE_AT(0x878B);
        r->y = r->a;
        soe_cmp16(r, r->a, saved_y);
        if (r->a == saved_y) {
            break;
        }
    }
    SOE_AT(0x8790);
    if (ABSI16(r, DIRECT_PAGE_BLOCK_ADDR, r->x) == 0) {
        SOE_AT(0x8798);
        r->a = saved_y;
        soe_nz16(r, r->a);
        soe_carry(r, true);
        return;
    }
    SOE_AT(0x8795);
    r->a = saved_y;
    soe_nz16(r, r->a);
    soe_carry(r, false);
}
