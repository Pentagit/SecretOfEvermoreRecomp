/*
 * $8C:DB11 script_op_unfreeze_entity, RTS, 16-bit A, 16-bit X and Y.
 * Script opcode 0x2b (unfreeze_entity).
 *
 * Handler of script opcode 0x2B. What it does, why it exists and how scripts use it: the opcode entry
 * `knowledge/opcodes/2b.md`, served at `soe://rom/assets/scripts/opcodes/2b.md`.
 *
 * Drafted from the asm by tools/c-to-rom/draft.mts; the description is the knowledge entry's (confirmed).
 */
#include "soe.h"
#include "soe_ram.h"

void script_entity_operand_bind(soe_regs r);   /* $8C:EC8E */
void entity_unfreeze_mobilize_bind(soe_regs r);   /* $8F:CD4D */

SOE_ENTRY_DB(script_op_unfreeze_entity, 0x8FCD4D)

SOE_BIND(script_op_unfreeze_entity, 0x8CDB11, RTS)
{
    SOE_AT(0xDB11);
    script_entity_operand_bind(soe_pass(r));
    entity_unfreeze_mobilize_bind(soe_pass(r));
    soe_carry(r, true);
}
