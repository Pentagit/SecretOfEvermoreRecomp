/*
 * $8C:D34C script_op_b2_call_back_with_args, RTS, 16-bit A, 16-bit X and Y.
 * Script opcode 0xB2: call local subroutine with argument stack in current bank.
 *
 * Handler of script opcode 0xB2. What it does, why it exists and how scripts use it: the opcode entry
 * `knowledge/opcodes/b2.md`, served at `soe://rom/assets/scripts/opcodes/b2.md`.
 *
 * Drafted from the asm by tools/c-to-rom/draft.mts; the description is the knowledge entry's (confirmed).
 */
#include "soe.h"
#include "soe_ram.h"

void sub_8CD3DA_bind(soe_regs r);   /* $8C:D3DA */

SOE_ENTRY_DB(script_op_b2_call_back_with_args, 0x8CD3DA)

SOE_BIND(script_op_b2_call_back_with_args, 0x8CD34C, RTS)
{
    uint16_t saved_a;
    uint16_t before;

    SOE_AT(0xD34C);
    r->a = (uint16_t)(DP16(r, 0x82u) - 1u);
    saved_a = r->a;
    SOE_PUSH(0xD34F, saved_a);
    soe_nz16(r, r->a);
    soe_call_rts(0x8CD315u, r);   /* script_read_call_arguments */
    r->a = LONG16(SOE_DPPTR(r, 0x82u));
    DP16(r, 0x82u)++;
    r->a |= 0xFF00u;
    SOE_AT(0xD367);
    DP16(r, 0x02u) = r->a;
    DP16(r, 0x2Eu) = saved_a;
    r->a = (uint16_t)(DP16(r, 0x84u) - 0x0092u);
    before = r->a;
    DP16(r, 0x28u) = before >> 1;
    if ((before & 1u) != 0) {
        SOE_AT(0xD38B);
        r->a = DP16(r, 0x2Eu) | 0x8000u;
    } else {
        SOE_AT(0xD377);
        r->a = DP16(r, 0x2Eu) & 0x7FFFu;
    }
    SOE_AT(0xD37C);
    soe_carry(r, false);
    r->a = soe_adc16(r, r->a, DP16(r, 0x02u));
    DP16(r, 0x26u) = r->a;
    r->a = soe_adc16(r, DP16(r, 0x28u), 0xFFFFu);
    DP16(r, 0x28u) = r->a;
    sub_8CD3DA_bind(soe_pass(r));
}
