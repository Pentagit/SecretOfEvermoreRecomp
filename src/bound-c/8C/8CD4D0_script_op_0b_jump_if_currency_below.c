/*
 * $8C:D4D0 script_op_0b_jump_if_currency_below, RTS, 16-bit A, 16-bit X and Y.
 * Script opcode 0x0B jumps when currency is below a 24-bit threshold.
 *
 * The handler compares the selected three-byte currency balance with a 24-bit immediate threshold. It applies the
 * relative 16-bit branch when the balance is below the threshold, skips that operand otherwise, and returns carry set on
 * either path.
 *
 * Drafted from the asm by tools/c-to-rom/draft.mts; the description is the knowledge entry's (confirmed).
 */
#include "soe.h"
#include "soe_ram.h"

void script_jump_relative_bind(soe_regs r);   /* $8C:D434 */

SOE_ENTRY_DB(script_op_0b_jump_if_currency_below, 0x8CEA43)

SOE_BIND(script_op_0b_jump_if_currency_below, 0x8CD4D0, RTS)
{
    SOE_AT(0xD4D0);
    soe_call_rtl(0x8CEA43u, r);   /* script_eval_expression */
    r->x = r->a;
    SOE_LOAD(0xD4D4, r->x);
    r->a = LONG16(SOE_DPPTR(r, 0x82u));
    DP16(r, 0x82u)++;
    DP16(r, 0x82u)++;
    DP16(r, 0x02u) = r->a;
    r->a = LONG16(SOE_DPPTR(r, 0x82u));
    DP16(r, 0x82u)++;
    DP16(r, 0x04u) = r->a & 0x00FFu;
    soe_carry(r, true);
    r->a = soe_sbc16(r, LONG16(0x000AC6u + r->x), DP16(r, 0x02u));
    r->a = soe_sbc16(r, LONG16(0x000AC8u + r->x) & 0x00FFu, DP16(r, 0x04u));
    if (!(r->p & SOE_N)) {
        SOE_AT(0xD4FB);
        DP16(r, 0x82u)++;
        DP16(r, 0x82u)++;
        soe_nz16(r, DP16(r, 0x82u));
        soe_carry(r, true);
        return;
    }
    SOE_AT(0xD4F8);
    script_jump_relative_bind(soe_pass(r));
}
