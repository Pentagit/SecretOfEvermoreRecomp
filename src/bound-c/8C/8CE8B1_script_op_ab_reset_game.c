/*
 * $8C:E8B1 script_op_ab_reset_game, RTL, 16-bit A, 16-bit X and Y.
 * Script opcode 0xab — reset game.
 *
 * Handler of script opcode 0xAB. What it does, why it exists and how scripts use it: the opcode entry
 * `knowledge/opcodes/ab.md`, served at `soe://rom/assets/scripts/opcodes/ab.md`.
 *
 * Drafted from the asm by tools/c-to-rom/draft.mts; the description is the knowledge entry's (confirmed).
 */
#include "soe.h"
#include "soe_ram.h"

SOE_ENTRY_DB(script_op_ab_reset_game, 0x8084C9)

SOE_BIND(script_op_ab_reset_game, 0x8CE8B1, RTL)
{
    SOE_AT(0xE8B1);
    soe_call_rtl(0x8084C9u, r);   /* fatal_reset_recovery_handler */
}
