/*
 * $8C:D39D script_op_b0_call_global_with_args, RTS, 16-bit A, 16-bit X and Y.
 * Script opcode 0xB0: call global script routine with evaluated arguments.
 *
 * Handler of script opcode 0xB0. What it does, why it exists and how scripts use it: the opcode entry
 * `knowledge/opcodes/b0.md`, served at `soe://rom/assets/scripts/opcodes/b0.md`.
 *
 * Drafted from the asm by tools/c-to-rom/draft.mts; the description is the knowledge entry's (confirmed).
 */
#include "soe.h"
#include "soe_ram.h"

void script_op_call_global_bind(soe_regs r);   /* $8C:D3A0 */

SOE_ENTRY_DB(script_op_b0_call_global_with_args, 0x8CD3A0)

SOE_BIND(script_op_b0_call_global_with_args, 0x8CD39D, RTS)
{
    SOE_AT(0xD39D);
    soe_call_rts(0x8CD315u, r);   /* script_read_call_arguments */
    script_op_call_global_bind(soe_pass(r));
}
