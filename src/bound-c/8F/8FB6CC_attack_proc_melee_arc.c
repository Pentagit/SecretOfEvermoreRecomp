/*
 * $8F:B6CC attack_proc_melee_arc, RTS, 16-bit A, 16-bit X and Y.
 * Melee weapon swing hit resolution proc 0.
 *
 * Standard melee weapon hit resolution proc (index 0 in table `$8F:B6AE`). Evaluates melee to-hit and invulnerability
 * cooldown via `$8F:BA06`. If hit connects, calculates damage via `$8F:C067`, applies damage and reaction via
 * `$8F:C0D3`, and triggers knockback physics via `$8F:C17F`. Returns Carry Set (`SEC`) so the strike scan continues
 * across all valid entities in the weapon swing's reach.
 *
 * Drafted from the asm by tools/c-to-rom/draft.mts; the description is the knowledge entry's (confirmed).
 */
#include "soe.h"
#include "soe_ram.h"

void physical_damage_into_pending_0x76_bind(soe_regs r);   /* $8F:C067 */
void dispatch_hit_reaction_and_knockback_bind(soe_regs r);   /* $8F:C0D3 */
void combat_attacker_attribution_bind_bind(soe_regs r);   /* $8F:C17F */

SOE_ENTRY_DB(attack_proc_melee_arc, 0x8FBA06, 0x8FC067, 0x8FC0D3, 0x8FC17F)

SOE_BIND(attack_proc_melee_arc, 0x8FB6CC, RTS)
{
    SOE_AT(0xB6CC);
    soe_call_rtl(0x8FBA06u, r);   /* melee_to_hit_roll */
    if (!(r->p & SOE_C)) {
        SOE_AT(0xB6DE);
        soe_carry(r, true);
        return;
    }
    SOE_AT(0xB6D2);
    physical_damage_into_pending_0x76_bind(soe_pass(r));
    dispatch_hit_reaction_and_knockback_bind(soe_pass(r));
    combat_attacker_attribution_bind_bind(soe_pass(r));
    SOE_AT(0xB6DE);
    soe_carry(r, true);
}
