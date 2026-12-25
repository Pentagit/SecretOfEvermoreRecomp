/*
 * $91:AC84 alchemy_cleanse_party_status_effects, RTS, 16-bit A, 16-bit X and Y.
 * Cleanse all negative status effects from active party members.
 *
 * Cleanses negative status effects across party members (Boy entity `$0F3E` and Dog entity `$0F40`). Invokes status
 * clearer `func_91ACBD` (`$91:ACBD`) on all entity slots and advances script PC `+$14,Y` by 2.
 *
 * Drafted from the asm by tools/c-to-rom/draft.mts; the description is the knowledge entry's (confirmed).
 */
#include "soe.h"
#include "soe_ram.h"

void entity_status_collect_active_proc_bitmask_bind(soe_regs r);   /* $91:ACBD */

SOE_ENTRY_DB(alchemy_cleanse_party_status_effects, 0x91ACBD)

SOE_BIND(alchemy_cleanse_party_status_effects, 0x91AC84, RTS)
{
    uint16_t saved_y;

    SOE_AT(0xAC84);
    saved_y = r->y;
    DP16(r, 0x16u) = 0u;
    ABS16(r, STATUS_CLEANSE_ACTIVE_FLAG_ADDR) = 0u;
    r->y = ABS16(r, ENTITY_PTR_BOY_ADDR);
    soe_nz16(r, r->y);
    do {
        SOE_AT_LOOP(0xAC8D, r);
        entity_status_collect_active_proc_bitmask_bind(soe_pass(r));
        soe_cmp16(r, r->y, 0x4EA1u);
    } while (r->y != 0x4EA1u);
    SOE_AT(0xAC95);
    r->a = DP16(r, 0x16u);
    r->y = ABS16(r, ENTITY_PTR_BOY_ADDR);
    ABSI16(r, 0x009Au, r->y) = r->a;
    DP16(r, 0x16u) = 0u;
    r->y = ABS16(r, ENTITY_PTR_DOG_ADDR);
    soe_nz16(r, r->y);
    do {
        SOE_AT_LOOP(0xACA2, r);
        entity_status_collect_active_proc_bitmask_bind(soe_pass(r));
        soe_cmp16(r, r->y, 0x4F4Fu);
    } while (r->y != 0x4F4Fu);
    SOE_AT(0xACAA);
    r->y = ABS16(r, ENTITY_PTR_DOG_ADDR);
    ABSI16(r, 0x009Au, r->y) = DP16(r, 0x16u);
    r->a = (uint16_t)(ABSI16(r, 0x0014u, saved_y) + 2u);
    ABSI16(r, 0x0014u, saved_y) = r->a;
    r->y = saved_y;
    soe_nz16(r, r->a);
    soe_carry(r, true);
}
