/**
 * Routine: $8C:DDCB (script_op_5c_set_object_state)
 * Bank: $8C (ROM Offset: $0CDDCB)
 * Calling convention: RTS
 */

#include "soe.h"


SOE_ENTRY_DB(script_op_5c_set_object_state, 0x8CEA43)

/* The body is a draft (tools/c-to-rom/draft.mts --replace): the hand-written one was off where the recordings do not go
 * (the recomp's bind check: registers, flags or clocks). */
SOE_BIND(script_op_5c_set_object_state, 0x8CDDCB, RTS)
{
    uint16_t saved_a;

    SOE_AT(0xDDCB);
    soe_call_rtl(0x8CEA43u, r);   /* script_eval_expression */
    saved_a = r->a;
    soe_call_rtl(0x8CEA43u, r);   /* script_eval_expression */
    r->x = saved_a;
    soe_nz16(r, r->x);
    soe_call_rtl(0x90A36Du, r);   /* map_object_state_step_interpolator */
    soe_carry(r, true);
}
