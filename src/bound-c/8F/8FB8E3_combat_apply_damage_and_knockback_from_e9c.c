/*
 * $8F:B8E3 combat_apply_damage_and_knockback_from_e9c, RTS, 16-bit A, 16-bit X and Y.
 * Damage mitigation and knockback reaction pipeline.
 *
 * Reads raw strike power stored at `$0E9C`, executes defense calculation via `func_8FC06D` (`$8F:C06D`), and dispatches
 * physical knockback / hit stun reaction via `dispatch_hit_reaction_and_knockback` (`$8F:C0D3`). Concludes with `SEC` /
 * `RTS` to signal damage successfully applied.
 *
 * Drafted from the asm by tools/c-to-rom/draft.mts; the description is the knowledge entry's (confirmed).
 */
#include "soe.h"
#include "soe_ram.h"

void calc_damage_with_defense_and_variance_bind(soe_regs r);   /* $8F:C06D */
void dispatch_hit_reaction_and_knockback_bind(soe_regs r);   /* $8F:C0D3 */

SOE_ENTRY_DB(combat_apply_damage_and_knockback_from_e9c, 0x8FC06D, 0x8FC0D3)

SOE_BIND(combat_apply_damage_and_knockback_from_e9c, 0x8FB8E3, RTS)
{
    SOE_AT(0xB8E3);
    r->a = ABS16(r, RAW_STRIKE_POWER_ADDR);
    soe_nz16(r, r->a);
    calc_damage_with_defense_and_variance_bind(soe_pass(r));
    dispatch_hit_reaction_and_knockback_bind(soe_pass(r));
    soe_carry(r, true);
}
