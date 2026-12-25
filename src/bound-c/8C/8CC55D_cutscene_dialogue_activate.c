/*
 * $8C:C55D cutscene_dialogue_activate, RTL, 16-bit A, 16-bit X and Y.
 * Dequeue pending script and construct 20x30 text window in VRAM.
 *
 * Clears pause bit 15 of `$0B2B`. If a dialogue request is pending, it pops the next 24-bit script instruction pointer
 * from circular queue `$7E:0DFB,x` (indexed by tail `$0B2F`) into DP `$22`–`$23`. It initializes the primary text window
 * record at `$7E:034D` to 20 columns by 30 rows, palette index 2, glyph delay 16, and border tile `$1924`. It calls
 * `$8C:AC8A` to assemble the frame, sets bit 4 of `$7E:035F` to mark the window active, and dispatches the streaming
 * text renderer at `$8C:9E03`. Full disassembly and clean C reconstruction:
 * `docs/disassembly/script-vm/cutscene-scheduler.md`.
 *
 * Drafted from the asm by tools/c-to-rom/draft.mts; the description is the knowledge entry's (confirmed).
 */
#include "soe.h"
#include "soe_ram.h"

SOE_OWN_DB(cutscene_dialogue_activate)

SOE_BIND(cutscene_dialogue_activate, 0x8CC55D, RTL)
{
    uint8_t caller_db;

    SOE_AT(0xC55D);
    r->a = ABS16(r, CHOICE_PROMPT_STATE_ADDR) & 0x7FFFu;
    ABS16(r, CHOICE_PROMPT_STATE_ADDR) = r->a;
    soe_nz16(r, r->a);
    if (r->a == 0) {
        SOE_AT(0xC5E1);
        return;
    }
    SOE_AT(0xC568);
    caller_db = r->db;
    r->db = 0x80u;
    r->x = RAM16(ACTIVE_PLAYER_CHAR_INDEX_ADDR);
    SOE_LOAD(0xC56E, r->x);
    DP16(r, 0x22u) = LONG16(0x800DFBu + r->x);
    DP16(r, 0x23u) = LONG16(0x800DFCu + r->x);
    RAM16(WINDOW_DESCRIPTOR_0_ADDR + 0x0Au) = 0u;
    RAM16(WINDOW_DESCRIPTOR_0_ADDR + 0x0Cu) = 0u;
    RAM16(WINDOW_DESCRIPTOR_0_ADDR + 4u) = 4u;
    RAM16(WINDOW_DESCRIPTOR_0_ADDR + 6u) = 1u;
    RAM16(WINDOW_DESCRIPTOR_0_ADDR + 8u) = 0u;
    RAM16(WINDOW_DESCRIPTOR_0_ADDR + 0x16u) = 1u;
    RAM16(WINDOW_DESCRIPTOR_0_ADDR + 0x14u) = 0x0014u;
    RAM16(WINDOW_DESCRIPTOR_0_ADDR + 0x1Cu) = 0x001Eu;
    RAM16(WINDOW_DESCRIPTOR_0_ADDR + 0x1Eu) = 2u;
    RAM16(WINDOW_DESCRIPTOR_0_ADDR + 0x20u) = 0x0010u;
    RAM16(WINDOW_DESCRIPTOR_0_ADDR + 0x24u) = 0u;
    RAM16(WINDOW_DESCRIPTOR_0_ADDR + 0x28u) = 0u;
    RAM16(WINDOW_DESCRIPTOR_0_ADDR + 0x26u) = 0x1924u;
    RAM16(WINDOW_DESCRIPTOR_0_ADDR + 0x2Au) = 1u;
    r->a = 1u;
    r->y = 0x034Du;
    soe_nz16(r, r->y);
    soe_call_rtl(0x8CAC8Au, r);   /* window_open_setup */
    soe_bit_imm(r, RAM16(WINDOW_DESCRIPTOR_0_ADDR + 0x12u), 0x0010u);
    RAM16(WINDOW_DESCRIPTOR_0_ADDR + 0x12u) |= 0x0010u;
    r->a = 0x0010u;
    r->p = (uint8_t)((r->p & ~SOE_N) | ((int16_t)r->a < 0 ? SOE_N : 0));
    soe_call_rtl(0x8C9E03u, r);   /* dialogue_format_and_append_line */
    r->db = caller_db;
    soe_nz8(r, caller_db);
    SOE_AT(0xC5E1);
}
