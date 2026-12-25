/*
 * $91:CB6A alchemy_formula_script_branch_on_boss_flag, RTS, 16-bit A, 16-bit X and Y.
 * Check boss battle flag and branch or enqueue cutscene script.
 *
 * Checks boss/cutscene flag `$0EB4`. If non-negative, advances script pointer `+$14,Y` by 2 and returns `SEC`. If
 * negative, enqueues cutscene event script `$91:CB8A` via `cutscene_script_enqueue` (`$8C:C521`) and terminates effect
 * slot via `func_919B5C`.
 *
 * Drafted from the asm by tools/c-to-rom/draft.mts; the description is the knowledge entry's (confirmed).
 */
#include "soe.h"
#include "soe_ram.h"

void cutscene_script_enqueue_bind(soe_regs r);   /* $8C:C521 */
void alchemy_effect_slot_deactivate_bind(soe_regs r);   /* $91:9B5C */

SOE_ENTRY_DB(alchemy_formula_script_branch_on_boss_flag, 0x919B5C)

SOE_BIND(alchemy_formula_script_branch_on_boss_flag, 0x91CB6A, RTS)
{
    SOE_AT(0xCB6A);
    r->x = ABS16(r, ROOM_HOOK_4_SCRIPT_ID_ADDR);
    if ((int16_t)r->x < 0) {
        SOE_AT(0xCB79);
        DP16(r, 0x22u) = 0xCB8Au;
        DP16(r, 0x24u) = 0x0091u;
        r->a = 0x0091u;
        soe_nz16(r, r->a);
        cutscene_script_enqueue_bind(soe_pass(r));
        alchemy_effect_slot_deactivate_bind(soe_pass(r));
        return;
    }
    SOE_AT(0xCB6F);
    r->a = (uint16_t)(ABSI16(r, 0x0014u, r->y) + 2u);
    ABSI16(r, 0x0014u, r->y) = r->a;
    soe_nz16(r, r->a);
    soe_carry(r, true);
}
