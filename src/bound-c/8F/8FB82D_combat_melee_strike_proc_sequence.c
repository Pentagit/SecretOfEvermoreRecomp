/*
 * $8F:B82D combat_melee_strike_proc_sequence, RTS, 16-bit A, 16-bit X and Y.
 * Melee weapon attack resolution and status proc pipeline.
 *
 * The complete melee attack resolution pipeline. Executes to-hit evasion roll (`$8F:BA06`), computes physical damage and
 * stores into pending damage accumulator `+$76` (`$8F:C067`), dispatches knockback impulse and hit reaction animation
 * (`$8F:C0D3`), binds attacker attribution for aggro/exp (`$8F:C17F`), applies weapon status proc `$0090` (`$91:B632`),
 * and enqueues on-hit cutscene script `$8F:B856` via `$8C:C521`.
 *
 * Drafted from the asm by tools/c-to-rom/draft.mts; the description is the knowledge entry's (confirmed).
 */
#include "soe.h"
#include "soe_ram.h"

void physical_damage_into_pending_0x76_bind(soe_regs r);   /* $8F:C067 */
void dispatch_hit_reaction_and_knockback_bind(soe_regs r);   /* $8F:C0D3 */
void combat_attacker_attribution_bind_bind(soe_regs r);   /* $8F:C17F */
void cutscene_script_enqueue_bind(soe_regs r);   /* $8C:C521 */

SOE_ENTRY_DB(combat_melee_strike_proc_sequence, 0x8FBA06, 0x8FC067, 0x8FC0D3, 0x8FC17F)

SOE_BIND(combat_melee_strike_proc_sequence, 0x8FB82D, RTS)
{
    SOE_AT(0xB82D);
    soe_call_rtl(0x8FBA06u, r);   /* melee_to_hit_roll */
    if (!(r->p & SOE_C)) {
        SOE_AT(0xB854);
        soe_carry(r, true);
        return;
    }
    SOE_AT(0xB833);
    physical_damage_into_pending_0x76_bind(soe_pass(r));
    dispatch_hit_reaction_and_knockback_bind(soe_pass(r));
    combat_attacker_attribution_bind_bind(soe_pass(r));
    r->x = 0x0090u;
    soe_nz16(r, r->x);
    soe_call_rtl(0x91B632u, r);   /* status_effect_apply */
    DP16(r, 0x22u) = 0xB856u;
    DP16(r, 0x24u) = 0x008Fu;
    r->a = 0x008Fu;
    soe_nz16(r, r->a);
    cutscene_script_enqueue_bind(soe_pass(r));
    SOE_AT(0xB854);
    soe_carry(r, true);
}
