/*
 * $91:9ED6 alchemy_effect_copy_secondary_target_chain, RTS, 16-bit A, 16-bit X and Y.
 * Copy secondary target entity chain to primary target list.
 *
 * Copies secondary target entity chain from `+$30,Y` into primary target list `+$2E,Y`. If secondary chain is empty,
 * advances script PC `+$14,Y` by 4 bytes; otherwise branches to jump target `$91:0002,X`.
 *
 * Drafted from the asm by tools/c-to-rom/draft.mts; the description is the knowledge entry's (confirmed).
 */
#include "soe.h"
#include "soe_ram.h"

SOE_BIND(alchemy_effect_copy_secondary_target_chain, 0x919ED6, RTS)
{
    SOE_AT(0x9ED6);
    DP16(r, 0x6Cu) = r->y;
    r->a = ABSI16(r, 0x0030u, r->y);
    soe_nz16(r, r->a);
    if (r->a == 0) {
        SOE_AT(0x9EFA);
        r->a = ABSI16(r, 0x0014u, r->y);
        soe_carry(r, false);
        r->x = r->a;
        r->a = soe_adc16(r, r->a, 4u);
        ABSI16(r, 0x0014u, r->y) = r->a;
        soe_carry(r, true);
        return;
    }
    for (;;) {
        SOE_AT_LOOP(0x9EDD, r);
        r->a = ABSI16(r, 0x0030u, r->y);
        ABSI16(r, 0x002Eu, r->y) = r->a;
        soe_carry(r, true);
        if (r->a == 0) {
            break;
        }
        SOE_AT(0x9EE8);
        r->y += 2u;
        soe_nz16(r, r->y);
    }
    SOE_AT(0x9EEC);
    r->y = DP16(r, 0x6Cu);
    r->x = ABSI16(r, 0x0014u, r->y);
    SOE_LOAD(0x9EEE, r->x);
    r->a = LONG16(0x910002u + r->x);
    ABSI16(r, 0x0014u, r->y) = r->a;
    soe_nz16(r, r->a);
    soe_carry(r, true);
}
