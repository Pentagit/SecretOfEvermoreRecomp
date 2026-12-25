/*
 * $91:9C3E alchemy_effect_acquire_target_entities, RTS, 16-bit A, 16-bit X and Y.
 * Filter and acquire target entities matching attack criteria.
 *
 * Filters candidate entities linked at `+$2E,Y`: tests target flag bit 4 in `+$14,X`, clears untargetable flag `$1000`
 * in `+$10,X`, records matched targets, and advances script PC `+$14,Y` by 2 bytes.
 *
 * Drafted from the asm by tools/c-to-rom/draft.mts; the description is the knowledge entry's (confirmed).
 */
#include "soe.h"
#include "soe_ram.h"

SOE_BIND(alchemy_effect_acquire_target_entities, 0x919C3E, RTS)
{
    SOE_AT(0x9C3E);
    r->a = DP16(r, 0x4Cu);
    soe_cmp16(r, r->a, 0x4E89u);
    if (r->a == 0x4E89u) {
        SOE_AT(0x9C7C);
        r->a = (uint16_t)(ABSI16(r, 0x0014u, r->y) + 2u);
        ABSI16(r, 0x0014u, r->y) = r->a;
        soe_nz16(r, r->a);
        soe_carry(r, true);
        return;
    }
    SOE_AT(0x9C45);
    DP16(r, 0x6Cu) = r->y;
    DP16(r, 0x02u) = 0u;
    for (;;) {
        SOE_AT_LOOP(0x9C49, r);
        r->x = ABSI16(r, 0x002Eu, r->y);
        if (r->x == 0) {
            break;
        }
        SOE_AT(0x9C4E);
        r->a = ABSI16(r, 0x0014u, r->x);
        if ((r->a & 0x0010u) != 0) {
            SOE_AT(0x9C56);
            DP16(r, 0x02u)++;
            ABSI16(r, 0x0010u, r->x) &= 0xEFFFu;
            r->a = DP16(r, 0x4Cu);
            ABSI16(r, 0x002Eu, r->y) = r->a;
        }
        SOE_AT(0x9C66);
        r->y += 2u;
        soe_nz16(r, r->y);
    }
    SOE_AT(0x9C6A);
    r->a = DP16(r, 0x02u);
    r->y = DP16(r, 0x6Cu);
    if (r->a != 2u) {
        SOE_AT(0x9C7C);
        r->a = (uint16_t)(ABSI16(r, 0x0014u, r->y) + 2u);
        ABSI16(r, 0x0014u, r->y) = r->a;
        soe_nz16(r, r->a);
        soe_carry(r, true);
        return;
    }
    SOE_AT(0x9C73);
    ABSI16(r, 0x002Eu, r->y) = DP16(r, 0x4Cu);
    ABSI16(r, 0x0030u, r->y) = r->d;
    SOE_AT(0x9C7C);
    r->a = (uint16_t)(ABSI16(r, 0x0014u, r->y) + 2u);
    ABSI16(r, 0x0014u, r->y) = r->a;
    soe_nz16(r, r->a);
    soe_carry(r, true);
}
