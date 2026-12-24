/*
 * $8C:DE95 script_op_5b, RTS, 16-bit A, 16-bit X and Y.
 * Script opcode 0x5b.
 *
 * Handler of script opcode 0x5B. Calls `$8C:C609` to synchronously tick field frames while `$7E:0B79` bit `$80` remains
 * set, then activate the next queued dialogue unless bit `$40` is set; returns carry set without yielding. Host-side
 * model: `docs/disassembly/script-vm/opcode-5b-wait-dialogue.md`.
 *
 * Drafted from the asm by tools/c-to-rom/draft.mts; the description is the knowledge entry's (confirmed).
 */
#include "soe.h"
#include "soe_ram.h"

SOE_BIND(script_op_5b, 0x8CDE95, RTS)
{
    SOE_AT(0xDE95);
    soe_call_rtl(0x8CC609u, r);   /* wait_script_thread_ready_and_lock */
    soe_carry(r, true);
}
