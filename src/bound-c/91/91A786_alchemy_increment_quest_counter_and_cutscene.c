/*
 * $91:A786 alchemy_increment_quest_counter_and_cutscene, RTS, 16-bit A, 16-bit X and Y.
 * Increment quest milestone counter and enqueue cutscene script.
 *
 * Increments alchemy story milestone counter `$7E:231C`. Enqueues cutscene script `$91:A7A4` via
 * `cutscene_script_enqueue` (`$8C:C521`) and deactivates alchemy effect slot via `func_919B5C`.
 *
 * Drafted from the asm by tools/c-to-rom/draft.mts; the description is the knowledge entry's (confirmed).
 */
#include "soe.h"
#include "soe_ram.h"

void cutscene_script_enqueue_bind(soe_regs r);   /* $8C:C521 */
void alchemy_effect_slot_deactivate_bind(soe_regs r);   /* $91:9B5C */

SOE_ENTRY_DB(alchemy_increment_quest_counter_and_cutscene, 0x919B5C)

SOE_BIND(alchemy_increment_quest_counter_and_cutscene, 0x91A786, RTS)
{
    uint16_t saved_y;

    SOE_AT(0xA786);
    saved_y = r->y;
    RAM16(ITEM_QTY_CALL_BEADS_ADDR)++;
    DP16(r, 0x22u) = 0xA7A4u;
    DP16(r, 0x24u) = 0x0091u;
    r->a = 0x0091u;
    soe_nz16(r, r->a);
    cutscene_script_enqueue_bind(soe_pass(r));
    r->y = saved_y;
    soe_nz16(r, r->y);
    alchemy_effect_slot_deactivate_bind(soe_pass(r));
    soe_carry(r, false);
}
