/*
 * $91:A74D alchemy_formula_cast_heal_party, RTS, 16-bit A, 16-bit X and Y.
 * Commit HP recovery to party members during healing formula cast.
 *
 * Heals boy and dog companion HP during party heal formula cast (e.g. Heal). Reads heal amount `$0A35` and commits to
 * boy entity `$4E89` via `entity_hp_heal_commit` (`$8F:C09A`). If dog is present (`$4F61 != 0`), reads dog heal amount
 * `$0A7F` and commits to dog entity `$4F37`. Terminates slot via `func_919B5C`.
 *
 * Drafted from the asm by tools/c-to-rom/draft.mts; the description is the knowledge entry's (confirmed).
 */
#include "soe.h"
#include "soe_ram.h"

void alchemy_effect_slot_deactivate_bind(soe_regs r);   /* $91:9B5C */

SOE_WRAM_DB(alchemy_formula_cast_heal_party)

SOE_ENTRY_DB(alchemy_formula_cast_heal_party, 0x8FC09A, 0x919B5C)

SOE_BIND(alchemy_formula_cast_heal_party, 0x91A74D, RTS)
{
    uint16_t saved_y;

    SOE_AT(0xA74D);
    saved_y = r->y;
    r->a = ABS16(r, BOY_STATS_ADDR + 0x0Fu);
    r->y = 0x4E89u;
    soe_nz16(r, r->y);
    soe_call_rtl(0x8FC09Au, r);   /* entity_hp_heal_commit */
    r->a = ABS16(r, ENTITY_COMPANION_DOG_ADDR + 0x2Au);
    if (r->a == 0) {
        SOE_AT(0xA767);
        r->y = saved_y;
        soe_nz16(r, r->y);
        alchemy_effect_slot_deactivate_bind(soe_pass(r));
        return;
    }
    SOE_AT(0xA75D);
    r->a = ABS16(r, DOG_STATS_ADDR + 0x0Fu);
    r->y = 0x4F37u;
    soe_nz16(r, r->y);
    soe_call_rtl(0x8FC09Au, r);   /* entity_hp_heal_commit */
    SOE_AT(0xA767);
    r->y = saved_y;
    soe_nz16(r, r->y);
    alchemy_effect_slot_deactivate_bind(soe_pass(r));
}
