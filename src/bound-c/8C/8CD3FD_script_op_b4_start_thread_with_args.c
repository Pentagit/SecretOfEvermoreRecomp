/*
 * $8C:D3FD script_op_b4_start_thread_with_args, RTS, 16-bit A, 16-bit X and Y.
 * Script opcode 0xb4 — start thread with args.
 *
 * Handler of script opcode 0xB4. What it does, why it exists and how scripts use it: the opcode entry
 * `knowledge/opcodes/b4.md`, served at `soe://rom/assets/scripts/opcodes/b4.md`.
 *
 * Drafted from the asm by tools/c-to-rom/draft.mts; the description is the knowledge entry's (likely).
 */
#include "soe.h"
#include "soe_ram.h"

void script_op_07_start_thread_bind(soe_regs r);   /* $8C:D400 */

SOE_ENTRY_DB(script_op_b4_start_thread_with_args, 0x8CD400)

SOE_BIND(script_op_b4_start_thread_with_args, 0x8CD3FD, RTS)
{
    SOE_AT(0xD3FD);
    soe_call_rts(0x8CD315u, r);   /* script_read_call_arguments */
    script_op_07_start_thread_bind(soe_pass(r));
}
