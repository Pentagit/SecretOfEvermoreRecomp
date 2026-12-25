/*
 * $8C:E486 script_op_93_queue_damage, RTS, 16-bit A, 16-bit X and Y.
 * Queue damage for an entity.
 *
 * Handler of script opcode 0x93. What it does, why it exists and how scripts use it: the opcode entry
 * `knowledge/opcodes/93.md`, served at `soe://rom/assets/scripts/opcodes/93.md`.
 *
 * Drafted from the asm by tools/c-to-rom/draft.mts; the description is the knowledge entry's (confirmed).
 */
#include "soe.h"
#include "soe_ram.h"

void script_entity_operand_bind(soe_regs r);   /* $8C:EC8E */

SOE_ENTRY_DB(script_op_93_queue_damage, 0x8CEA43, 0x8FC132)

SOE_BIND(script_op_93_queue_damage, 0x8CE486, RTS)
{
    SOE_AT(0xE486);
    script_entity_operand_bind(soe_pass(r));
    soe_call_rtl(0x8CEA43u, r);   /* script_eval_expression */
    r->y = DP16(r, 0x4Cu);
    r->a = ABSI16(r, 0x002Au, r->y);
    soe_nz16(r, r->a);
    if (r->a == 0) {
        SOE_AT(0xE49B);
        soe_carry(r, true);
        return;
    }
    SOE_AT(0xE495);
    r->a = DP16(r, 0x02u);
    soe_nz16(r, r->a);
    soe_call_rtl(0x8FC132u, r);   /* queue_entity_damage_without_knockback_flags */
    SOE_AT(0xE49B);
    soe_carry(r, true);
}
