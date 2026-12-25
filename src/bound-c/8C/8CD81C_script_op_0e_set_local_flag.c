/*
 * $8C:D81C script_op_0e_set_local_flag, RTS, 16-bit A, 16-bit X and Y.
 * Script opcode 0x0E sets or clears an argument flag.
 *
 * The handler fetches a bit index, evaluates an expression, then sets the indexed argument bit for a nonzero result or
 * clears it for zero. The argument area starts at the active script slot's `+$0F`. Carry is set on return for same-turn
 * continuation.
 *
 * Drafted from the asm by tools/c-to-rom/draft.mts; the description is the knowledge entry's (confirmed).
 */
#include "soe.h"
#include "soe_ram.h"

SOE_ENTRY_DB(script_op_0e_set_local_flag, 0x8CEA43)

SOE_BIND(script_op_0e_set_local_flag, 0x8CD81C, RTS)
{
    uint16_t saved_a;
    uint16_t saved_a_2;

    SOE_AT(0xD81C);
    r->a = LONG16(SOE_DPPTR(r, 0x82u));
    DP16(r, 0x82u)++;
    soe_carry(r, (((r->a & 0x00F8u) >> 2) & 1u) != 0);
    r->y = r->a;
    r->a = soe_adc16(r, (r->a & 0x00F8u) >> 3, DP16(r, 0x7Eu));
    r->a = soe_adc16(r, r->a, 0x000Fu);
    SOE_AT(0xD84C);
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
