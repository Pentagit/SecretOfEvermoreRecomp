/*
 * $8C:E295 script_op_87_music_tempo, RTS, 16-bit A, 16-bit X and Y.
 * Script opcode 0x87: set the music tempo.
 *
 * Handler of script opcode 0x87. What it does, why it exists and how scripts use it: the opcode entry
 * `knowledge/opcodes/87.md`, served at `soe://rom/assets/scripts/opcodes/87.md`.
 *
 * Drafted from the asm by tools/c-to-rom/draft.mts; the description is the knowledge entry's (confirmed).
 */
#include "soe.h"
#include "soe_ram.h"

SOE_OWN_DB(script_op_87_music_tempo, 0x8CEA43)

SOE_BIND(script_op_87_music_tempo, 0x8CE295, RTS)
{
    uint8_t caller_db;

    SOE_AT(0xE295);
    soe_call_rtl(0x8CEA43u, r);   /* script_eval_expression */
    caller_db = r->db;
    r->db = 0x80u;
    r->y = r->a;
    r->a = 0x002Au;
    soe_nz16(r, r->a);
    soe_call_rtl(0x8C81FDu, r);   /* apu_command_handshake */
    r->db = caller_db;
    soe_nz8(r, caller_db);
    soe_carry(r, true);
}
