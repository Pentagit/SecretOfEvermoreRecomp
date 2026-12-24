/*
 * $8C:D483 script_op_8e_jump_if_currency_at_least, RTS, 16-bit A, 16-bit X and Y.
 * Script opcode 0x8E: jump if a currency is at least an expression.
 *
 * Handler of script opcode 0x8E. What it does, why it exists and how scripts use it: the opcode entry
 * `knowledge/opcodes/8e.md`, served at `soe://rom/assets/scripts/opcodes/8e.md`.
 *
 * Drafted from the asm by tools/c-to-rom/draft.mts; the description is the knowledge entry's (confirmed).
 */
#include "soe.h"
#include "soe_ram.h"

void script_jump_relative_bind(soe_regs r);   /* $8C:D434 */

SOE_ENTRY_DB(script_op_8e_jump_if_currency_at_least, 0x8CEA43)

SOE_BIND(script_op_8e_jump_if_currency_at_least, 0x8CD483, RTS)
{
    uint16_t saved_a;

    SOE_AT(0xD483);
    soe_call_rtl(0x8CEA43u, r);   /* script_eval_expression */
    saved_a = r->a;
    soe_call_rtl(0x8CEA43u, r);   /* script_eval_expression */
    DP16(r, 0x04u) = 0u;
    r->x = saved_a;
    SOE_AT(0xD4A7);
    soe_carry(r, true);
    r->a = soe_sbc16(r, LONG16(0x000AC6u + r->x), DP16(r, 0x02u));
    r->a = soe_sbc16(r, LONG16(0x000AC8u + r->x) & 0x00FFu, DP16(r, 0x04u));
    if (r->p & SOE_N) {
        SOE_AT(0xD4BC);
        DP16(r, 0x82u)++;
        DP16(r, 0x82u)++;
        soe_nz16(r, DP16(r, 0x82u));
        soe_carry(r, true);
        return;
    }
    SOE_AT(0xD4B9);
    script_jump_relative_bind(soe_pass(r));
}
