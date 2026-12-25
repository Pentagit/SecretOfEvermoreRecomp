/**
 * Routine: $8C:DDFF (script_op_5d_set_object_state_by_flag)
 * Bank: $8C (ROM Offset: $0CDDFF)
 * Calling convention: RTS
 */

#include "soe.h"
#include "soe_ram.h"


SOE_ENTRY_DB(script_op_5d_set_object_state_by_flag, 0x8CEA43)

/* The body is a draft (tools/c-to-rom/draft.mts --replace): the hand-written one was off where the recordings do not go
 * (the recomp's bind check: registers, flags or clocks). */
SOE_BIND(script_op_5d_set_object_state_by_flag, 0x8CDDFF, RTS)
{
    uint16_t saved_a;

    SOE_AT(0xDDFF);
    soe_call_rtl(0x8CEA43u, r);   /* script_eval_expression */
    saved_a = r->a;
    r->a = LONG16(SOE_DPPTR(r, 0x82u));
    DP16(r, 0x82u)++;
    DP16(r, 0x82u)++;
    soe_carry(r, false);
    r->x = r->a;
    r->a = soe_adc16(r, r->a >> 3, 0x2258u);
    r->x &= 7u;
    SOE_LOAD(0xDE17, r->x);
    r->y = r->a;
    r->a = ROM16(0x80A87Fu + r->x) & 0x00FFu & ABSI16(r, DIRECT_PAGE_BLOCK_ADDR, r->a);
    if (r->a == 0) {
        SOE_AT(0xDE27);
        r->x = saved_a;
        soe_nz16(r, r->x);
        soe_call_rtl(0x90A36Du, r);   /* map_object_state_step_interpolator */
        soe_carry(r, true);
        return;
    }
    SOE_AT(0xDE24);
    r->a = 0x007Fu;
    SOE_AT(0xDE27);
    r->x = saved_a;
    soe_nz16(r, r->x);
    soe_call_rtl(0x90A36Du, r);   /* map_object_state_step_interpolator */
    soe_carry(r, true);
}
