/**
 * Routine: $8C:DEF5 (script_op_75_face_8)
 * Bank: $8C (ROM Offset: $0CDEF5)
 * Calling convention: RTS
 */

#include "soe.h"

void script_entity_operand_bind(soe_regs r);   /* $8C:EC8E */


/* The body is a draft (tools/c-to-rom/draft.mts --replace): the hand-written one was off where the recordings do not go
 * (the recomp's bind check: registers, flags or clocks). */
SOE_BIND(script_op_75_face_8, 0x8CDEF5, RTS)
{
    SOE_AT(0xDEF5);
    script_entity_operand_bind(soe_pass(r));
    ABSI16(r, 0x0022u, r->y) = 8u;
    r->a = 8u;
    soe_nz16(r, r->a);
    soe_carry(r, true);
}
