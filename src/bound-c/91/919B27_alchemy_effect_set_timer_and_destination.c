/*
 * $91:9B27 alchemy_effect_set_timer_and_destination, RTS, 16-bit A, 16-bit X and Y.
 * Set duration timer and destination address for alchemy effect slot.
 *
 * Unpacks duration timer and destination address from `$91:0002,X..$91:0004,X` into slot registers `+$54,Y` and
 * `+$56,Y`, advancing script PC `+$14,Y` by 6 bytes.
 *
 * Drafted from the asm by tools/c-to-rom/draft.mts; the description is the knowledge entry's (confirmed).
 */
#include "soe.h"
#include "soe_ram.h"

SOE_BIND(alchemy_effect_set_timer_and_destination, 0x919B27, RTS)
{
    SOE_AT(0x9B27);
    r->a = ABSI16(r, 0x0014u, r->y);
    r->x = r->a;
    SOE_LOAD(0x9B2A, r->x);
    soe_carry(r, false);
    r->a = soe_adc16(r, r->a, 6u);
    ABSI16(r, 0x0014u, r->y) = r->a;
    ABSI16(r, 0x0054u, r->y) = LONG16(0x910002u + r->x);
    r->a = LONG16(0x910004u + r->x);
    ABSI16(r, 0x0056u, r->y) = r->a;
    soe_nz16(r, r->a);
    soe_carry(r, true);
}
