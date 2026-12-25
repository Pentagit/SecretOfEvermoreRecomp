/*
 * $8C:E410 restore_entity_hp_with_effect, RTS, 16-bit A, 16-bit X and Y.
 * Restore entity HP with feedback.
 *
 * Handler of script opcode 0x94. What it does, why it exists and how scripts use it: the opcode entry
 * `knowledge/opcodes/94.md`, served at `soe://rom/assets/scripts/opcodes/94.md`.
 *
 * Drafted from the asm by tools/c-to-rom/draft.mts; the description is the knowledge entry's (confirmed).
 */
#include "soe.h"
#include "soe_ram.h"

void script_entity_operand_bind(soe_regs r);   /* $8C:EC8E */

SOE_ENTRY_DB(restore_entity_hp_with_effect, 0x8CEA43, 0x8FC09A)

SOE_BIND(restore_entity_hp_with_effect, 0x8CE410, RTS)
{
    SOE_AT(0xE410);
    script_entity_operand_bind(soe_pass(r));
    soe_call_rtl(0x8CEA43u, r);   /* script_eval_expression */
    r->y = DP16(r, 0x4Cu);
    soe_nz16(r, r->y);
    soe_call_rtl(0x8FC09Au, r);   /* entity_hp_heal_commit */
    soe_carry(r, true);
}
