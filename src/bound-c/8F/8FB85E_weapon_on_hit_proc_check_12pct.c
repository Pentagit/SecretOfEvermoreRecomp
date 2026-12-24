/*
 * $8F:B85E weapon_on_hit_proc_check_12pct, RTS, 16-bit A, 16-bit X and Y.
 * Melee weapon on-hit proc check (12.5% chance).
 *
 * Evaluates hit success, base damage, and attribution for melee attacks, then rolls a 1-in-8 (12.5%) chance to set state
 * `$0E9C = 5` and trigger weapon script `$8F:B8CF`.
 *
 * Drafted from the asm by tools/c-to-rom/draft.mts; the description is the knowledge entry's (likely).
 */
#include "soe.h"
#include "soe_ram.h"

void physical_damage_into_pending_0x76_bind(soe_regs r);   /* $8F:C067 */
void dispatch_hit_reaction_and_knockback_bind(soe_regs r);   /* $8F:C0D3 */
void combat_attacker_attribution_bind_bind(soe_regs r);   /* $8F:C17F */
void random_number_generator_bind(soe_regs r);   /* $80:859B */
void cutscene_script_enqueue_bind(soe_regs r);   /* $8C:C521 */

SOE_ENTRY_DB(weapon_on_hit_proc_check_12pct, 0x8FBA06, 0x8FC067, 0x8FC0D3, 0x8FC17F)

SOE_BIND(weapon_on_hit_proc_check_12pct, 0x8FB85E, RTS)
{
    SOE_AT(0xB85E);
    soe_call_rtl(0x8FBA06u, r);   /* melee_to_hit_roll */
    if (!(r->p & SOE_C)) {
        SOE_AT(0xB896);
        soe_carry(r, true);
        return;
    }
    SOE_AT(0xB864);
    physical_damage_into_pending_0x76_bind(soe_pass(r));
    dispatch_hit_reaction_and_knockback_bind(soe_pass(r));
    combat_attacker_attribution_bind_bind(soe_pass(r));
    random_number_generator_bind(soe_pass(r));
    r->a &= 7u;
    soe_nz16(r, r->a);
    if (r->a != 0) {
        SOE_AT(0xB896);
        soe_carry(r, true);
        return;
    }
    SOE_AT(0xB879);
    ABS16(r, RAW_STRIKE_POWER_ADDR) = 5u;
    DP16(r, 0x6Cu) = 0u;
    r->a = 5u;
    r->x = 0x0088u;
    soe_nz16(r, r->x);
    soe_call_rtl(0x91B632u, r);   /* status_effect_apply */
    DP16(r, 0x22u) = 0xB8CFu;
    DP16(r, 0x24u) = 0x008Fu;
    r->a = 0x008Fu;
    soe_nz16(r, r->a);
    cutscene_script_enqueue_bind(soe_pass(r));
    SOE_AT(0xB896);
    soe_carry(r, true);
}
