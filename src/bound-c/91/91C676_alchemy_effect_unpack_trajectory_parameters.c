/*
 * $91:C676 alchemy_effect_unpack_trajectory_parameters, RTS, 16-bit A, 16-bit X and Y.
 * Unpack 3 trajectory parameter words into effect slot physics fields.
 *
 * Unpacks 3 trajectory/velocity parameter words from script table `$91:0002,X..$91:0006,X` into effect record fields
 * `+$16,Y`, `+$18,Y`, `+$1A,Y`, and `+$1C,Y`, and advances script PC `+$14,Y` by 8 bytes.
 *
 * Drafted from the asm by tools/c-to-rom/draft.mts; the description is the knowledge entry's (confirmed).
 */
#include "soe.h"
#include "soe_ram.h"

SOE_BIND(alchemy_effect_unpack_trajectory_parameters, 0x91C676, RTS)
{
    SOE_AT(0xC676);
    r->a = ABSI16(r, 0x0014u, r->y);
    r->x = r->a;
    SOE_LOAD(0xC679, r->x);
    soe_carry(r, false);
    r->a = soe_adc16(r, r->a, 8u);
    ABSI16(r, 0x0014u, r->y) = r->a;
    ABSI16(r, 0x0016u, r->y) = LONG16(0x910002u + r->x);
    r->a = LONG16(0x910004u + r->x);
    ABSI16(r, 0x0018u, r->y) = r->a;
    ABSI16(r, 0x001Au, r->y) = r->a;
    r->a = LONG16(0x910006u + r->x);
    ABSI16(r, 0x001Cu, r->y) = r->a;
    soe_nz16(r, r->a);
    soe_carry(r, false);
}
