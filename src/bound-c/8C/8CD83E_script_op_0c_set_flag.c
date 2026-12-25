/*
 * $8C:D83E script_op_0c_set_flag (knowledge/routines/script_op_0c_set_flag.md), RTS, 16-bit A, X, Y.
 *
 * Reads a 16-bit bit index from [$82], evaluates the boolean expression via $8C:EA43, and sets or clears
 * the corresponding bit in $2258+.
 */

#include "soe.h"
#include "soe_ram.h"

SOE_ENTRY_DB(script_op_0c_set_flag, 0x8CEA43)

/* The body is a draft (tools/c-to-rom/draft.mts --replace): the hand-written one was off where the recordings do not go
 * (the recomp's bind check: registers, flags or clocks). */
SOE_BIND(script_op_0c_set_flag, 0x8CD83E, RTS)
{
    uint16_t saved_a;
    uint16_t saved_a_2;

    SOE_AT(0xD83E);
    r->a = LONG16(SOE_DPPTR(r, 0x82u));
    DP16(r, 0x82u)++;
    DP16(r, 0x82u)++;
    soe_carry(r, false);
    r->y = r->a;
    r->a = soe_adc16(r, r->a >> 3, 0x2258u);
    saved_a = r->a;
    SOE_PUSH(0xD84C, saved_a);
    r->a = r->y & 7u;
    saved_a_2 = r->a;
    SOE_PUSH(0xD851, saved_a_2);
    soe_nz16(r, r->a);
    soe_call_rtl(0x8CEA43u, r);   /* script_eval_expression */
    if (r->p & SOE_Z) {
        SOE_AT(0xD86A);
        soe_set_a8(r, ROM8(0x80A887u + saved_a_2) & ABSI8(r, DIRECT_PAGE_BLOCK_ADDR, saved_a));
        ABSI8(r, DIRECT_PAGE_BLOCK_ADDR, saved_a) = SOE_A8(r);
        r->x = saved_a;
        soe_nz8(r, SOE_A8(r));
        soe_carry(r, true);
        return;
    }
    SOE_AT(0xD858);
    soe_set_a8(r, ROM8(0x80A87Fu + saved_a_2) | ABSI8(r, DIRECT_PAGE_BLOCK_ADDR, saved_a));
    ABSI8(r, DIRECT_PAGE_BLOCK_ADDR, saved_a) = SOE_A8(r);
    r->x = saved_a;
    soe_nz8(r, SOE_A8(r));
    soe_carry(r, true);
}
