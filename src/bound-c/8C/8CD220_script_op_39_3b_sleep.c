/*
 * $8C:D220 script_op_39_3b_sleep, RTS, 16-bit A, 16-bit X and Y.
 * Script opcodes 0x39, 0x3b — sleep.
 *
 * Handler of script opcodes 0x39, 0x3B. What it does, why it exists and how scripts use it: the opcode entry
 * `knowledge/opcodes/39.md`, served at `soe://rom/assets/scripts/opcodes/39.md`.
 *
 * Drafted from the asm by tools/c-to-rom/draft.mts; the description is the knowledge entry's (confirmed).
 */
#include "soe.h"
#include "soe_ram.h"

void sub_8CD224_bind(soe_regs r);   /* $8C:D224 */

SOE_ENTRY_DB(script_op_39_3b_sleep, 0x8CEA43, 0x8CD224)

SOE_BIND(script_op_39_3b_sleep, 0x8CD220, RTS)
{
    SOE_AT(0xD220);
    soe_call_rtl(0x8CEA43u, r);   /* script_eval_expression */
    sub_8CD224_bind(soe_pass(r));
}
