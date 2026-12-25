/**
 * Routine: $8F:B77D (attack_proc_melee_dog_kill_xp)
 * Bank: $8F (ROM Offset: $0FB77D)
 * Calling convention: RTS
 */

#include "soe.h"
#include "soe_ram.h"

void melee_to_hit_roll_bind(soe_regs r);   /* $8F:BA06 */
void physical_damage_into_pending_0x76_bind(soe_regs r);   /* $8F:C067 */
void dispatch_hit_reaction_and_knockback_bind(soe_regs r);   /* $8F:C0D3 */
void combat_attacker_attribution_bind_bind(soe_regs r);   /* $8F:C17F */
void combat_kill_milestone_event_trigger_bind(soe_regs r);   /* $8F:97C0 */


SOE_ENTRY_DB(attack_proc_melee_dog_kill_xp, 0x8FBA06, 0x8FC067, 0x8FC0D3, 0x8FC17F)

/* The body is a draft (tools/c-to-rom/draft.mts --replace): the hand-written one was off where the recordings do not go
 * (the recomp's bind check: registers, flags or clocks). */
SOE_BIND(attack_proc_melee_dog_kill_xp, 0x8FB77D, RTS)
{
    SOE_AT(0xB77D);
    melee_to_hit_roll_bind(soe_pass(r));
    if (!(r->p & SOE_C)) {
        SOE_AT(0xB79E);
        soe_carry(r, true);
        return;
    }
    SOE_AT(0xB783);
    physical_damage_into_pending_0x76_bind(soe_pass(r));
    dispatch_hit_reaction_and_knockback_bind(soe_pass(r));
    combat_attacker_attribution_bind_bind(soe_pass(r));
    r->a = ABS16(r, DAMAGE_RESULT_REG_ADDR);
    soe_nz16(r, r->a);
    if (r->a == 0) {
        SOE_AT(0xB79E);
        soe_carry(r, true);
        return;
    }
    SOE_AT(0xB794);
    soe_carry(r, true);
    r->a = soe_sbc16(r, r->a, ABSI16(r, 0x002Au, r->y));
    if (r->p & SOE_N) {
        SOE_AT(0xB79E);
        soe_carry(r, true);
        return;
    }
    SOE_AT(0xB79A);
    combat_kill_milestone_event_trigger_bind(soe_pass(r));
    SOE_AT(0xB79E);
    soe_carry(r, true);
}
