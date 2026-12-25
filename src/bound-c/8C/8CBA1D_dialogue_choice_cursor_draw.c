/*
 * $8C:BA1D dialogue_choice_cursor_draw, RTL, 16-bit A, 16-bit X and Y.
 * Dialogue multiple-choice prompt cursor animator and blitter.
 *
 * Computes screen pixel coordinates and draws the animated selection cursor for dialogue choices and prompts. Multiplies
 * window column tile offset `+$16,Y` by 8 and adds fine X into direct page `$02`; multiplies row tile offset `+$14,Y` by
 * 8, adds fine Y and font pitch `$0B3D` into direct page `$04`. Sets priority layer `$0036`, steps cursor animation
 * bytecode via `$90:80D2` using record `Y = $0858`, and blits the sprite to OAM via `$90:81BD`.
 *
 * Drafted from the asm by tools/c-to-rom/draft.mts; the description is the knowledge entry's (confirmed).
 */
#include "soe.h"
#include "soe_ram.h"

SOE_ENTRY_DB(dialogue_choice_cursor_draw, 0x9080D2, 0x9081BD)

SOE_BIND(dialogue_choice_cursor_draw, 0x8CBA1D, RTL)
{
    SOE_AT(0xBA1D);
    DP16(r, 0x02u) = (uint16_t)((ABSI16(r, 0x0016u, r->y) << 3) + ABSI16(r, DIRECT_PAGE_BLOCK_ADDR, r->y));
    soe_carry(r, false);
    r->a = soe_adc16(r, (uint16_t)(ABSI16(r, 0x0014u, r->y) << 3), ABSI16(r, 0x0002u, r->y));
    r->a = soe_adc16(r, r->a, ABS16(r, FONT_GLYPH_HEIGHT_ADDR));
    DP16(r, 0x04u) = r->a;
    DP16(r, 0x06u) = 0x0036u;
    r->a = 0x0036u;
    r->y = 0x0858u;
    soe_nz16(r, r->y);
    soe_call_rtl(0x9080D2u, r);   /* entity_anim_frame_advance_step */
    soe_call_rtl(0x9081BDu, r);   /* anim_record_draw_sprite_to_oam */
}
