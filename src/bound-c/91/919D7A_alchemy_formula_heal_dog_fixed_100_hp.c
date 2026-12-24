/*
 * $91:9D7A alchemy_formula_heal_dog_fixed_100_hp, RTS, 16-bit A, 16-bit X and Y.
 * Commit fixed 100 HP recovery to companion dog entity.
 *
 * Advances script PC `+$14,Y` by 2 bytes. Passes fixed heal amount 100 HP (`#$0064`), sets target to dog entity `$4F37`,
 * and commits HP healing via `func_8FC0A5` (`$8F:C0A5`).
 *
 * Drafted from the asm by tools/c-to-rom/draft.mts; the description is the knowledge entry's (confirmed).
 */
#include "soe.h"
#include "soe_ram.h"

void entity_hp_add_clamped_bind(soe_regs r);   /* $8F:C0A5 */

SOE_ENTRY_DB(alchemy_formula_heal_dog_fixed_100_hp, 0x8FC0A5)

SOE_BIND(alchemy_formula_heal_dog_fixed_100_hp, 0x919D7A, RTS)
{
    uint16_t saved_y;

    SOE_AT(0x9D7A);
    r->a = ABSI16(r, 0x0014u, r->y);
    ABSI16(r, 0x0014u, r->y) = (uint16_t)(r->a + 2u);
    saved_y = r->y;
    r->x = r->a;
    r->a = 0x0064u;
    r->y = 0x4F37u;
    soe_nz16(r, r->y);
    entity_hp_add_clamped_bind(soe_pass(r));
    r->y = saved_y;
    soe_nz16(r, r->y);
    soe_carry(r, true);
}
