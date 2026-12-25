/*
 * $8C:D20D script_op_38_3a_yield, RTS, 16-bit A, 16-bit X and Y.
 * Script opcodes 0x38, 0x3a — yield.
 *
 * Handler of script opcodes 0x38, 0x3A. What it does, why it exists and how scripts use it: the opcode entry
 * `knowledge/opcodes/38.md`, served at `soe://rom/assets/scripts/opcodes/38.md`.
 *
 * Drafted from the asm by tools/c-to-rom/draft.mts; the description is the knowledge entry's (confirmed).
 */
#include "soe.h"
#include "soe_ram.h"

SOE_BIND(script_op_38_3a_yield, 0x8CD20D, RTS)
{
    SOE_AT(0xD20D);
    soe_carry(r, false);
}
