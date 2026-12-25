/*
 * $8F:B7D7 attack_proc_status_strike, RTS, 16-bit A, 16-bit X and Y.
 * Status strike attack proc 14.
 *
 * Status strike attack proc 14 in master table `$8F:B6AE`. Checks global buff override bit 7 in `$7E:2261`. Evaluates
 * to-hit via `$8F:BA06`, computes damage via `$8F:C067`, triggers custom status hurt reaction via `$8F:C143`, and
 * applies knockback via `$8F:C17F`. Returns Carry Set (`SEC`) to sweep the attack arc.
 *
 * Drafted from the asm by tools/c-to-rom/draft.mts; the description is the knowledge entry's (confirmed).
 */
#include "soe.h"
#include "soe_ram.h"

void physical_damage_into_pending_0x76_bind(soe_regs r);   /* $8F:C067 */
void entity_add_pending_damage_or_status_proc_bind(soe_regs r);   /* $8F:C143 */
void combat_attacker_attribution_bind_bind(soe_regs r);   /* $8F:C17F */

SOE_WRAM_DB(attack_proc_status_strike)

SOE_ENTRY_DB(attack_proc_status_strike, 0x8FBA06, 0x8FC067, 0x8FC143, 0x8FC17F)

SOE_BIND(attack_proc_status_strike, 0x8FB7D7, RTS)
{
    SOE_AT(0xB7D7);
    r->a = ABS16(r, CHARM_FLAGS_ADDR);
    r->p = (uint8_t)((r->p & ~SOE_N) | ((int16_t)r->a < 0 ? SOE_N : 0));
    soe_bit_imm(r, r->a, 0x0080u);
    if ((r->a & 0x0080u) != 0) {
        SOE_AT(0xB7F1);
        soe_carry(r, true);
        return;
    }
    SOE_AT(0xB7DF);
    soe_call_rtl(0x8FBA06u, r);   /* melee_to_hit_roll */
    if (!(r->p & SOE_C)) {
        SOE_AT(0xB7F1);
        soe_carry(r, true);
        return;
    }
    SOE_AT(0xB7E5);
    physical_damage_into_pending_0x76_bind(soe_pass(r));
    entity_add_pending_damage_or_status_proc_bind(soe_pass(r));
    combat_attacker_attribution_bind_bind(soe_pass(r));
    SOE_AT(0xB7F1);
    soe_carry(r, true);
}
