/*
 * $8C:D988 script_op_55, RTS, 16-bit A, 16-bit X and Y.
 * Script opcode 0x55.
 *
 * Handler of script opcode 0x55. It closes the default text window at `$7E:034D` through `$8C:ADE5`, activates the next
 * queued dialogue through `$8C:C55D`, then returns carry set. The host-side model is documented in
 * `docs/disassembly/script-vm/opcode-55-text-end.md`.
 *
 * Drafted from the asm by tools/c-to-rom/draft.mts; the description is the knowledge entry's (confirmed).
 */
#include "soe.h"
#include "soe_ram.h"

SOE_OWN_DB(script_op_55)

SOE_BIND(script_op_55, 0x8CD988, RTS)
{
    uint8_t caller_db;
    uint16_t saved_y;

    SOE_AT(0xD988);
    caller_db = r->db;
    r->db = 0x80u;
    r->y = 0x034Du;
    soe_nz16(r, r->y);
    soe_call_rtl(0x8CADE5u, r);   /* cutscene_camera_zoom_and_dialog_anchor_step */
    saved_y = r->y;
    soe_call_rtl(0x8CC55Du, r);   /* cutscene_dialogue_activate */
    r->db = caller_db;
    r->y = saved_y;
    soe_nz8(r, caller_db);
    soe_carry(r, true);
}
