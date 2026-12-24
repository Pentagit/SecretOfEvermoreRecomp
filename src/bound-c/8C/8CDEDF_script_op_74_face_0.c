/**
 * Routine: $8C:DEDF (script_op_74_face_0)
 * Bank: $8C (ROM Offset: $0CDEDF)
 * Calling convention: RTS
 */

#include "soe.h"

void script_entity_operand_bind(soe_regs r);   /* $8C:EC8E */


/* The body is a draft (tools/c-to-rom/draft.mts --replace): the hand-written one was off where the recordings do not go
 * (the recomp's bind check: registers, flags or clocks). */
SOE_BIND(script_op_74_face_0, 0x8CDEDF, RTS)
{
    SOE_AT(0xDEDF);
    script_entity_operand_bind(soe_pass(r));
    ABSI16(r, 0x0022u, r->y) = r->d;
    r->a = r->d;
    soe_nz16(r, r->a);
    soe_carry(r, true);
}
