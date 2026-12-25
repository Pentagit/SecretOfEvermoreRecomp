/*
 * $8F:B7A0 attack_proc_dog_latch_bite, RTS, 16-bit A, 16-bit X and Y.
 * Dog companion latch-and-bite attack proc 12.
 *
 * Companion Dog latch-and-bite attack proc 12 in master table `$8F:B6AE`. Deals standard melee damage and knockback. If
 * the victim does not possess latch immunity (bit 0 of `$0016,y`), latches the Dog onto the target for 18 frames
 * (`dog->latch_timer = 18` at `+$78`), switches the Dog to biting/clinging animation `$4982` via `$90:8124`, anchors
 * attachment coordinates into `$5D`/`$5E`, and returns Carry Clear (`CLC`) to stop the hit test scan.
 *
 * Drafted from the asm by tools/c-to-rom/draft.mts; the description is the knowledge entry's (confirmed).
 */
#include "soe.h"
#include "soe_ram.h"

void physical_damage_into_pending_0x76_bind(soe_regs r);   /* $8F:C067 */
void dispatch_hit_reaction_and_knockback_bind(soe_regs r);   /* $8F:C0D3 */
void combat_attacker_attribution_bind_bind(soe_regs r);   /* $8F:C17F */
void anim_start_record_bind(soe_regs r);   /* $90:8124 */

SOE_ENTRY_DB(attack_proc_dog_latch_bite, 0x8FBA06, 0x8FC067, 0x8FC0D3, 0x8FC17F, 0x908124)

SOE_BIND(attack_proc_dog_latch_bite, 0x8FB7A0, RTS)
{
    SOE_AT(0xB7A0);
    soe_call_rtl(0x8FBA06u, r);   /* melee_to_hit_roll */
    if (!(r->p & SOE_C)) {
        SOE_AT(0xB7D5);
        soe_carry(r, true);
        return;
    }
    SOE_AT(0xB7A6);
    physical_damage_into_pending_0x76_bind(soe_pass(r));
    dispatch_hit_reaction_and_knockback_bind(soe_pass(r));
    combat_attacker_attribution_bind_bind(soe_pass(r));
    r->a = ABSI16(r, 0x0016u, r->y);
    r->p = (uint8_t)((r->p & ~SOE_N) | ((int16_t)r->a < 0 ? SOE_N : 0));
    soe_bit_imm(r, r->a, 1u);
    if ((r->a & 1u) != 0) {
        SOE_AT(0xB7D5);
        soe_carry(r, true);
        return;
    }
    SOE_AT(0xB7BA);
    r->y = DP16(r, 0x4Cu);
    ABSI16(r, 0x0078u, r->y) = 0x0012u;
    r->a = 0x0012u;
    r->x = 0x4982u;
    soe_nz16(r, r->x);
    anim_start_record_bind(soe_pass(r));
    DP16(r, 0x5Du) = ABSI16(r, DIRECT_PAGE_BLOCK_ADDR, r->y);
    r->a = ABSI16(r, 0x0001u, r->y);
    DP16(r, 0x5Eu) = r->a;
    soe_nz16(r, r->a);
    soe_carry(r, false);
}
