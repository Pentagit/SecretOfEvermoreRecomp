/**
 * Routine: $8C:DB67 (script_op_freeze_entity)
 * Bank: $8C (ROM Offset: $0CDB67)
 * Calling convention: RTS
 */

#include "soe.h"

void script_entity_operand_bind(soe_regs r);   /* $8C:EC8E */
void entity_freeze_immobilize_bind(soe_regs r);   /* $8F:CD78 */


SOE_ENTRY_DB(script_op_freeze_entity, 0x8FCD78)

/* The body is a draft (tools/c-to-rom/draft.mts --replace): the hand-written one was off where the recordings do not go
 * (the recomp's bind check: registers, flags or clocks). */
SOE_BIND(script_op_freeze_entity, 0x8CDB67, RTS)
{
    SOE_AT(0xDB67);
    script_entity_operand_bind(soe_pass(r));
    entity_freeze_immobilize_bind(soe_pass(r));
    soe_carry(r, true);
}
