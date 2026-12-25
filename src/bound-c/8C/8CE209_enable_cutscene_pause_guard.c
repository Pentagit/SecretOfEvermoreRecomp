/*
 * $8C:E209 enable_cutscene_pause_guard, RTS, 16-bit A, 16-bit X and Y.
 * Enable the cutscene pause guard.
 *
 * Handler of script opcode 0x81. What it does, why it exists and how scripts use it: the opcode entry
 * `knowledge/opcodes/81.md`, served at `soe://rom/assets/scripts/opcodes/81.md`.
 *
 * Drafted from the asm by tools/c-to-rom/draft.mts; the description is the knowledge entry's (confirmed).
 */
#include "soe.h"
#include "soe_ram.h"

void cutscene_pause_activate_bind(soe_regs r);   /* $8C:C543 */

SOE_BIND(enable_cutscene_pause_guard, 0x8CE209, RTS)
{
    SOE_AT(0xE209);
    cutscene_pause_activate_bind(soe_pass(r));
    soe_carry(r, true);
}
