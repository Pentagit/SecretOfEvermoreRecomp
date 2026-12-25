/*
 * $8C:E65F clear_script_text_window, RTS, 16-bit A, 16-bit X and Y.
 * Clear script text window state.
 *
 * Handler of script opcode 0xA1. What it does, why it exists and how scripts use it: the opcode entry
 * `knowledge/opcodes/a1.md`, served at `soe://rom/assets/scripts/opcodes/a1.md`.
 *
 * Drafted from the asm by tools/c-to-rom/draft.mts; the description is the knowledge entry's (confirmed).
 */
#include "soe.h"
#include "soe_ram.h"

SOE_OWN_DB(clear_script_text_window)

SOE_BIND(clear_script_text_window, 0x8CE65F, RTS)
{
    uint8_t caller_db;

    SOE_AT(0xE65F);
    caller_db = r->db;
    r->db = 0x8Cu;
    r->y = 0x0435u;
    soe_nz16(r, r->y);
    soe_call_rtl(0x8CADE5u, r);   /* cutscene_camera_zoom_and_dialog_anchor_step */
    RAM16(RING_MENU_ALCH_ALIGN_PAD_ADDR) = 0u;
    r->db = caller_db;
    soe_nz8(r, caller_db);
    soe_carry(r, true);
}
