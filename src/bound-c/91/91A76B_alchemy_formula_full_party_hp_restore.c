/*
 * $91:A76B alchemy_formula_full_party_hp_restore, RTS, 16-bit A, 16-bit X and Y.
 * Restore target entity HP to maximum character stat value.
 *
 * Grants full HP recovery to target entity `+$2E,Y`. Reads maximum HP stat from character definition table `$8E:000F,X`,
 * commits full heal via `entity_hp_heal_commit` (`$8F:C09A`), and advances script PC `+$14,Y` by 2.
 *
 * Drafted from the asm by tools/c-to-rom/draft.mts; the description is the knowledge entry's (confirmed).
 */
#include "soe.h"
#include "soe_ram.h"

SOE_ENTRY_DB(alchemy_formula_full_party_hp_restore, 0x8FC09A)

SOE_BIND(alchemy_formula_full_party_hp_restore, 0x91A76B, RTS)
{
    uint16_t saved_y;

    SOE_AT(0xA76B);
    saved_y = r->y;
    r->y = ABSI16(r, 0x002Eu, r->y);
    r->x = ABSI16(r, 0x0060u, r->y);
    SOE_LOAD(0xA770, r->x);
    r->a = LONG16(0x8E000Fu + r->x);
    soe_nz16(r, r->a);
    soe_call_rtl(0x8FC09Au, r);   /* entity_hp_heal_commit */
    r->a = (uint16_t)(ABSI16(r, 0x0014u, saved_y) + 2u);
    ABSI16(r, 0x0014u, saved_y) = r->a;
    r->y = saved_y;
    soe_nz16(r, r->a);
    soe_carry(r, true);
}
