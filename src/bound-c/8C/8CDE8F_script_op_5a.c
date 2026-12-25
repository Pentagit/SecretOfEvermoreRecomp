/*
 * $8C:DE8F script_op_5a, RTS, 16-bit A, 16-bit X and Y.
 * Script opcode 0x5a.
 *
 * Handler of script opcode 0x5A. Calls `$8C:C5E2` to enable the cutscene pause guard, reset the subtitle queue/window,
 * and tick field frames while `$7E:0B79` bit `$40` indicates text is still moving; returns carry set without yielding.
 * Host-side model: `docs/disassembly/script-vm/opcode-5a-clear-subtext.md`.
 *
 * Drafted from the asm by tools/c-to-rom/draft.mts; the description is the knowledge entry's (confirmed).
 */
#include "soe.h"
#include "soe_ram.h"

SOE_BIND(script_op_5a, 0x8CDE8F, RTS)
{
    SOE_AT(0xDE8F);
    soe_call_rtl(0x8CC5E2u, r);   /* wait_cutscene_script_completion */
    soe_carry(r, true);
}
