/*
 * $8C:E203 advance_dialogue_queue, RTS, 16-bit A, 16-bit X and Y.
 * Advance the dialogue queue.
 *
 * Handler of script opcode 0x80. What it does, why it exists and how scripts use it: the opcode entry
 * `knowledge/opcodes/80.md`, served at `soe://rom/assets/scripts/opcodes/80.md`.
 *
 * Drafted from the asm by tools/c-to-rom/draft.mts; the description is the knowledge entry's (confirmed).
 */
#include "soe.h"
#include "soe_ram.h"

SOE_BIND(advance_dialogue_queue, 0x8CE203, RTS)
{
    SOE_AT(0xE203);
    soe_call_rtl(0x8CC55Du, r);   /* cutscene_dialogue_activate */
    soe_carry(r, true);
}
