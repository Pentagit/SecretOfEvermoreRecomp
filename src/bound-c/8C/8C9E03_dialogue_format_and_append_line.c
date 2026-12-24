/*
 * $8C:9E03 dialogue_format_and_append_line, RTL, 16-bit A, 16-bit X and Y.
 * Variable token expander and word-wrap line measurer.
 *
 * Coordinates dialogue string line formatting, token expansion, and proportional word-wrapping for in-game text windows.
 * Scans string bytes: control tokens `0x81`–`0x84` expand dynamically into Boy's name (`$7E:2210`), Dog's name
 * (`$7E:2234`), `"player 3\0"`, and `"player 4\0"`. Accumulates character widths from font metrics table at `[$92]` and
 * wraps lines before overflowing window column bounds (`$0E,Y`).
 *
 * Drafted from the asm by tools/c-to-rom/draft.mts; the description is the knowledge entry's (confirmed).
 */
#include "soe.h"
#include "soe_ram.h"

void dialogue_window_glyph_vram_buffer_alloc_bind(soe_regs r);   /* $8C:B5A4 */
void joypad_acknowledge_or_clear_buttons_bind(soe_regs r);   /* $80:8597 */

SOE_ENTRY_DB(dialogue_format_and_append_line, 0x8CB5A4, 0x8EE41E, 0x8CAF2B, 0x8CA3AF)

SOE_BIND(dialogue_format_and_append_line, 0x8C9E03, RTL)
{
    uint16_t saved_x;
    uint16_t saved_y;
    uint16_t pulled;
    uint16_t pulled_2;
    uint16_t saved_word_3;
    uint16_t saved_word_4;
    uint16_t saved_x_4;
    uint16_t saved_y_3;
    uint16_t saved_word;
    uint16_t saved_word_2;
    uint16_t saved_x_3;
    uint16_t saved_x_2;
    uint16_t saved_y_2;
    bool kept;

    SOE_AT(0x9E03);
    dialogue_window_glyph_vram_buffer_alloc_bind(soe_pass(r));
    soe_carry(r, true);
    r->a = soe_sbc16(r, (uint16_t)(ABSI16(r, 0x001Cu, r->y) << 3), ABSI16(r, 0x000Au, r->y));
    r->a = soe_sbc16(r, r->a, ABSI16(r, 0x000Au, r->y));
    ABSI16(r, 0x000Eu, r->y) = r->a;
    ABS16(r, DIALOGUE_LINE_DECODE_BUF_ADDR) = 0u;
    DP16(r, 0x8Eu) = r->y;
    r->a = 0xFF7Fu & ABSI16(r, 0x0012u, r->y);
    ABSI16(r, 0x0012u, r->y) = r->a;
    soe_nz16(r, r->a);
at_9E25:
    SOE_AT_LOOP(0x9E25, r);
    r->a = ABSI16(r, 0x0012u, r->y);
    r->x = 0u;
    if ((r->a & 0x0030u) == 0) {
        goto at_9E34;
    }
    SOE_AT(0x9E30);
    DP16(r, 0x0Cu) = 0u;
    goto at_9E3D;
at_9E34:
    SOE_AT(0x9E34);
    soe_carry(r, true);
    r->a = soe_sbc16(r, ABSI16(r, DIRECT_PAGE_BLOCK_ADDR, r->y), ABSI16(r, 0x000Au, r->y));
    DP16(r, 0x0Cu) = r->a;
at_9E3D:
    SOE_AT(0x9E3D);
    DP16(r, 0x02u) = 0u;
    r->a = ABSI16(r, 0x0012u, r->y);
    DP16(r, 0x06u) = r->a;
    soe_nz16(r, r->a);
at_9E44:
    SOE_AT_LOOP(0x9E44, r);
    DP16(r, 0x0Au) = 0u;
    r->y = 0u;
    soe_nz16(r, r->y);
at_9E49:
    SOE_AT_LOOP(0x9E49, r);
    saved_x = r->x;
    SOE_PUSH(0x9E4F, saved_x);
    r->a = LONG16(SOE_DPPTR(r, 0x22u) + r->y) & 0x00FFu;
    r->y++;
    if (r->a != 0) {
        goto at_9E55;
    }
    SOE_AT(0x9E52);
    goto at_9F4E;
at_9E55:
    SOE_AT(0x9E55);
    if ((int16_t)(r->a - 0x0080u) < 0) {
        goto at_9EA3;
    }
    SOE_AT(0x9E5A);
    r->a = (uint16_t)((r->a & 0x007Fu) << 1);
    r->x = r->a;
    SOE_LOAD(0x9E5E, r->x);
    soe_nz16(r, r->x);
    soe_carry(r, false);
    switch (r->x) {
    case 0u: goto at_9E62;
    case 2u: case 4u: case 6u: case 8u: case 0x000Au: case 0x000Cu: case 0x000Eu: case 0x0010u:
    case 0x0012u: case 0x0018u: case 0x001Au: case 0x001Cu: case 0x001Eu: case 0x0020u: case 0x0022u: case 0x0024u:
    case 0x0026u: case 0x0028u: case 0x002Au: case 0x002Cu: case 0x002Eu: case 0x0030u: case 0x0032u: case 0x0042u:
    case 0x0044u: case 0x0046u: case 0x0048u: case 0x004Au: case 0x004Cu: case 0x004Eu: case 0x0050u: case 0x0052u: goto at_9F4E;
    case 0x0016u: goto at_9E8A;
    default: break;
    }
    soe_call_rtl(0x8C0000u | LONG16(0x8C0000u | (0x9EFAu + r->x)), r);   /* a jump: the handler returns for this routine */
    return;
at_9E8A:
    SOE_AT(0x9E8A);
    saved_y = r->y;
    SOE_PUSH(0x9E8A, saved_y);
    soe_carry(r, false);
    r->a = soe_adc16(r, LONG16(SOE_DPPTR(r, 0x92u) + 0x0061u) & 0x00FFu, DP16(r, 0x0Au));
    r->y = DP16(r, 0x8Eu);
    SOE_LOAD(0x9E96, r->y);
    r->a = soe_adc16(r, r->a, ABSI16(r, 0x0006u, r->y));
    DP16(r, 0x0Au) = r->a;
    r->x = saved_x;
    r->y = saved_y;
    soe_nz16(r, r->x);
    soe_carry(r, false);
    goto at_9E49;
at_9E62:
    SOE_AT(0x9E62);
    r->x = saved_x;
    r->y += 2u;
    soe_nz16(r, r->x);
    goto at_9E49;
at_9EA3:
    SOE_AT(0x9EA3);
    if (r->a != 0x000Au) {
        goto at_9EAB;
    }
    SOE_AT(0x9EA8);
    goto at_9F4E;
at_9EAB:
    SOE_AT(0x9EAB);
    if (r->a != 0x0020u) {
        goto at_9EC0;
    }
    SOE_AT(0x9EB0);
    r->y = DP16(r, 0x8Eu);
    SOE_LOAD(0x9EB0, r->y);
    soe_carry(r, false);
    r->a = soe_adc16(r, DP16(r, 0x02u), ABSI16(r, 0x0004u, r->y));
    DP16(r, 0x02u) = (uint16_t)(r->a + ABSI16(r, 0x0006u, r->y) + (r->p & SOE_C));
    goto at_9F4E;
at_9EC0:
    SOE_AT(0x9EC0);
    soe_cmp16(r, r->a, 9u);
    if (r->a != 9u) {
        goto at_9ED6;
    }
    SOE_AT(0x9EC5);
    r->a = DP16(r, 0x0Cu);
    soe_nz16(r, r->a);
    soe_call_rtl(0x8CAAFAu, r);   /* dialogue_window_find_text_wrap_breakpoint */
    DP16(r, 0x02u) = (uint16_t)(r->a - DP16(r, 0x0Cu) + DP16(r, 0x02u));
at_9F4E:
    SOE_AT(0x9F4E);
    soe_carry(r, false);
    r->a = soe_adc16(r, DP16(r, 0x0Au), DP16(r, 0x0Cu));
    r->y = DP16(r, 0x8Eu);
    SOE_LOAD(0x9F54, r->y);
    r->x = saved_x;
    soe_cmp16(r, r->a, ABSI16(r, 0x000Eu, r->y));
    if (r->a == ABSI16(r, 0x000Eu, r->y)) {
        goto at_9F6F;
    }
    SOE_AT(0x9F5B);
    if (r->p & SOE_N) {
        goto at_9F6F;
    }
    SOE_AT(0x9F5D);
    r->a = ABSI16(r, 0x0012u, r->y);
    if ((r->a & 0x0400u) != 0) {
        goto at_9F6F;
    }
    SOE_AT(0x9F65);
    r->a = DP16(r, 0x0Au);
    soe_cmp16(r, r->a, ABSI16(r, 0x000Eu, r->y));
    if ((int16_t)(r->a - ABSI16(r, 0x000Eu, r->y)) >= 0) {
        goto at_9F6F;
    }
    SOE_AT(0x9F6C);
    goto at_A17F;
at_9F6F:
    SOE_AT(0x9F6F);
    DP16(r, 0x0Cu) = r->a;
    r->y = 0u;
    soe_nz16(r, r->y);
at_9F74:
    SOE_AT_LOOP(0x9F74, r);
    r->a = LONG16(SOE_DPPTR(r, 0x22u) + r->y) & 0x00FFu;
    r->y++;
    if ((int16_t)(r->a - 0x0080u) >= 0) {
        goto at_9F82;
    }
    SOE_AT(0x9F7F);
    SOE_AT(0xA12E);
    if (r->a != 0x000Au) {
        goto at_A140;
    }
    SOE_AT(0xA133);
    ABSI16(r, DIALOGUE_LINE_DECODE_BUF_ADDR, r->x) = 0u;
    soe_carry(r, false);
    r->a = soe_adc16(r, r->y, DP16(r, 0x22u));
    DP16(r, 0x22u) = r->a;
    r->y = DP16(r, 0x8Eu);
    SOE_LOAD(0xA13C, r->y);
    goto at_A17F;
at_A140:
    SOE_AT(0xA140);
    ABSI16(r, DIALOGUE_LINE_DECODE_BUF_ADDR, r->x) = r->a;
    r->x++;
    soe_carry(r, true);
    if (r->a != 0) {
        goto at_A16E;
    }
    SOE_AT(0xA149);
    DP16(r, 0x12u) = r->a;
    r->y = DP16(r, 0x8Eu);
    SOE_LOAD(0xA14B, r->y);
    r->a = ABSI16(r, 0x0010u, r->y);
    if (r->a == 0) {
        goto at_A162;
    }
    SOE_AT(0xA152);
    ABSI16(r, 0x0010u, r->y) = (uint16_t)(r->a - 1u);
    pulled = soe_pull16(0x8CA158u);
    DP16(r, 0x24u) = pulled;
    pulled_2 = soe_pull16(0x8CA15Bu);
    DP16(r, 0x22u) = pulled_2;
    r->a = pulled_2;
    r->x--;
    r->y = DP16(r, 0x12u);
    soe_nz16(r, r->x);
    goto at_9E44;
at_A162:
    SOE_AT(0xA162);
    ABSI16(r, 0x0012u, r->y) = 0x0080u | ABSI16(r, 0x0012u, r->y);
at_A17F:
    SOE_AT(0xA17F);
    r->a = ABSI16(r, 0x0012u, r->y);
    if ((r->a & 0x0010u) == 0) {
        goto at_A193;
    }
    SOE_AT(0xA187);
    soe_carry(r, true);
    r->a = soe_sbc16(r, ABSI16(r, 0x000Eu, r->y), DP16(r, 0x0Cu));
    kept = (r->a & 1u) != 0;
    r->a = r->a >> 1;
    ABSI16(r, DIRECT_PAGE_BLOCK_ADDR, r->y) = r->a;
    soe_carry(r, kept);
    goto at_A1A7;
at_A193:
    SOE_AT(0xA193);
    if ((r->a & 0x0020u) == 0) {
        goto at_A1A7;
    }
    SOE_AT(0xA198);
    soe_carry(r, true);
    r->a = soe_sbc16(r, (uint16_t)(ABSI16(r, 0x001Cu, r->y) << 3), DP16(r, 0x0Cu));
    r->a = soe_sbc16(r, r->a, ABSI16(r, 0x000Au, r->y));
    ABSI16(r, DIRECT_PAGE_BLOCK_ADDR, r->y) = r->a;
at_A1A7:
    SOE_AT(0xA1A7);
    r->x = 0u;
    soe_nz16(r, r->x);
at_A1AA:
    SOE_AT_LOOP(0xA1AA, r);
    r->a = ABSI16(r, DIALOGUE_LINE_DECODE_BUF_ADDR, r->x) & 0x00FFu;
    r->x++;
    if (r->a != 0) {
        goto at_A1B6;
    }
    SOE_AT(0xA1B3);
    SOE_AT(0xA346);
    r->a = ABSI16(r, 0x0012u, r->y);
    if ((r->a & 0x0080u) != 0) {
        goto at_A3AC;
    }
    SOE_AT(0xA34E);
    ABSI16(r, DIRECT_PAGE_BLOCK_ADDR, r->y) = ABSI16(r, 0x000Au, r->y);
    soe_carry(r, false);
    r->a = soe_adc16(r, ABSI16(r, 0x0002u, r->y), ABS16(r, FONT_GLYPH_HEIGHT_ADDR));
    ABSI16(r, 0x0002u, r->y) = (uint16_t)(r->a + ABSI16(r, 0x0008u, r->y) + (r->p & SOE_C));
    soe_carry(r, true);
    r->a = soe_sbc16(r, (uint16_t)(ABSI16(r, 0x001Eu, r->y) << 3), ABS16(r, FONT_GLYPH_HEIGHT_ADDR));
    soe_cmp16(r, r->a, ABSI16(r, 0x0002u, r->y));
    if ((int16_t)(r->a - ABSI16(r, 0x0002u, r->y)) < 0) {
        goto at_A373;
    }
    SOE_AT(0xA370);
    goto at_9E25;
at_A373:
    SOE_AT(0xA373);
    ABSI16(r, 0x0002u, r->y) = ABSI16(r, 0x000Cu, r->y);
    r->a = ABS16(r, JOYPAD1_HELD_ADDR) & 0xD0C0u;
    soe_nz16(r, r->a);
    joypad_acknowledge_or_clear_buttons_bind(soe_pass(r));
    r->a = ABS16(r, JOYPAD1_TRIGGERED_ADDR);
    r->p = (uint8_t)((r->p & ~SOE_N) | ((int16_t)r->a < 0 ? SOE_N : 0));
    soe_bit_imm(r, r->a, 0x0080u);
    if ((r->a & 0x0080u) != 0) {
        goto at_A3A5;
    }
at_A38B:
    SOE_AT_LOOP(0xA38B, r);
    saved_word_3 = DP16(r, 0x22u);
    SOE_PUSH(0xA38B, saved_word_3);
    saved_word_4 = DP16(r, 0x24u);
    SOE_PUSH(0xA38D, saved_word_4);
    soe_call_rtl(0x8EE41Eu, r);   /* per_frame_field_tick */
    DP16(r, 0x24u) = saved_word_4;
    DP16(r, 0x22u) = saved_word_3;
    r->a = ABS16(r, JOYPAD1_HELD_ADDR) & 0xD0C0u;
    soe_nz16(r, r->a);
    if (r->a == 0) {
        goto at_A38B;
    }
    SOE_AT(0xA3A1);
    joypad_acknowledge_or_clear_buttons_bind(soe_pass(r));
at_A3A5:
    SOE_AT(0xA3A5);
    soe_call_rtl(0x8CAF2Bu, r);   /* window_tilemap_buffer_init */
    goto at_9E25;
at_A3AC:
    SOE_AT(0xA3AC);
    r->y = DP16(r, 0x8Eu);
    soe_nz16(r, r->y);
    return;
at_A1B6:
    SOE_AT(0xA1B6);
    soe_cmp16(r, r->a, 0x0080u);
    if ((int16_t)(r->a - 0x0080u) >= 0) {
        goto at_A1BE;
    }
    SOE_AT(0xA1BB);
    SOE_AT(0xA30C);
    saved_x_4 = r->x;
    SOE_PUSH(0xA30C, saved_x_4);
    saved_y_3 = r->y;
    SOE_PUSH(0xA30D, saved_y_3);
    soe_call_rtl(0x8CA3AFu, r);   /* dialogue_multiline_text_line_wrap_and_blit */
    r->a = ABSI16(r, 0x0012u, r->y);
    if ((r->a & 0x0040u) == 0) {
        goto at_A338;
    }
    SOE_AT(0xA31A);
    r->a = (r->a & 0x0200u) ^ 0x0200u;
    if (r->a == 0) {
        goto at_A338;
    }
    SOE_AT(0xA322);
    r->a |= ABSI16(r, 0x0012u, r->y);
    ABSI16(r, 0x0012u, r->y) = r->a;
    saved_word = DP16(r, 0x22u);
    SOE_PUSH(0xA328, saved_word);
    saved_word_2 = DP16(r, 0x24u);
    SOE_PUSH(0xA32A, saved_word_2);
    soe_nz16(r, r->a);
    soe_call_rtl(0x8EE41Eu, r);   /* per_frame_field_tick */
    DP16(r, 0x24u) = saved_word_2;
    DP16(r, 0x22u) = saved_word;
    r->a = saved_word;
    goto at_A341;
at_A338:
    SOE_AT(0xA338);
    r->a = ABSI16(r, 0x0012u, r->y) & 0xFDFFu;
    ABSI16(r, 0x0012u, r->y) = r->a;
at_A341:
    SOE_AT(0xA341);
    r->x = saved_x_4;
    r->y = saved_y_3;
    soe_nz16(r, r->x);
    goto at_A1AA;
at_A1BE:
    SOE_AT(0xA1BE);
    DP16(r, 0x12u) = r->a;
    saved_x_3 = r->x;
    SOE_PUSH(0xA1C4, saved_x_3);
    r->x = (uint16_t)((r->a & 0x007Fu) << 1);
    SOE_LOAD(0xA1C5, r->x);
    r->a = DP16(r, 0x12u);
    soe_nz16(r, r->a);
    soe_carry(r, false);
    soe_call_rtl(0x8C0000u | LONG16(0x8C0000u | (0xA1CBu + r->x)), r);   /* a jump: the handler returns for this routine */
    return;
at_A16E:
    SOE_AT(0xA16E);
    soe_cmp16(r, r->a, 0x0020u);
    if (r->a == 0x0020u) {
        goto at_A176;
    }
    SOE_AT(0xA173);
    goto at_9F74;
at_A176:
    SOE_AT(0xA176);
    soe_carry(r, false);
    r->a = soe_adc16(r, r->y, DP16(r, 0x22u));
    DP16(r, 0x22u) = r->a;
    goto at_9E44;
at_9F82:
    SOE_AT(0x9F82);
    DP16(r, 0x12u) = r->a;
    saved_x_2 = r->x;
    SOE_PUSH(0x9F88, saved_x_2);
    r->x = (uint16_t)((r->a & 0x007Fu) << 1);
    SOE_LOAD(0x9F89, r->x);
    r->a = DP16(r, 0x12u);
    soe_nz16(r, r->a);
    soe_carry(r, false);
    soe_call_rtl(0x8C0000u | LONG16(0x8C0000u | (0x9F8Fu + r->x)), r);   /* a jump: the handler returns for this routine */
    return;
at_9ED6:
    SOE_AT(0x9ED6);
    saved_y_2 = r->y;
    SOE_PUSH(0x9EDA, saved_y_2);
    r->y = (uint16_t)(r->a - 0x0020u);
    SOE_LOAD(0x9EDB, r->y);
    DP16(r, 0x0Au) = (uint16_t)(DP16(r, 0x02u) + DP16(r, 0x0Au));
    DP16(r, 0x02u) = 0u;
    r->a = (uint16_t)((LONG16(SOE_DPPTR(r, 0x92u) + r->y) & 0x00FFu) + DP16(r, 0x0Au));
    r->y = DP16(r, 0x8Eu);
    SOE_LOAD(0x9EED, r->y);
    soe_carry(r, false);
    r->a = soe_adc16(r, r->a, ABSI16(r, 0x0006u, r->y));
    DP16(r, 0x0Au) = r->a;
    r->x = saved_x;
    r->y = saved_y_2;
    soe_nz16(r, r->x);
    goto at_9E49;
}
