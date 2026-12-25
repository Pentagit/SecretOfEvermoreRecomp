/*
 * $8C:B9D9 dialogue_choice_backspace_or_erase_glyph, RTL, 16-bit A, 16-bit X and Y.
 * Dialogue choice erase glyph / adjust horizontal cursor position.
 *
 * Handles backspacing or clearing text glyphs during dialogue menu choice selection. Reads character at `[<$22],Y` and
 * clears it in the buffer. For spaces (`$20`), subtracts standard indentation `+$04,X`; for characters, queries
 * variable-width metric table `[<$92],Y`, adjusts cursor position, and calls `dialogue_glyph_decode_and_width_lookup`
 * (`$8C:A928`).
 *
 * Drafted from the asm by tools/c-to-rom/draft.mts; the description is the knowledge entry's (confirmed).
 */
#include "soe.h"
#include "soe_ram.h"

SOE_ENTRY_DB(dialogue_choice_backspace_or_erase_glyph, 0x8CA928)

SOE_BIND(dialogue_choice_backspace_or_erase_glyph, 0x8CB9D9, RTL)
{
    uint16_t saved_y;

    SOE_AT(0xB9D9);
    saved_y = r->y;
    DP16(r, 0x12u) = LONG16(SOE_DPPTR(r, 0x22u) + r->y) & 0x00FFu;
    LONG16(SOE_DPPTR(r, 0x22u) + r->y) = r->d;
    r->a = DP16(r, 0x12u);
    if (r->a != 0x0020u) {
        SOE_AT(0xB9F7);
        DP8(r, 0x12u) = SOE_A8(r);
        soe_set_a8(r, (uint8_t)(SOE_A8(r) - 0x20u));
        r->y = r->a;
        SOE_LOAD(0xB9FE, r->y);
        DP8(r, 0x48u) = ABSI8(r, 0x0002u, r->x);
        soe_carry(r, true);
        soe_set_a8(r, soe_sbc8(r, ABSI8(r, DIRECT_PAGE_BLOCK_ADDR, r->x), ABSI8(r, 0x0006u, r->x)));
        soe_set_a8(r, soe_sbc8(r, SOE_A8(r), LONG8(SOE_DPPTR(r, 0x92u) + r->y)));
        DP8(r, 0x46u) = SOE_A8(r);
        ABSI8(r, DIRECT_PAGE_BLOCK_ADDR, r->x) = SOE_A8(r);
        soe_set_a8(r, DP8(r, 0x12u));
        r->y = r->x;
        soe_nz8(r, SOE_A8(r));
        soe_call_rtl(0x8CA928u, r);   /* dialogue_glyph_decode_and_width_lookup */
        r->y = saved_y;
        soe_nz16(r, r->y);
        return;
    }
    SOE_AT(0xB9EB);
    soe_carry(r, true);
    r->a = soe_sbc16(r, ABSI16(r, DIRECT_PAGE_BLOCK_ADDR, r->x), ABSI16(r, 0x0004u, r->x));
    ABSI16(r, DIRECT_PAGE_BLOCK_ADDR, r->x) = r->a;
    r->y = saved_y;
    soe_nz16(r, r->y);
}
