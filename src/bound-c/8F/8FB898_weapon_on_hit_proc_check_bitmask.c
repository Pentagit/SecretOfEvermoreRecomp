/*
 * $8F:B898 weapon_on_hit_proc_check_bitmask, RTS, 16-bit A, 16-bit X and Y.
 * Melee weapon on-hit proc check (multi-tier bitmask).
 *
 * Evaluates hit success and damage, then checks RNG bitmasks to select between multiple weapon special effect branches.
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

SOE_ENTRY_DB(weapon_on_hit_proc_check_bitmask, 0x8FBA06, 0x8FC067, 0x8FC0D3, 0x8FC17F)

SOE_BIND(weapon_on_hit_proc_check_bitmask, 0x8FB898, RTS)
{
    SOE_AT(0xB898);
    soe_call_rtl(0x8FBA06u, r);   /* melee_to_hit_roll */
    if (!(r->p & SOE_C)) {
        SOE_AT(0xB896);
        soe_carry(r, true);
        return;
    }
    SOE_AT(0xB89E);
    physical_damage_into_pending_0x76_bind(soe_pass(r));
    dispatch_hit_reaction_and_knockback_bind(soe_pass(r));
    combat_attacker_attribution_bind_bind(soe_pass(r));
    random_number_generator_bind(soe_pass(r));
    soe_bit_imm(r, r->a, 3u);
    if ((r->a & 3u) != 0) {
        SOE_AT(0xB896);
        soe_carry(r, true);
        return;
    }
    SOE_AT(0xB8B3);
    if ((r->a & 4u) != 0) {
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
        return;
    }
    SOE_AT(0xB8B8);
    r->x = 0x0060u;
    soe_nz16(r, r->x);
    soe_call_rtl(0x91B632u, r);   /* status_effect_apply */
    DP16(r, 0x22u) = 0xB8D7u;
    DP16(r, 0x24u) = 0x008Fu;
    r->a = 0x008Fu;
    soe_nz16(r, r->a);
    cutscene_script_enqueue_bind(soe_pass(r));
    soe_carry(r, true);
}
