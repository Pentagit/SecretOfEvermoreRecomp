/*
 * $8C:A3AF dialogue_multiline_text_line_wrap_and_blit, RTL, 16-bit A, 16-bit X and Y.
 * Dialogue window multiline text layout, line wrap and glyph blitter.
 *
 * Central text formatting and rendering engine for dialogue boxes, shop menus, trade menus, and alchemy formula
 * descriptions. Computes word-wrap breakpoints across lines and draws 1bpp/2bpp font glyphs into UI tilemap VRAM
 * buffers.
 *
 * Drafted from the asm by tools/c-to-rom/draft.mts; the description is the knowledge entry's (confirmed).
 */
#include "soe.h"
#include "soe_ram.h"

#define RDMPYL      0x4216u
#define WRMPYA      0x4202u

void sub_8CA58A_bind(soe_regs r);   /* $8C:A58A */
void sub_8CA4F4_bind(soe_regs r);   /* $8C:A4F4 */

SOE_ENTRY_DB(dialogue_multiline_text_line_wrap_and_blit, 0x8CA58A, 0x8CA5A2, 0x8CA4F4)

SOE_BIND(dialogue_multiline_text_line_wrap_and_blit, 0x8CA3AF, RTL)
{
    uint16_t saved_a;
    uint16_t io_value;

    SOE_AT(0xA3AF);
    DP16(r, 0x8Eu) = r->y;
    soe_nz16(r, r->a);
    soe_carry(r, true);
    if (r->a != 0) {
        goto at_A3B7;
    }
    SOE_AT(0xA3B6);
    return;
at_A3B7:
    SOE_AT(0xA3B7);
    if ((int16_t)(r->a - 0x0084u) >= 0) {
        goto at_A3BF;
    }
    SOE_AT(0xA3BC);
    SOE_AT(0xA4FE);
    if (r->a != 0x000Au) {
        goto at_A517;
    }
    SOE_AT(0xA503);
    ABSI16(r, DIRECT_PAGE_BLOCK_ADDR, r->y) = ABSI16(r, 0x000Au, r->y);
    soe_carry(r, false);
    r->a = soe_adc16(r, ABS16(r, FONT_GLYPH_HEIGHT_ADDR), ABSI16(r, 0x0008u, r->y));
    r->a = soe_adc16(r, r->a, ABSI16(r, 0x0002u, r->y));
    ABSI16(r, 0x0002u, r->y) = r->a;
    return;
at_A517:
    SOE_AT(0xA517);
    if (r->a != 9u) {
        goto at_A52F;
    }
    SOE_AT(0xA51C);
    soe_carry(r, true);
    r->a = soe_sbc16(r, ABSI16(r, DIRECT_PAGE_BLOCK_ADDR, r->y), ABSI16(r, 0x000Au, r->y));
    soe_call_rtl(0x8CAAFAu, r);   /* dialogue_window_find_text_wrap_breakpoint */
    soe_carry(r, false);
    r->a = soe_adc16(r, r->a, ABSI16(r, 0x000Au, r->y));
    ABSI16(r, DIRECT_PAGE_BLOCK_ADDR, r->y) = r->a;
    return;
at_A52F:
    SOE_AT(0xA52F);
    if (r->a != 0x0020u) {
        goto at_A53A;
    }
    SOE_AT(0xA534);
    r->a = ABSI16(r, 0x0004u, r->y);
    soe_nz16(r, r->a);
    soe_carry(r, false);
    sub_8CA58A_bind(soe_pass(r));
    return;
at_A53A:
    SOE_AT(0xA53A);
    DP16(r, 0x12u) = r->a;
    soe_carry(r, true);
    r->a = soe_sbc16(r, (uint16_t)(ABSI16(r, 0x001Cu, r->y) << 3), ABSI16(r, 0x000Au, r->y));
    DP16(r, 0x14u) = (uint16_t)(r->a - ABSI16(r, DIRECT_PAGE_BLOCK_ADDR, r->y) - 1u + (r->p & SOE_C));
    soe_carry(r, true);
    r->a = soe_sbc16(r, DP16(r, 0x12u), 0x0020u);
    r->y = r->a;
    SOE_LOAD(0xA551, r->y);
    r->a = LONG16(SOE_DPPTR(r, 0x92u) + r->y) & 0x00FFu;
    r->y = DP16(r, 0x8Eu);
    SOE_LOAD(0xA557, r->y);
    soe_cmp16(r, r->a, DP16(r, 0x14u));
    if ((int16_t)(r->a - DP16(r, 0x14u)) >= 0) {
        goto at_A586;
    }
    SOE_AT(0xA55D);
    DP16(r, 0x46u) = ABSI16(r, DIRECT_PAGE_BLOCK_ADDR, r->y);
    DP16(r, 0x48u) = ABSI16(r, 0x0002u, r->y);
    r->a = ABSI16(r, 0x0012u, r->y);
    if ((r->a & 2u) == 0) {
        goto at_A580;
    }
    SOE_AT(0xA56F);
    r->a = DP16(r, 0x12u);
    saved_a = r->a;
    SOE_PUSH(0xA571, saved_a);
    soe_nz16(r, r->a);
    soe_call_rtl(0x8CA5A2u, r);   /* font_glyph_bitmap_blit */
    DP16(r, 0x46u)++;
    r->a = saved_a;
    soe_nz16(r, DP16(r, 0x46u));
    soe_call_rtl(0x8CA5A2u, r);   /* font_glyph_bitmap_blit */
    r->a++;
    goto at_A586;
at_A580:
    SOE_AT(0xA580);
    r->a = DP16(r, 0x12u);
    soe_nz16(r, r->a);
    soe_call_rtl(0x8CA5A2u, r);   /* font_glyph_bitmap_blit */
at_A586:
    SOE_AT(0xA586);
    soe_carry(r, false);
    r->a = soe_adc16(r, r->a, ABSI16(r, 0x0006u, r->y));
    sub_8CA58A_bind(soe_pass(r));
    return;
at_A3BF:
    SOE_AT(0xA3BF);
    r->a = (uint16_t)((r->a & 0x007Fu) << 1);
    r->x = r->a;
    SOE_LOAD(0xA3C3, r->x);
    soe_nz16(r, r->x);
    soe_carry(r, false);
    switch (r->x) {
    case 0x0016u: goto at_A472;
    case 0x002Cu: goto at_A4EA;
    case 0x002Eu: goto at_A4F4;
    default: break;
    }
    soe_call_rtl(0x8C0000u | LONG16(0x8C0000u | (0xA3C7u + r->x)), r);   /* a jump: the handler returns for this routine */
    return;
at_A4F4:
    sub_8CA4F4_bind(soe_pass(r));
    return;
at_A4EA:
    SOE_AT(0xA4EA);
    r->a = ABSI16(r, 0x0012u, r->y) | 0x0040u;
    ABSI16(r, 0x0012u, r->y) = r->a;
    soe_nz16(r, r->a);
    return;
at_A472:
    SOE_AT(0xA472);
    soe_db_write16(r, WRMPYA, ABS16(r, DIALOGUE_TOKEN_CALL_DEPTH_ADDR) | 0x0400u);
    ABS16(r, DIALOGUE_TOKEN_CALL_DEPTH_ADDR)++;
    io_value = soe_db_read16(r, RDMPYL);
    r->x = (uint16_t)(4u + io_value);
    SOE_LOAD(0xA485, r->x);
    r->a = (uint16_t)((ABSI16(r, DIRECT_PAGE_BLOCK_ADDR, r->y) << 8 | ABSI16(r, DIRECT_PAGE_BLOCK_ADDR, r->y) >> 8) | ABSI16(r,
        0x0002u, r->y));
    ABSI16(r, DIALOGUE_TOKEN_CALL_DEPTH_ADDR, r->x) = r->a;
    r->y = DP16(r, 0x8Eu);
    SOE_LOAD(0xA498, r->y);
    soe_carry(r, false);
    r->a = soe_adc16(r, LONG16(SOE_DPPTR(r, 0x92u) + 0x0061u) & 0x00FFu, ABSI16(r, DIRECT_PAGE_BLOCK_ADDR, r->y));
    r->a = soe_adc16(r, r->a, ABSI16(r, 0x0006u, r->y));
    ABSI16(r, DIRECT_PAGE_BLOCK_ADDR, r->y) = r->a;
    r->x += 2u;
    ABSI16(r, DIALOGUE_TOKEN_CALL_DEPTH_ADDR, r->x) = 0x0081u;
    r->a = 0x0081u;
    soe_nz16(r, r->a);
}
