/**
 * Routine: $8F:B75A (attack_proc_melee_boy_kill_xp)
 * Bank: $8F (ROM Offset: $0FB75A)
 * Calling convention: RTS
 */

#include "soe.h"
#include "soe_ram.h"

void melee_to_hit_roll_bind(soe_regs r);   /* $8F:BA06 */
void physical_damage_into_pending_0x76_bind(soe_regs r);   /* $8F:C067 */
void dispatch_hit_reaction_and_knockback_bind(soe_regs r);   /* $8F:C0D3 */
void combat_attacker_attribution_bind_bind(soe_regs r);   /* $8F:C17F */
void weapon_mastery_skill_level_experience_tick_bind(soe_regs r);   /* $8F:973E */


SOE_ENTRY_DB(attack_proc_melee_boy_kill_xp, 0x8FBA06, 0x8FC067, 0x8FC0D3, 0x8FC17F)

/* The body is a draft (tools/c-to-rom/draft.mts --replace): the hand-written one was off where the recordings do not go
 * (the recomp's bind check: registers, flags or clocks). */
SOE_BIND(attack_proc_melee_boy_kill_xp, 0x8FB75A, RTS)
{
    SOE_AT(0xB75A);
    melee_to_hit_roll_bind(soe_pass(r));
    if (!(r->p & SOE_C)) {
        SOE_AT(0xB77B);
        soe_carry(r, true);
        return;
    }
    SOE_AT(0xB760);
    physical_damage_into_pending_0x76_bind(soe_pass(r));
    dispatch_hit_reaction_and_knockback_bind(soe_pass(r));
    combat_attacker_attribution_bind_bind(soe_pass(r));
    r->a = ABS16(r, DAMAGE_RESULT_REG_ADDR);
    soe_nz16(r, r->a);
    if (r->a == 0) {
        SOE_AT(0xB77B);
        soe_carry(r, true);
        return;
    }
    SOE_AT(0xB771);
    soe_carry(r, true);
    r->a = soe_sbc16(r, r->a, ABSI16(r, 0x002Au, r->y));
    if (r->p & SOE_N) {
        SOE_AT(0xB77B);
        soe_carry(r, true);
        return;
    }
    SOE_AT(0xB777);
    weapon_mastery_skill_level_experience_tick_bind(soe_pass(r));
    SOE_AT(0xB77B);
    soe_carry(r, true);
}
