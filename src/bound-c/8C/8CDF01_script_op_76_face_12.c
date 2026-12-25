/**
 * Routine: $8C:DF01 (script_op_76_face_12)
 * Bank: $8C (ROM Offset: $0CDF01)
 * Calling convention: RTS
 */

#include "soe.h"

void script_entity_operand_bind(soe_regs r);   /* $8C:EC8E */


/* The body is a draft (tools/c-to-rom/draft.mts --replace): the hand-written one was off where the recordings do not go
 * (the recomp's bind check: registers, flags or clocks). */
SOE_BIND(script_op_76_face_12, 0x8CDF01, RTS)
{
    SOE_AT(0xDF01);
    script_entity_operand_bind(soe_pass(r));
    ABSI16(r, 0x0022u, r->y) = 0x000Cu;
    r->a = 0x000Cu;
    soe_nz16(r, r->a);
    soe_carry(r, true);
}
