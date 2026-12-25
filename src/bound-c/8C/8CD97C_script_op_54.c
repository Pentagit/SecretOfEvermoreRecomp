/*
 * $8C:D97C script_op_54, RTS, 16-bit A, 16-bit X and Y.
 * Script opcode 0x54.
 *
 * Handler of script opcode 0x54. It resolves the indexed window record through `$8C:D967`, closes it through `$8C:ADE5`,
 * activates the next queued dialogue through `$8C:C55D`, and returns carry set. The host-side model is documented in
 * `docs/disassembly/script-vm/opcode-54-text-end.md`.
 *
 * Drafted from the asm by tools/c-to-rom/draft.mts; the description is the knowledge entry's (confirmed).
 */
#include "soe.h"
#include "soe_ram.h"

void script_window_record_operand_bind(soe_regs r);   /* $8C:D967 */

SOE_OWN_DB(script_op_54)

SOE_BIND(script_op_54, 0x8CD97C, RTS)
{
    uint8_t caller_db;
    uint16_t saved_y;

    SOE_AT(0xD97C);
    caller_db = r->db;
    r->db = 0x80u;
    soe_nz8(r, 0x80u);
    script_window_record_operand_bind(soe_pass(r));
    r->y = r->a;
    soe_nz16(r, r->y);
    SOE_AT(0xD991);
    soe_call_rtl(0x8CADE5u, r);   /* cutscene_camera_zoom_and_dialog_anchor_step */
    saved_y = r->y;
    soe_call_rtl(0x8CC55Du, r);   /* cutscene_dialogue_activate */
    r->db = caller_db;
    r->y = saved_y;
    soe_nz8(r, caller_db);
    soe_carry(r, true);
}
