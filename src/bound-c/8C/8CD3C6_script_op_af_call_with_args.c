/*
 * $8C:D3C6 script_op_af_call_with_args, RTS, 16-bit A, 16-bit X and Y.
 * Script opcode 0xaf — call with args.
 *
 * Handler of script opcode 0xAF. What it does, why it exists and how scripts use it: the opcode entry
 * `knowledge/opcodes/af.md`, served at `soe://rom/assets/scripts/opcodes/af.md`.
 *
 * Drafted from the asm by tools/c-to-rom/draft.mts; the description is the knowledge entry's (likely).
 */
#include "soe.h"
#include "soe_ram.h"

void script_op_29_call_bind(soe_regs r);   /* $8C:D3C9 */

SOE_ENTRY_DB(script_op_af_call_with_args, 0x8CD3C9)

SOE_BIND(script_op_af_call_with_args, 0x8CD3C6, RTS)
{
    SOE_AT(0xD3C6);
    soe_call_rts(0x8CD315u, r);   /* script_read_call_arguments */
    script_op_29_call_bind(soe_pass(r));
}
