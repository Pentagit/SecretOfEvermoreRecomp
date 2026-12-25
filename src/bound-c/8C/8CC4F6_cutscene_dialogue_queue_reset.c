/*
 * $8C:C4F6 cutscene_dialogue_queue_reset, RTL, 16-bit A, 16-bit X and Y.
 * Reset cutscene dialogue queue pointers and clear active text window.
 *
 * Resets the cutscene text box subsystem. If a text window is active, it calls `$8C:ADE5` to clear record `$034D`,
 * resets the circular script queue head (`$0B31`) and tail (`$0B2F`) indices to zero, and preserves only bit 15
 * (`$8000`, the cutscene pause lock) in `$0B2B`. Full disassembly and clean C reconstruction:
 * `docs/disassembly/script-vm/cutscene-scheduler.md`.
 *
 * Drafted from the asm by tools/c-to-rom/draft.mts; the description is the knowledge entry's (confirmed).
 */
#include "soe.h"
#include "soe_ram.h"

SOE_OWN_DB(cutscene_dialogue_queue_reset)

SOE_BIND(cutscene_dialogue_queue_reset, 0x8CC4F6, RTL)
{
    uint8_t caller_db;

    SOE_AT(0xC4F6);
    caller_db = r->db;
    r->db = 0x8Cu;
    r->a = RAM16(CHOICE_PROMPT_STATE_ADDR) & 0x7FFFu;
    if (r->a != 0) {
        SOE_AT(0xC501);
        r->y = 0x034Du;
        soe_nz16(r, r->y);
        soe_call_rtl(0x8CADE5u, r);   /* cutscene_camera_zoom_and_dialog_anchor_step */
    }
    SOE_AT(0xC508);
    r->a = RAM16(ACTIVE_PLAYER_CHAR_INDEX_ADDR);
    soe_cmp16(r, r->a, RAM16(DIALOGUE_LINE_IDX_ADDR));
    SOE_AT(0xC510);
    RAM16(ACTIVE_PLAYER_CHAR_INDEX_ADDR) = 0u;
    RAM16(DIALOGUE_LINE_IDX_ADDR) = 0u;
    r->a = RAM16(CHOICE_PROMPT_STATE_ADDR) & 0x8000u;
    RAM16(CHOICE_PROMPT_STATE_ADDR) = r->a;
    r->db = caller_db;
    soe_nz8(r, caller_db);
}
