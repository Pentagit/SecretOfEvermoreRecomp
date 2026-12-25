/*
 * $8D:C321 options_menu_controller_mapping_card_render, RTL, 16-bit A, 16-bit X and Y.
 * Options menu controller button mapping card render.
 *
 * Renders the SNES controller visual layout card within the options screen, displaying assigned action functions for A,
 * B, X, Y, L, and R buttons.
 *
 * Drafted from the asm by tools/c-to-rom/draft.mts; the description is the knowledge entry's (likely).
 */
#include "soe.h"
#include "soe_ram.h"

void cgram_palette_dma_enqueue_or_immediate_bind(soe_regs r);   /* $80:85FA */

SOE_ENTRY_DB(options_menu_controller_mapping_card_render, 0x8085FA, 0x8CB647, 0x8CAFD0, 0x8CAC8A, 0x8C9E03)

SOE_BIND(options_menu_controller_mapping_card_render, 0x8DC321, RTL)
{
    uint16_t saved_y;

    SOE_AT(0xC321);
    ABS16(r, WINDOW_DESCRIPTOR_1_ADDR + 0x18u) = 0xA300u;
    ABS16(r, WINDOW_DESCRIPTOR_2_ADDR + 0x18u) = 0xAF00u;
    ABS16(r, WINDOW_DESCRIPTOR_3_ADDR + 0x18u) = 0xB200u;
    ABS16(r, WINDOW_DESCRIPTOR_4_ADDR + 0x18u) = 0xB400u;
    ABS16(r, WINDOW_DESCRIPTOR_5_ADDR + 0x18u) = 0xB600u;
    ABS16(r, WINDOW_DESCRIPTOR_6_ADDR + 0x18u) = 0xB800u;
    ABS16(r, WINDOW_DESCRIPTOR_1_ADDR + 0x1Au) = 0x0D80u;
    ABS16(r, WINDOW_DESCRIPTOR_2_ADDR + 0x1Au) = 0x1380u;
    ABS16(r, WINDOW_DESCRIPTOR_3_ADDR + 0x1Au) = 0x1500u;
    ABS16(r, WINDOW_DESCRIPTOR_4_ADDR + 0x1Au) = 0x1600u;
    ABS16(r, WINDOW_DESCRIPTOR_5_ADDR + 0x1Au) = 0x1700u;
    ABS16(r, WINDOW_DESCRIPTOR_6_ADDR + 0x1Au) = 0x1800u;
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
    ABS16(r, WINDOW_DESCRIPTOR_0_ADDR + 0x0Cu) = 0u;
    ABS16(r, WINDOW_DESCRIPTOR_0_ADDR + 4u) = 1u;
    ABS16(r, WINDOW_DESCRIPTOR_0_ADDR + 6u) = 1u;
    ABS16(r, WINDOW_DESCRIPTOR_0_ADDR + 8u) = 2u;
    ABS16(r, WINDOW_DESCRIPTOR_1_ADDR + 0x0Au) = 0u;
    ABS16(r, WINDOW_DESCRIPTOR_1_ADDR + 0x0Cu) = 0u;
    ABS16(r, WINDOW_DESCRIPTOR_1_ADDR + 4u) = 3u;
    ABS16(r, WINDOW_DESCRIPTOR_1_ADDR + 6u) = 1u;
    ABS16(r, WINDOW_DESCRIPTOR_1_ADDR + 8u) = 2u;
    ABS16(r, WINDOW_DESCRIPTOR_2_ADDR + 0x0Au) = 0u;
    ABS16(r, WINDOW_DESCRIPTOR_2_ADDR + 0x0Cu) = 0u;
    ABS16(r, WINDOW_DESCRIPTOR_2_ADDR + 4u) = 1u;
    ABS16(r, WINDOW_DESCRIPTOR_2_ADDR + 6u) = 1u;
    ABS16(r, WINDOW_DESCRIPTOR_2_ADDR + 8u) = 2u;
    ABS16(r, WINDOW_DESCRIPTOR_3_ADDR + 0x0Au) = 0u;
    ABS16(r, WINDOW_DESCRIPTOR_3_ADDR + 0x0Cu) = 0u;
    ABS16(r, WINDOW_DESCRIPTOR_3_ADDR + 4u) = 1u;
    ABS16(r, WINDOW_DESCRIPTOR_3_ADDR + 6u) = 1u;
    ABS16(r, WINDOW_DESCRIPTOR_3_ADDR + 8u) = 2u;
    ABS16(r, WINDOW_DESCRIPTOR_4_ADDR + 0x0Au) = 0u;
    ABS16(r, WINDOW_DESCRIPTOR_4_ADDR + 0x0Cu) = 0u;
    ABS16(r, WINDOW_DESCRIPTOR_4_ADDR + 4u) = 1u;
    ABS16(r, WINDOW_DESCRIPTOR_4_ADDR + 6u) = 1u;
    ABS16(r, WINDOW_DESCRIPTOR_4_ADDR + 8u) = 2u;
    ABS16(r, WINDOW_DESCRIPTOR_5_ADDR + 0x0Au) = 0u;
    ABS16(r, WINDOW_DESCRIPTOR_5_ADDR + 0x0Cu) = 0u;
    ABS16(r, WINDOW_DESCRIPTOR_5_ADDR + 4u) = 1u;
    ABS16(r, WINDOW_DESCRIPTOR_5_ADDR + 6u) = 1u;
    ABS16(r, WINDOW_DESCRIPTOR_5_ADDR + 8u) = 2u;
    ABS16(r, WINDOW_DESCRIPTOR_6_ADDR + 0x0Au) = 0u;
    ABS16(r, WINDOW_DESCRIPTOR_6_ADDR + 0x0Cu) = 0u;
    ABS16(r, WINDOW_DESCRIPTOR_6_ADDR + 4u) = 4u;
    ABS16(r, WINDOW_DESCRIPTOR_6_ADDR + 6u) = 1u;
    ABS16(r, WINDOW_DESCRIPTOR_6_ADDR + 8u) = 0u;
    DP16(r, 0x02u) = 1u;
    DP16(r, 0x04u) = 4u;
    DP16(r, 0x06u) = 0x001Eu;
    DP16(r, 0x08u) = 0x0012u;
    r->a = 0x0012u;
    soe_nz16(r, r->a);
    soe_call_rtl(0x8CB647u, r);   /* window_box_frame_render */
    DP16(r, 0x02u) = 1u;
    DP16(r, 0x04u) = 0x0016u;
    DP16(r, 0x06u) = 0x001Eu;
    DP16(r, 0x08u) = 5u;
    r->a = 5u;
    soe_nz16(r, r->a);
    soe_call_rtl(0x8CB647u, r);   /* window_box_frame_render */
    soe_call_rtl(0x8CAFD0u, r);   /* dialogue_window_vram_blit_fullscreen */
    ABS16(r, WINDOW_DESCRIPTOR_7_ADDR + 0x16u) = 2u;
    ABS16(r, WINDOW_DESCRIPTOR_7_ADDR + 0x14u) = 1u;
    ABS16(r, WINDOW_DESCRIPTOR_7_ADDR + 0x1Cu) = 0x000Fu;
    ABS16(r, WINDOW_DESCRIPTOR_7_ADDR + 0x1Eu) = 3u;
    ABS16(r, WINDOW_DESCRIPTOR_7_ADDR + 0x20u) = 0x0018u;
    ABS16(r, WINDOW_DESCRIPTOR_7_ADDR + 0x24u) = 0u;
    ABS16(r, WINDOW_DESCRIPTOR_7_ADDR + 0x28u) = 0u;
    ABS16(r, WINDOW_DESCRIPTOR_7_ADDR + 0x26u) = 0x1924u;
    ABS16(r, WINDOW_DESCRIPTOR_7_ADDR + 0x2Au) = 1u;
    ABS16(r, WINDOW_DESCRIPTOR_0_ADDR + 0x16u) = 2u;
    ABS16(r, WINDOW_DESCRIPTOR_0_ADDR + 0x14u) = 5u;
    ABS16(r, WINDOW_DESCRIPTOR_0_ADDR + 0x1Cu) = 3u;
    ABS16(r, WINDOW_DESCRIPTOR_0_ADDR + 0x1Eu) = 0x0010u;
    ABS16(r, WINDOW_DESCRIPTOR_0_ADDR + 0x20u) = 0x0080u;
    ABS16(r, WINDOW_DESCRIPTOR_0_ADDR + 0x24u) = 0u;
    ABS16(r, WINDOW_DESCRIPTOR_0_ADDR + 0x28u) = 0u;
    ABS16(r, WINDOW_DESCRIPTOR_0_ADDR + 0x26u) = 0x1924u;
    ABS16(r, WINDOW_DESCRIPTOR_0_ADDR + 0x2Au) = 1u;
    ABS16(r, WINDOW_DESCRIPTOR_1_ADDR + 0x16u) = 5u;
    ABS16(r, WINDOW_DESCRIPTOR_1_ADDR + 0x14u) = 5u;
    ABS16(r, WINDOW_DESCRIPTOR_1_ADDR + 0x1Cu) = 0x000Cu;
    ABS16(r, WINDOW_DESCRIPTOR_1_ADDR + 0x1Eu) = 0x0010u;
    ABS16(r, WINDOW_DESCRIPTOR_1_ADDR + 0x20u) = 0x0080u;
    ABS16(r, WINDOW_DESCRIPTOR_1_ADDR + 0x24u) = 0u;
    ABS16(r, WINDOW_DESCRIPTOR_1_ADDR + 0x28u) = 0u;
    ABS16(r, WINDOW_DESCRIPTOR_1_ADDR + 0x26u) = 0x1924u;
    ABS16(r, WINDOW_DESCRIPTOR_1_ADDR + 0x2Au) = 1u;
    ABS16(r, WINDOW_DESCRIPTOR_2_ADDR + 0x16u) = 0x0011u;
    ABS16(r, WINDOW_DESCRIPTOR_2_ADDR + 0x14u) = 5u;
    ABS16(r, WINDOW_DESCRIPTOR_2_ADDR + 0x1Cu) = 3u;
    ABS16(r, WINDOW_DESCRIPTOR_2_ADDR + 0x1Eu) = 0x0010u;
    ABS16(r, WINDOW_DESCRIPTOR_2_ADDR + 0x20u) = 0x0080u;
    ABS16(r, WINDOW_DESCRIPTOR_2_ADDR + 0x24u) = 0u;
    ABS16(r, WINDOW_DESCRIPTOR_2_ADDR + 0x28u) = 0u;
    ABS16(r, WINDOW_DESCRIPTOR_2_ADDR + 0x26u) = 0x1924u;
    ABS16(r, WINDOW_DESCRIPTOR_2_ADDR + 0x2Au) = 1u;
    ABS16(r, WINDOW_DESCRIPTOR_3_ADDR + 0x16u) = 0x0014u;
    ABS16(r, WINDOW_DESCRIPTOR_3_ADDR + 0x14u) = 5u;
    ABS16(r, WINDOW_DESCRIPTOR_3_ADDR + 0x1Cu) = 2u;
    ABS16(r, WINDOW_DESCRIPTOR_3_ADDR + 0x1Eu) = 0x0010u;
    ABS16(r, WINDOW_DESCRIPTOR_3_ADDR + 0x20u) = 0x0080u;
    ABS16(r, WINDOW_DESCRIPTOR_3_ADDR + 0x24u) = 0u;
    ABS16(r, WINDOW_DESCRIPTOR_3_ADDR + 0x28u) = 0u;
    ABS16(r, WINDOW_DESCRIPTOR_3_ADDR + 0x26u) = 0x1924u;
    ABS16(r, WINDOW_DESCRIPTOR_3_ADDR + 0x2Au) = 1u;
    ABS16(r, WINDOW_DESCRIPTOR_4_ADDR + 0x16u) = 0x0016u;
    ABS16(r, WINDOW_DESCRIPTOR_4_ADDR + 0x14u) = 5u;
    ABS16(r, WINDOW_DESCRIPTOR_4_ADDR + 0x1Cu) = 2u;
    ABS16(r, WINDOW_DESCRIPTOR_4_ADDR + 0x1Eu) = 0x0010u;
    ABS16(r, WINDOW_DESCRIPTOR_4_ADDR + 0x20u) = 0x0080u;
    ABS16(r, WINDOW_DESCRIPTOR_4_ADDR + 0x24u) = 0u;
    ABS16(r, WINDOW_DESCRIPTOR_4_ADDR + 0x28u) = 0u;
    ABS16(r, WINDOW_DESCRIPTOR_4_ADDR + 0x26u) = 0x1924u;
    ABS16(r, WINDOW_DESCRIPTOR_4_ADDR + 0x2Au) = 1u;
    ABS16(r, WINDOW_DESCRIPTOR_5_ADDR + 0x16u) = 0x001Au;
    ABS16(r, WINDOW_DESCRIPTOR_5_ADDR + 0x14u) = 5u;
    ABS16(r, WINDOW_DESCRIPTOR_5_ADDR + 0x1Cu) = 2u;
    ABS16(r, WINDOW_DESCRIPTOR_5_ADDR + 0x1Eu) = 0x0010u;
    ABS16(r, WINDOW_DESCRIPTOR_5_ADDR + 0x20u) = 0x0080u;
    ABS16(r, WINDOW_DESCRIPTOR_5_ADDR + 0x24u) = 0u;
    ABS16(r, WINDOW_DESCRIPTOR_5_ADDR + 0x28u) = 0u;
    ABS16(r, WINDOW_DESCRIPTOR_5_ADDR + 0x26u) = 0x1924u;
    ABS16(r, WINDOW_DESCRIPTOR_5_ADDR + 0x2Au) = 1u;
    ABS16(r, WINDOW_DESCRIPTOR_6_ADDR + 0x16u) = 2u;
    ABS16(r, WINDOW_DESCRIPTOR_6_ADDR + 0x14u) = 0x0017u;
    ABS16(r, WINDOW_DESCRIPTOR_6_ADDR + 0x1Cu) = 0x001Cu;
    ABS16(r, WINDOW_DESCRIPTOR_6_ADDR + 0x1Eu) = 3u;
    ABS16(r, WINDOW_DESCRIPTOR_6_ADDR + 0x20u) = 0x0018u;
    ABS16(r, WINDOW_DESCRIPTOR_6_ADDR + 0x24u) = 0u;
    ABS16(r, WINDOW_DESCRIPTOR_6_ADDR + 0x28u) = 0u;
    ABS16(r, WINDOW_DESCRIPTOR_6_ADDR + 0x26u) = 0x1924u;
    ABS16(r, WINDOW_DESCRIPTOR_6_ADDR + 0x2Au) = 1u;
    r->a = 1u;
    r->y = 0x0499u;
    soe_nz16(r, r->y);
    soe_call_rtl(0x8CAC8Au, r);   /* window_open_setup */
    DP16(r, 0x22u) = 0xC6CEu;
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
    r->y = 0x0409u;
    soe_nz16(r, r->y);
    soe_call_rtl(0x8CAC8Au, r);   /* window_open_setup */
    r->y = 0x0435u;
    soe_nz16(r, r->y);
    soe_call_rtl(0x8CAC8Au, r);   /* window_open_setup */
    r->y = 0x046Du;
    soe_nz16(r, r->y);
    soe_call_rtl(0x8CAC8Au, r);   /* window_open_setup */
    DP16(r, 0x22u) = 0xC6DFu;
    DP16(r, 0x24u) = 0x008Du;
    r->a = 0x008Du;
    soe_nz16(r, r->a);
    soe_call_rtl(0x8C9E03u, r);   /* dialogue_format_and_append_line */
    ABS16(r, WINDOW_DESCRIPTOR_0_ADDR + 0x12u) |= 0x0020u;
    ABS16(r, WINDOW_DESCRIPTOR_2_ADDR + 0x12u) |= 0x0020u;
    ABS16(r, WINDOW_DESCRIPTOR_4_ADDR + 0x12u) |= 0x0020u;
    ABS16(r, WINDOW_DESCRIPTOR_5_ADDR + 0x12u) |= 0x0020u;
    r->a = 0x0020u;
    r->y = 8u;
    soe_nz16(r, r->y);
    do {
        SOE_AT_LOOP(0xC6B9, r);
        r->a = ABSI16(r, RING_EQUIPPED_ALCH_0_ADDR, r->y) & 0x00FFu;
        soe_cmp16(r, r->a, 0x00FFu);
        if (r->a != 0x00FFu) {
            SOE_AT(0xC6C4);
            saved_y = r->y;
            SOE_PUSH(0xC6C4, saved_y);
            r->x = r->a;
            soe_nz16(r, r->x);
            soe_call_rts(0x8DC70Du, r);   /* status_menu_alchemy_formula_level_and_cast_count_formatter */
            r->y = saved_y;
        }
        SOE_AT(0xC6CA);
        r->y--;
        soe_nz16(r, r->y);
    } while ((int16_t)r->y >= 0);
    SOE_AT(0xC6CD);
}
