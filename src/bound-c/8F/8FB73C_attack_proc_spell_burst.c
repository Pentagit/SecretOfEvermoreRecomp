/*
 * $8F:B73C attack_proc_spell_burst, RTS, 16-bit A, 16-bit X and Y.
 * Spell burst projectile hit resolution proc 6.
 *
 * Spell burst projectile hit resolution proc (index 6 in table `$8F:B6AE`). Used by projectile-based alchemy spells.
 *
 * Drafted from the asm by tools/c-to-rom/draft.mts; the description is the knowledge entry's (confirmed).
 */
#include "soe.h"
#include "soe_ram.h"

void combat_calculate_damage_jitter_bind(soe_regs r);   /* $8F:C07E */
void dispatch_hit_reaction_and_knockback_bind(soe_regs r);   /* $8F:C0D3 */
void combat_attacker_attribution_bind_bind(soe_regs r);   /* $8F:C17F */
void combat_kill_milestone_event_trigger_bind(soe_regs r);   /* $8F:97C0 */

SOE_ENTRY_DB(attack_proc_spell_burst, 0x8FB9F8, 0x8FC0D3, 0x8FC17F)

SOE_BIND(attack_proc_spell_burst, 0x8FB73C, RTS)
{
    uint8_t saved_p;

    SOE_AT(0xB73C);
    soe_call_rtl(0x8FB9F8u, r);   /* projectile_to_hit */
    if (!(r->p & SOE_C)) {
        SOE_AT(0xB722);
        soe_carry(r, true);
        return;
    }
    SOE_AT(0xB742);
    r->a = ABS16(r, RAW_STRIKE_POWER_ADDR);
    soe_nz16(r, r->a);
    combat_calculate_damage_jitter_bind(soe_pass(r));
    dispatch_hit_reaction_and_knockback_bind(soe_pass(r));
    combat_attacker_attribution_bind_bind(soe_pass(r));
    r->x = ABS16(r, ATTACK_TARGET_ENTITY_ADDR);
    ABSI16(r, 0x0010u, r->x) = 0u;
    soe_carry(r, false);
    SOE_AT(0xB6FC);
    r->a = ABS16(r, DAMAGE_RESULT_REG_ADDR);
    soe_nz16(r, r->a);
    if (r->a == 0) {
        SOE_AT(0xB715);
        return;
    }
    SOE_AT(0xB701);
    saved_p = r->p;
    SOE_PUSH(0xB701, saved_p);
    soe_carry(r, true);
    r->a = soe_sbc16(r, r->a, ABSI16(r, 0x002Au, r->y));
    if (!(r->p & SOE_N)) {
        SOE_AT(0xB708);
        r->x = DP16(r, 0x4Cu);
        soe_cmp16(r, r->x, 0x4E89u);
        if (r->x == 0x4E89u) {
            SOE_AT(0xB716);
            soe_call_rtl(0x8F973Eu, r);   /* weapon_mastery_skill_level_experience_tick */
            r->p = saved_p;
            return;
        }
        SOE_AT(0xB70F);
        soe_cmp16(r, r->x, 0x4F37u);
        if (r->x == 0x4F37u) {
            SOE_AT(0xB71C);
            combat_kill_milestone_event_trigger_bind(soe_pass(r));
            r->p = saved_p;
            return;
        }
    }
    SOE_AT(0xB714);
    r->p = saved_p;
    SOE_AT(0xB715);
}
