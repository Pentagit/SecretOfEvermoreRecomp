/*
 * $8C:D395 script_op_a4_call_trigger, RTS, 16-bit A, 16-bit X and Y.
 * Script opcode 0xA4: call room trigger script from master table.
 *
 * Handler of script opcode 0xA4. What it does, why it exists and how scripts use it: the opcode entry
 * `knowledge/opcodes/a4.md`, served at `soe://rom/assets/scripts/opcodes/a4.md`.
 *
 * Drafted from the asm by tools/c-to-rom/draft.mts; the description is the knowledge entry's (confirmed).
 */
#include "soe.h"
#include "soe_ram.h"

void sub_8CD3DA_bind(soe_regs r);   /* $8C:D3DA */

SOE_ENTRY_DB(script_op_a4_call_trigger, 0x8CD3DA)

SOE_BIND(script_op_a4_call_trigger, 0x8CD395, RTS)
{
    SOE_AT(0xD395);
    r->a = LONG16(SOE_DPPTR(r, 0x82u));
    DP16(r, 0x82u)++;
    DP16(r, 0x82u)++;
    SOE_AT(0xD3B0);
    r->a = soe_adc16(r, r->a, ROM16(0x928000u));
    r->x = r->a;
    SOE_LOAD(0xD3B4, r->x);
    DP16(r, 0x26u) = ROM16(0x928000u + r->x);
    r->a = ROM16(0x928002u + r->x) & 0x00FFu;
    DP16(r, 0x28u) = r->a;
    soe_nz16(r, r->a);
    sub_8CD3DA_bind(soe_pass(r));
}
