/**
 * Routine: $8C:E420 (add_entity_hp)
 * Bank: $8C (ROM Offset: $0CE420)
 * Calling convention: RTS
 */

#include "soe.h"

void script_entity_operand_bind(soe_regs r);   /* $8C:EC8E */
void entity_hp_add_clamped_bind(soe_regs r);   /* $8F:C0A5 */


SOE_ENTRY_DB(add_entity_hp, 0x8CEA43, 0x8FC0A5)

/* The body is a draft (tools/c-to-rom/draft.mts --replace): the hand-written one was off where the recordings do not go
 * (the recomp's bind check: registers, flags or clocks). */
SOE_BIND(add_entity_hp, 0x8CE420, RTS)
{
    SOE_AT(0xE420);
    script_entity_operand_bind(soe_pass(r));
    soe_call_rtl(0x8CEA43u, r);   /* script_eval_expression */
    r->y = DP16(r, 0x4Cu);
    soe_nz16(r, r->y);
    entity_hp_add_clamped_bind(soe_pass(r));
    soe_carry(r, true);
}
