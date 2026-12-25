/*
 * $8F:B7F3 attack_proc_poison_strike, RTS, 16-bit A, 16-bit X and Y.
 * 25% chance poison status inflicting strike proc 16.
 *
 * Poison strike attack proc 16 in master table `$8F:B6AE`. Deals damage and knockback, then rolls a 25% probability via
 * RNG (`$80:859B & 0x0003 == 0`). Upon success, applies status effect `0x0090` (poison) via `$91:B632` and spawns a
 * status bubble animation thread at `$8F:B856` via `$8C:C521`. Returns Carry Set (`SEC`) to continue sweeping the weapon
 * arc.
 *
 * Drafted from the asm by tools/c-to-rom/draft.mts; the description is the knowledge entry's (confirmed).
 */
#include "soe.h"
#include "soe_ram.h"

void physical_damage_into_pending_0x76_bind(soe_regs r);   /* $8F:C067 */
void dispatch_hit_reaction_and_knockback_bind(soe_regs r);   /* $8F:C0D3 */
void combat_attacker_attribution_bind_bind(soe_regs r);   /* $8F:C17F */
void random_number_generator_bind(soe_regs r);   /* $80:859B */
void cutscene_script_enqueue_bind(soe_regs r);   /* $8C:C521 */

SOE_WRAM_DB(attack_proc_poison_strike)

SOE_ENTRY_DB(attack_proc_poison_strike, 0x8FBA06, 0x8FC067, 0x8FC0D3, 0x8FC17F)

SOE_BIND(attack_proc_poison_strike, 0x8FB7F3, RTS)
{
    SOE_AT(0xB7F3);
    r->a = ABS16(r, CHARM_FLAGS_ADDR);
    r->p = (uint8_t)((r->p & ~SOE_N) | ((int16_t)r->a < 0 ? SOE_N : 0));
    soe_bit_imm(r, r->a, 0x0080u);
    if ((r->a & 0x0080u) != 0) {
        SOE_AT(0xB82B);
        soe_carry(r, true);
        return;
    }
    SOE_AT(0xB7FB);
    soe_call_rtl(0x8FBA06u, r);   /* melee_to_hit_roll */
    if (!(r->p & SOE_C)) {
        SOE_AT(0xB82B);
        soe_carry(r, true);
        return;
    }
    SOE_AT(0xB801);
    physical_damage_into_pending_0x76_bind(soe_pass(r));
    dispatch_hit_reaction_and_knockback_bind(soe_pass(r));
    combat_attacker_attribution_bind_bind(soe_pass(r));
    random_number_generator_bind(soe_pass(r));
    r->a &= 3u;
    soe_nz16(r, r->a);
    if (r->a != 0) {
        SOE_AT(0xB82B);
        soe_carry(r, true);
        return;
    }
    SOE_AT(0xB816);
    r->x = 0x0090u;
    soe_nz16(r, r->x);
    soe_call_rtl(0x91B632u, r);   /* status_effect_apply */
    DP16(r, 0x22u) = 0xB856u;
    DP16(r, 0x24u) = 0x008Fu;
    r->a = 0x008Fu;
    soe_nz16(r, r->a);
    cutscene_script_enqueue_bind(soe_pass(r));
    SOE_AT(0xB82B);
    soe_carry(r, true);
}
