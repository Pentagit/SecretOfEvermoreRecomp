/*
 * $91:9E66 alchemy_formula_apply_damage_to_target_list, RTS, 16-bit A, 16-bit X and Y.
 * Apply formula offensive damage across all linked target entities.
 *
 * Applies formula damage across all linked target entities at `+$2E,Y`. Toggles damage target flag `+$14,Y`, triggers
 * damage resolution via `func_8FC0A5` (`$8F:C0A5`), and advances script pointer `+$14,Y` by 2.
 *
 * Drafted from the asm by tools/c-to-rom/draft.mts; the description is the knowledge entry's (confirmed).
 */
#include "soe.h"
#include "soe_ram.h"

void entity_hp_add_clamped_bind(soe_regs r);   /* $8F:C0A5 */

SOE_ENTRY_DB(alchemy_formula_apply_damage_to_target_list, 0x8FC0A5)

SOE_BIND(alchemy_formula_apply_damage_to_target_list, 0x919E66, RTS)
{
    uint16_t saved_y;
    uint16_t saved_y_2;

    SOE_AT(0x9E66);
    saved_y = r->y;
    for (;;) {
        SOE_AT_LOOP(0x9E7C, r);
        r->a = ABSI16(r, 0x002Eu, r->y);
        if (r->a == 0) {
            break;
        }
        SOE_AT(0x9E69);
        saved_y_2 = r->y;
        SOE_PUSH(0x9E69, saved_y_2);
        ABSI16(r, 0x0014u, r->a) ^= 0x0100u;
        r->y = r->a;
        r->a = r->d;
        soe_nz16(r, r->a);
        entity_hp_add_clamped_bind(soe_pass(r));
        r->y = (uint16_t)(saved_y_2 + 2u);
        soe_nz16(r, r->y);
    }
    SOE_AT(0x9E81);
    r->a = (uint16_t)(ABSI16(r, 0x0014u, saved_y) + 2u);
    ABSI16(r, 0x0014u, saved_y) = r->a;
    r->y = saved_y;
    soe_nz16(r, r->a);
    soe_carry(r, true);
}
