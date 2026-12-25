/*
 * $8C:B9A7 dialogue_choice_character_append, RTL, 16-bit A, 16-bit X and Y.
 * Append selected glyph code to naming buffer and advance length counter.
 *
 * Appends a single chosen character glyph to the active text entry buffer: - Adjusts ASCII character index by `-0x20` to
 * map to internal font glyph IDs. - Stores the encoded byte at the destination buffer cursor (`$000A,Y + $000E,Y`). -
 * Increments the active text length counter at `$000E,Y`. Full disassembly and clean C reconstruction:
 * `docs/disassembly/ui/dialogue-choice-box.md`.
 *
 * Drafted from the asm by tools/c-to-rom/draft.mts; the description is the knowledge entry's (confirmed).
 */
#include "soe.h"
#include "soe_ram.h"

SOE_ENTRY_DB(dialogue_choice_character_append, 0x8CA3AF)

SOE_BIND(dialogue_choice_character_append, 0x8CB9A7, RTL)
{
    uint16_t saved_x;

    SOE_AT(0xB9A7);
    DP16(r, 0x8Eu) = r->y;
    DP16(r, 0x12u) = r->a;
    DP16(r, 0x14u) = (uint16_t)(ABSI16(r, 0x000Eu, r->y) + ABSI16(r, 0x000Au, r->y));
    r->y = (uint16_t)(DP16(r, 0x12u) - 0x0020u);
    SOE_LOAD(0xB9BA, r->y);
    r->a = LONG16(SOE_DPPTR(r, 0x92u) + r->y) & 0x00FFu;
    r->y = DP16(r, 0x8Eu);
    SOE_LOAD(0xB9C0, r->y);
    soe_carry(r, false);
    r->a = soe_adc16(r, r->a, ABSI16(r, DIRECT_PAGE_BLOCK_ADDR, r->y));
    soe_cmp16(r, r->a, DP16(r, 0x14u));
    if ((int16_t)(r->a - DP16(r, 0x14u)) >= 0) {
        SOE_AT(0xB9D8);
        return;
    }
    SOE_AT(0xB9CA);
    saved_x = r->x;
    SOE_PUSH(0xB9CA, saved_x);
    r->a = DP16(r, 0x12u);
    LONG16(SOE_DPPTR(r, 0x22u) + r->x) = r->a;
    r->y = DP16(r, 0x8Eu);
    soe_nz16(r, r->y);
    soe_call_rtl(0x8CA3AFu, r);   /* dialogue_multiline_text_line_wrap_and_blit */
    r->x = (uint16_t)(saved_x + 1u);
    soe_nz16(r, r->x);
    SOE_AT(0xB9D8);
}
