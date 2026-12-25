/*
 * $8D:BF71 options_menu_window_formatter, RTL, 16-bit A, 16-bit X and Y.
 * Alchemy screen — the ingredients page.
 *
 * The alchemy screen's ingredients page (L/R from the formulas page): a window with every held ingredient, its count,
 * name and icon. Previously believed: the game options window (the name stays until the entry is renamed).
 *
 * Drafted from the asm by tools/c-to-rom/draft.mts; the description is the knowledge entry's (confirmed).
 */
#include "soe.h"
#include "soe_ram.h"

void cgram_palette_dma_enqueue_or_immediate_bind(soe_regs r);   /* $80:85FA */

SOE_ENTRY_DB(options_menu_window_formatter, 0x8085FA, 0x8CB647, 0x8CAFD0, 0x8CAC8A, 0x8C9E03, 0x8CA3AF)

SOE_BIND(options_menu_window_formatter, 0x8DBF71, RTL)
{
    uint16_t saved_x;

    SOE_AT(0xBF71);
    ABS16(r, WINDOW_DESCRIPTOR_1_ADDR + 0x18u) = 0xA3C0u;
    ABS16(r, WINDOW_DESCRIPTOR_2_ADDR + 0x18u) = 0xB040u;
    ABS16(r, WINDOW_DESCRIPTOR_3_ADDR + 0x18u) = 0xB400u;
    ABS16(r, WINDOW_DESCRIPTOR_1_ADDR + 0x1Au) = 0x0DE0u;
    ABS16(r, WINDOW_DESCRIPTOR_2_ADDR + 0x1Au) = 0x1420u;
    ABS16(r, WINDOW_DESCRIPTOR_3_ADDR + 0x1Au) = 0x1600u;
    DP16(r, 0x26u) = 0x1EA4u;
    DP16(r, 0x28u) = 0x00C4u;
    DP16(r, 0x2Eu) = 0u;
    r->a = 0u;
    r->x = 8u;
    soe_nz16(r, r->x);
    cgram_palette_dma_enqueue_or_immediate_bind(soe_pass(r));
    ABS16(r, WINDOW_DESCRIPTOR_7_ADDR + 0x0Au) = 0u;
    ABS16(r, WINDOW_DESCRIPTOR_7_ADDR + 0x0Cu) = 7u;
    ABS16(r, WINDOW_DESCRIPTOR_7_ADDR + 4u) = 4u;
    ABS16(r, WINDOW_DESCRIPTOR_7_ADDR + 6u) = 1u;
    ABS16(r, WINDOW_DESCRIPTOR_7_ADDR + 8u) = 1u;
    ABS16(r, WINDOW_DESCRIPTOR_0_ADDR + 0x0Au) = 0u;
    ABS16(r, WINDOW_DESCRIPTOR_0_ADDR + 0x0Cu) = 4u;
    ABS16(r, WINDOW_DESCRIPTOR_0_ADDR + 4u) = 1u;
    ABS16(r, WINDOW_DESCRIPTOR_0_ADDR + 6u) = 1u;
    ABS16(r, WINDOW_DESCRIPTOR_0_ADDR + 8u) = 2u;
    ABS16(r, WINDOW_DESCRIPTOR_1_ADDR + 0x0Au) = 3u;
    ABS16(r, WINDOW_DESCRIPTOR_1_ADDR + 0x0Cu) = 4u;
    ABS16(r, WINDOW_DESCRIPTOR_1_ADDR + 4u) = 3u;
    ABS16(r, WINDOW_DESCRIPTOR_1_ADDR + 6u) = 1u;
    ABS16(r, WINDOW_DESCRIPTOR_1_ADDR + 8u) = 2u;
    ABS16(r, WINDOW_DESCRIPTOR_2_ADDR + 0x0Au) = 0u;
    ABS16(r, WINDOW_DESCRIPTOR_2_ADDR + 0x0Cu) = 4u;
    ABS16(r, WINDOW_DESCRIPTOR_2_ADDR + 4u) = 1u;
    ABS16(r, WINDOW_DESCRIPTOR_2_ADDR + 6u) = 1u;
    ABS16(r, WINDOW_DESCRIPTOR_2_ADDR + 8u) = 2u;
    ABS16(r, WINDOW_DESCRIPTOR_3_ADDR + 0x0Au) = 3u;
    ABS16(r, WINDOW_DESCRIPTOR_3_ADDR + 0x0Cu) = 4u;
    ABS16(r, WINDOW_DESCRIPTOR_3_ADDR + 4u) = 3u;
    ABS16(r, WINDOW_DESCRIPTOR_3_ADDR + 6u) = 1u;
    ABS16(r, WINDOW_DESCRIPTOR_3_ADDR + 8u) = 2u;
    ABS16(r, WINDOW_DESCRIPTOR_7_ADDR + 0x16u) = 2u;
    ABS16(r, WINDOW_DESCRIPTOR_7_ADDR + 0x14u) = 1u;
    ABS16(r, WINDOW_DESCRIPTOR_7_ADDR + 0x1Cu) = 9u;
    ABS16(r, WINDOW_DESCRIPTOR_7_ADDR + 0x1Eu) = 3u;
    ABS16(r, WINDOW_DESCRIPTOR_7_ADDR + 0x20u) = 0x0018u;
    ABS16(r, WINDOW_DESCRIPTOR_7_ADDR + 0x24u) = 0u;
    ABS16(r, WINDOW_DESCRIPTOR_7_ADDR + 0x28u) = 0u;
    ABS16(r, WINDOW_DESCRIPTOR_7_ADDR + 0x26u) = 0x1924u;
    ABS16(r, WINDOW_DESCRIPTOR_7_ADDR + 0x2Au) = 1u;
    ABS16(r, WINDOW_DESCRIPTOR_0_ADDR + 0x16u) = 2u;
    ABS16(r, WINDOW_DESCRIPTOR_0_ADDR + 0x14u) = 5u;
    ABS16(r, WINDOW_DESCRIPTOR_0_ADDR + 0x1Cu) = 3u;
    ABS16(r, WINDOW_DESCRIPTOR_0_ADDR + 0x1Eu) = 0x0014u;
    ABS16(r, WINDOW_DESCRIPTOR_0_ADDR + 0x20u) = 0x00A0u;
    ABS16(r, WINDOW_DESCRIPTOR_0_ADDR + 0x24u) = 0u;
    ABS16(r, WINDOW_DESCRIPTOR_0_ADDR + 0x28u) = 0u;
    ABS16(r, WINDOW_DESCRIPTOR_0_ADDR + 0x26u) = 0x1924u;
    ABS16(r, WINDOW_DESCRIPTOR_0_ADDR + 0x2Au) = 1u;
    ABS16(r, WINDOW_DESCRIPTOR_1_ADDR + 0x16u) = 6u;
    ABS16(r, WINDOW_DESCRIPTOR_1_ADDR + 0x14u) = 5u;
    ABS16(r, WINDOW_DESCRIPTOR_1_ADDR + 0x1Cu) = 0x000Au;
    ABS16(r, WINDOW_DESCRIPTOR_1_ADDR + 0x1Eu) = 0x0014u;
    ABS16(r, WINDOW_DESCRIPTOR_1_ADDR + 0x20u) = 0x00A0u;
    ABS16(r, WINDOW_DESCRIPTOR_1_ADDR + 0x24u) = 0u;
    ABS16(r, WINDOW_DESCRIPTOR_1_ADDR + 0x28u) = 0u;
    ABS16(r, WINDOW_DESCRIPTOR_1_ADDR + 0x26u) = 0x1924u;
    ABS16(r, WINDOW_DESCRIPTOR_1_ADDR + 0x2Au) = 1u;
    ABS16(r, WINDOW_DESCRIPTOR_2_ADDR + 0x16u) = 0x0010u;
    ABS16(r, WINDOW_DESCRIPTOR_2_ADDR + 0x14u) = 5u;
    ABS16(r, WINDOW_DESCRIPTOR_2_ADDR + 0x1Cu) = 3u;
    ABS16(r, WINDOW_DESCRIPTOR_2_ADDR + 0x1Eu) = 0x0014u;
    ABS16(r, WINDOW_DESCRIPTOR_2_ADDR + 0x20u) = 0x00A0u;
    ABS16(r, WINDOW_DESCRIPTOR_2_ADDR + 0x24u) = 0u;
    ABS16(r, WINDOW_DESCRIPTOR_2_ADDR + 0x28u) = 0u;
    ABS16(r, WINDOW_DESCRIPTOR_2_ADDR + 0x26u) = 0x1924u;
    ABS16(r, WINDOW_DESCRIPTOR_2_ADDR + 0x2Au) = 1u;
    ABS16(r, WINDOW_DESCRIPTOR_3_ADDR + 0x16u) = 0x0014u;
    ABS16(r, WINDOW_DESCRIPTOR_3_ADDR + 0x14u) = 5u;
    ABS16(r, WINDOW_DESCRIPTOR_3_ADDR + 0x1Cu) = 0x000Au;
    ABS16(r, WINDOW_DESCRIPTOR_3_ADDR + 0x1Eu) = 0x0014u;
    ABS16(r, WINDOW_DESCRIPTOR_3_ADDR + 0x20u) = 0x00A0u;
    ABS16(r, WINDOW_DESCRIPTOR_3_ADDR + 0x24u) = 0u;
    ABS16(r, WINDOW_DESCRIPTOR_3_ADDR + 0x28u) = 0u;
    ABS16(r, WINDOW_DESCRIPTOR_3_ADDR + 0x26u) = 0x1924u;
    ABS16(r, WINDOW_DESCRIPTOR_3_ADDR + 0x2Au) = 1u;
    DP16(r, 0x02u) = 1u;
    DP16(r, 0x04u) = 4u;
    DP16(r, 0x06u) = 0x001Eu;
    DP16(r, 0x08u) = 0x0016u;
    r->a = 0x0016u;
    soe_nz16(r, r->a);
    soe_call_rtl(0x8CB647u, r);   /* window_box_frame_render */
    soe_call_rtl(0x8CAFD0u, r);   /* dialogue_window_vram_blit_fullscreen */
    r->y = 0x0499u;
    soe_nz16(r, r->y);
    soe_call_rtl(0x8CAC8Au, r);   /* window_open_setup */
    DP16(r, 0x22u) = 0xC21Fu;
    DP16(r, 0x24u) = 0x008Du;
    r->a = 0x008Du;
    soe_nz16(r, r->a);
    soe_call_rtl(0x8C9E03u, r);   /* dialogue_format_and_append_line */
    r->y = 0x034Du;
    soe_nz16(r, r->y);
    soe_call_rtl(0x8CAC8Au, r);   /* window_open_setup */
    r->y = 0x0379u;
    soe_nz16(r, r->y);
    soe_call_rtl(0x8CAC8Au, r);   /* window_open_setup */
    r->y = 0x03A5u;
    soe_nz16(r, r->y);
    soe_call_rtl(0x8CAC8Au, r);   /* window_open_setup */
    r->y = 0x03DDu;
    soe_nz16(r, r->y);
    soe_call_rtl(0x8CAC8Au, r);   /* window_open_setup */
    ABS16(r, WINDOW_DESCRIPTOR_0_ADDR + 0x12u) |= 0x0020u;
    ABS16(r, WINDOW_DESCRIPTOR_2_ADDR + 0x12u) |= 0x0020u;
    r->a = DP16(r, 0x00u);
    ABS16(r, SAVE_PROMPT_YES_NO_SELECTION_ADDR) = r->a;
    r->x = 0x0015u;
    soe_nz16(r, r->x);
    do {
        SOE_AT_LOOP(0xC1AD, r);
        r->a = RAM16(ING_QTY_WAX_ADDR + r->x) & 0x00FFu;
        if (r->a != 0) {
            SOE_AT(0xC1B6);
            saved_x = r->x;
            SOE_PUSH(0xC1B6, saved_x);
            DP16(r, 0x02u) = r->a;
            DP16(r, 0x04u) = 0u;
            DP16(r, 0x22u) = 0x2FF4u;
            DP16(r, 0x24u) = 0x007Eu;
            r->a = 0x007Eu;
            soe_nz16(r, r->a);
            soe_call_rtl(0x80B21Fu, r);   /* format_32bit_integer_to_decimal_ascii */
            LONG16(SOE_DPPTR(r, 0x22u) + r->y) = 0x0020u;
            r->y++;
            LONG16(SOE_DPPTR(r, 0x22u) + r->y) = 0x002Au;
            r->x = ABS16(r, SAVE_PROMPT_YES_NO_SELECTION_ADDR);
            SOE_LOAD(0xC1D4, r->x);
            r->a = ROM16(0x8DC22Bu + r->x);
            r->y = r->a;
            soe_nz16(r, r->y);
            soe_call_rtl(0x8C9E03u, r);   /* dialogue_format_and_append_line */
            r->a = 0x000Au;
            soe_nz16(r, r->a);
            soe_call_rtl(0x8CA3AFu, r);   /* dialogue_multiline_text_line_wrap_and_blit */
            ABS16(r, SAVE_PROMPT_YES_NO_SELECTION_ADDR)++;
            ABS16(r, SAVE_PROMPT_YES_NO_SELECTION_ADDR)++;
            r->x = (uint16_t)(saved_x << 1);
            SOE_LOAD(0xC1F0, r->x);
            SOE_AT(0xC1F4);
            DP16(r, 0x23u) = 0xC460u;
            DP16(r, 0x22u) = ROM16(0xC45FF3u + r->x);
            r->x = ABS16(r, SAVE_PROMPT_YES_NO_SELECTION_ADDR);
            SOE_LOAD(0xC1FC, r->x);
            r->a = ROM16(0x8DC22Bu + r->x);
            r->y = r->a;
            soe_nz16(r, r->y);
            soe_carry(r, (saved_x & 0x8000u) != 0);
            soe_call_rtl(0x8C9E03u, r);   /* dialogue_format_and_append_line */
            r->a = 0x000Au;
            soe_nz16(r, r->a);
            soe_call_rtl(0x8CA3AFu, r);   /* dialogue_multiline_text_line_wrap_and_blit */
            r->a = (ABS16(r, SAVE_PROMPT_YES_NO_SELECTION_ADDR) + 2u) & 7u;
            ABS16(r, SAVE_PROMPT_YES_NO_SELECTION_ADDR) = r->a;
            r->x = saved_x;
        }
        SOE_AT(0xC21B);
        r->x--;
        soe_nz16(r, r->x);
    } while ((int16_t)r->x >= 0);
    SOE_AT(0xC21E);
}
