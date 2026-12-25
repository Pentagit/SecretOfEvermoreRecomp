/*
 * $91:9D0C alchemy_formula_commit_clamped_hp_heal, RTS, 16-bit A, 16-bit X and Y.
 * Commit formula HP recovery clamped to maximum 999 HP.
 *
 * Advances script PC `+$14,Y` by 2 bytes. Reads formula heal amount `+$2A,Y`, clamps to a maximum of 999 HP (`#$03E7`),
 * and commits recovery to target entity `<$4C` via `entity_hp_heal_commit` (`$8F:C09A`).
 *
 * Drafted from the asm by tools/c-to-rom/draft.mts; the description is the knowledge entry's (confirmed).
 */
#include "soe.h"
#include "soe_ram.h"

SOE_ENTRY_DB(alchemy_formula_commit_clamped_hp_heal, 0x8FC09A)

SOE_BIND(alchemy_formula_commit_clamped_hp_heal, 0x919D0C, RTS)
{
    uint16_t saved_y;

    SOE_AT(0x9D0C);
    r->a = ABSI16(r, 0x0014u, r->y);
    ABSI16(r, 0x0014u, r->y) = (uint16_t)(r->a + 2u);
    saved_y = r->y;
    r->x = r->a;
    r->a = ABSI16(r, 0x002Au, r->y);
    r->y = DP16(r, 0x4Cu);
    soe_cmp16(r, r->a, 0x03E7u);
    if ((int16_t)(r->a - 0x03E7u) < 0) {
        SOE_AT(0x9D23);
        soe_call_rtl(0x8FC09Au, r);   /* entity_hp_heal_commit */
        r->y = saved_y;
        soe_nz16(r, r->y);
        soe_carry(r, true);
        return;
    }
    SOE_AT(0x9D20);
    r->a = 0x03E7u;
    soe_nz16(r, r->a);
    SOE_AT(0x9D23);
    soe_call_rtl(0x8FC09Au, r);   /* entity_hp_heal_commit */
    r->y = saved_y;
    soe_nz16(r, r->y);
    soe_carry(r, true);
}
