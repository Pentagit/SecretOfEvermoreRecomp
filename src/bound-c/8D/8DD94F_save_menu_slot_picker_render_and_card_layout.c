/*
 * $8D:D94F save_menu_slot_picker_render_and_card_layout, RTL, 16-bit A, 16-bit X and Y.
 * Save menu slot picker cards and border layout renderer.
 *
 * Renders the interactive save slot selection cards, laying out the window boxes and text fields for each save slot
 * prior to user navigation.
 *
 * Drafted from the asm by tools/c-to-rom/draft.mts; the description is the knowledge entry's (likely).
 */
#include "soe.h"
#include "soe_ram.h"

void cgram_palette_dma_enqueue_or_immediate_bind(soe_regs r);   /* $80:85FA */

SOE_ENTRY_DB(save_menu_slot_picker_render_and_card_layout, 0x8085FA, 0x8CB647, 0x8CAFD0, 0x8CAC8A, 0x8C9E03, 0x8CA3AF)

SOE_BIND(save_menu_slot_picker_render_and_card_layout, 0x8DD94F, RTL)
{
    uint16_t saved_x;

    SOE_AT(0xD94F);
    ABS16(r, WINDOW_DESCRIPTOR_1_ADDR + 0x18u) = 0xA140u;
    ABS16(r, WINDOW_DESCRIPTOR_2_ADDR + 0x18u) = 0xA3C0u;
    ABS16(r, WINDOW_DESCRIPTOR_3_ADDR + 0x18u) = 0xA500u;
    ABS16(r, WINDOW_DESCRIPTOR_4_ADDR + 0x18u) = 0xA780u;
    ABS16(r, WINDOW_DESCRIPTOR_5_ADDR + 0x18u) = 0xAA80u;
    ABS16(r, WINDOW_DESCRIPTOR_6_ADDR + 0x18u) = 0xAC60u;
    ABS16(r, WINDOW_DESCRIPTOR_7_ADDR + 0x18u) = 0xAF60u;
    ABS16(r, WINDOW_DESCRIPTOR_8_ADDR + 0x18u) = 0xB140u;
    ABS16(r, WINDOW_DESCRIPTOR_1_ADDR + 0x1Au) = 0x0CA0u;
    ABS16(r, WINDOW_DESCRIPTOR_2_ADDR + 0x1Au) = 0x0DE0u;
    ABS16(r, WINDOW_DESCRIPTOR_3_ADDR + 0x1Au) = 0x0E80u;
    ABS16(r, WINDOW_DESCRIPTOR_4_ADDR + 0x1Au) = 0x0FC0u;
    ABS16(r, WINDOW_DESCRIPTOR_5_ADDR + 0x1Au) = 0x1140u;
    ABS16(r, WINDOW_DESCRIPTOR_6_ADDR + 0x1Au) = 0x1230u;
    ABS16(r, WINDOW_DESCRIPTOR_7_ADDR + 0x1Au) = 0x13E0u;
    ABS16(r, WINDOW_DESCRIPTOR_8_ADDR + 0x1Au) = 0x14D0u;
    DP16(r, 0x26u) = 0x1EE4u;
    DP16(r, 0x28u) = 0x00C4u;
    DP16(r, 0x2Eu) = 0u;
    r->a = 0u;
    r->x = 8u;
    soe_nz16(r, r->x);
    cgram_palette_dma_enqueue_or_immediate_bind(soe_pass(r));
    ABS16(r, WINDOW_DESCRIPTOR_6_ADDR + 0x0Au) = 0u;
    ABS16(r, WINDOW_DESCRIPTOR_6_ADDR + 0x0Cu) = 7u;
    ABS16(r, WINDOW_DESCRIPTOR_6_ADDR + 4u) = 4u;
    ABS16(r, WINDOW_DESCRIPTOR_6_ADDR + 6u) = 1u;
    ABS16(r, WINDOW_DESCRIPTOR_6_ADDR + 8u) = 1u;
    ABS16(r, WINDOW_DESCRIPTOR_0_ADDR + 0x0Au) = 0u;
    ABS16(r, WINDOW_DESCRIPTOR_0_ADDR + 0x0Cu) = 0u;
    ABS16(r, WINDOW_DESCRIPTOR_0_ADDR + 4u) = 3u;
    ABS16(r, WINDOW_DESCRIPTOR_0_ADDR + 6u) = 1u;
    ABS16(r, WINDOW_DESCRIPTOR_0_ADDR + 8u) = 0u;
    ABS16(r, WINDOW_DESCRIPTOR_1_ADDR + 0x0Au) = 0u;
    ABS16(r, WINDOW_DESCRIPTOR_1_ADDR + 0x0Cu) = 0u;
    ABS16(r, WINDOW_DESCRIPTOR_1_ADDR + 4u) = 3u;
    ABS16(r, WINDOW_DESCRIPTOR_1_ADDR + 6u) = 1u;
    ABS16(r, WINDOW_DESCRIPTOR_1_ADDR + 8u) = 0u;
    ABS16(r, WINDOW_DESCRIPTOR_2_ADDR + 0x0Au) = 0u;
    ABS16(r, WINDOW_DESCRIPTOR_2_ADDR + 0x0Cu) = 0u;
    ABS16(r, WINDOW_DESCRIPTOR_2_ADDR + 4u) = 3u;
    ABS16(r, WINDOW_DESCRIPTOR_2_ADDR + 6u) = 1u;
    ABS16(r, WINDOW_DESCRIPTOR_2_ADDR + 8u) = 0u;
    ABS16(r, WINDOW_DESCRIPTOR_3_ADDR + 0x0Au) = 0u;
    ABS16(r, WINDOW_DESCRIPTOR_3_ADDR + 0x0Cu) = 0u;
    ABS16(r, WINDOW_DESCRIPTOR_3_ADDR + 4u) = 3u;
    ABS16(r, WINDOW_DESCRIPTOR_3_ADDR + 6u) = 1u;
    ABS16(r, WINDOW_DESCRIPTOR_3_ADDR + 8u) = 0u;
    ABS16(r, WINDOW_DESCRIPTOR_4_ADDR + 0x0Au) = 0u;
    ABS16(r, WINDOW_DESCRIPTOR_4_ADDR + 0x0Cu) = 0u;
    ABS16(r, WINDOW_DESCRIPTOR_4_ADDR + 4u) = 3u;
    ABS16(r, WINDOW_DESCRIPTOR_4_ADDR + 6u) = 1u;
    ABS16(r, WINDOW_DESCRIPTOR_4_ADDR + 8u) = 0u;
    ABS16(r, WINDOW_DESCRIPTOR_5_ADDR + 0x0Au) = 0u;
    ABS16(r, WINDOW_DESCRIPTOR_5_ADDR + 0x0Cu) = 0u;
    ABS16(r, WINDOW_DESCRIPTOR_5_ADDR + 4u) = 3u;
    ABS16(r, WINDOW_DESCRIPTOR_5_ADDR + 6u) = 1u;
    ABS16(r, WINDOW_DESCRIPTOR_5_ADDR + 8u) = 8u;
    ABS16(r, WINDOW_DESCRIPTOR_7_ADDR + 0x0Au) = 0u;
    ABS16(r, WINDOW_DESCRIPTOR_7_ADDR + 0x0Cu) = 0u;
    ABS16(r, WINDOW_DESCRIPTOR_7_ADDR + 4u) = 3u;
    ABS16(r, WINDOW_DESCRIPTOR_7_ADDR + 6u) = 1u;
    ABS16(r, WINDOW_DESCRIPTOR_7_ADDR + 8u) = 8u;
    ABS16(r, WINDOW_DESCRIPTOR_8_ADDR + 0x0Au) = 0u;
    ABS16(r, WINDOW_DESCRIPTOR_8_ADDR + 0x0Cu) = 0u;
    ABS16(r, WINDOW_DESCRIPTOR_8_ADDR + 4u) = 3u;
    ABS16(r, WINDOW_DESCRIPTOR_8_ADDR + 6u) = 1u;
    ABS16(r, WINDOW_DESCRIPTOR_8_ADDR + 8u) = 8u;
    ABS16(r, WINDOW_DESCRIPTOR_6_ADDR + 0x16u) = 2u;
    ABS16(r, WINDOW_DESCRIPTOR_6_ADDR + 0x14u) = 1u;
    ABS16(r, WINDOW_DESCRIPTOR_6_ADDR + 0x1Cu) = 0x0012u;
    ABS16(r, WINDOW_DESCRIPTOR_6_ADDR + 0x1Eu) = 3u;
    ABS16(r, WINDOW_DESCRIPTOR_6_ADDR + 0x20u) = 0x0018u;
    ABS16(r, WINDOW_DESCRIPTOR_6_ADDR + 0x24u) = 0u;
    ABS16(r, WINDOW_DESCRIPTOR_6_ADDR + 0x28u) = 0u;
    ABS16(r, WINDOW_DESCRIPTOR_6_ADDR + 0x26u) = 0x1924u;
    ABS16(r, WINDOW_DESCRIPTOR_6_ADDR + 0x2Au) = 1u;
    ABS16(r, WINDOW_DESCRIPTOR_0_ADDR + 0x16u) = 5u;
    ABS16(r, WINDOW_DESCRIPTOR_0_ADDR + 0x14u) = 7u;
    ABS16(r, WINDOW_DESCRIPTOR_0_ADDR + 0x1Cu) = 4u;
    ABS16(r, WINDOW_DESCRIPTOR_0_ADDR + 0x1Eu) = 5u;
    ABS16(r, WINDOW_DESCRIPTOR_0_ADDR + 0x20u) = 0x0028u;
    ABS16(r, WINDOW_DESCRIPTOR_0_ADDR + 0x24u) = 0u;
    ABS16(r, WINDOW_DESCRIPTOR_0_ADDR + 0x28u) = 0u;
    ABS16(r, WINDOW_DESCRIPTOR_0_ADDR + 0x26u) = 0x1924u;
    ABS16(r, WINDOW_DESCRIPTOR_0_ADDR + 0x2Au) = 1u;
    ABS16(r, WINDOW_DESCRIPTOR_1_ADDR + 0x16u) = 9u;
    ABS16(r, WINDOW_DESCRIPTOR_1_ADDR + 0x14u) = 7u;
    ABS16(r, WINDOW_DESCRIPTOR_1_ADDR + 0x1Cu) = 8u;
    ABS16(r, WINDOW_DESCRIPTOR_1_ADDR + 0x1Eu) = 5u;
    ABS16(r, WINDOW_DESCRIPTOR_1_ADDR + 0x20u) = 0x0028u;
    ABS16(r, WINDOW_DESCRIPTOR_1_ADDR + 0x24u) = 0u;
    ABS16(r, WINDOW_DESCRIPTOR_1_ADDR + 0x28u) = 0u;
    ABS16(r, WINDOW_DESCRIPTOR_1_ADDR + 0x26u) = 0x1924u;
    ABS16(r, WINDOW_DESCRIPTOR_1_ADDR + 0x2Au) = 1u;
    ABS16(r, WINDOW_DESCRIPTOR_2_ADDR + 0x16u) = 5u;
    ABS16(r, WINDOW_DESCRIPTOR_2_ADDR + 0x14u) = 0x000Eu;
    ABS16(r, WINDOW_DESCRIPTOR_2_ADDR + 0x1Cu) = 4u;
    ABS16(r, WINDOW_DESCRIPTOR_2_ADDR + 0x1Eu) = 5u;
    ABS16(r, WINDOW_DESCRIPTOR_2_ADDR + 0x20u) = 0x0028u;
    ABS16(r, WINDOW_DESCRIPTOR_2_ADDR + 0x24u) = 0u;
    ABS16(r, WINDOW_DESCRIPTOR_2_ADDR + 0x28u) = 0u;
    ABS16(r, WINDOW_DESCRIPTOR_2_ADDR + 0x26u) = 0x1924u;
    ABS16(r, WINDOW_DESCRIPTOR_2_ADDR + 0x2Au) = 1u;
    ABS16(r, WINDOW_DESCRIPTOR_3_ADDR + 0x16u) = 9u;
    ABS16(r, WINDOW_DESCRIPTOR_3_ADDR + 0x14u) = 0x000Eu;
    ABS16(r, WINDOW_DESCRIPTOR_3_ADDR + 0x1Cu) = 8u;
    ABS16(r, WINDOW_DESCRIPTOR_3_ADDR + 0x1Eu) = 5u;
    ABS16(r, WINDOW_DESCRIPTOR_3_ADDR + 0x20u) = 0x0028u;
    ABS16(r, WINDOW_DESCRIPTOR_3_ADDR + 0x24u) = 0u;
    ABS16(r, WINDOW_DESCRIPTOR_3_ADDR + 0x28u) = 0u;
    ABS16(r, WINDOW_DESCRIPTOR_3_ADDR + 0x26u) = 0x1924u;
    ABS16(r, WINDOW_DESCRIPTOR_3_ADDR + 0x2Au) = 1u;
    ABS16(r, WINDOW_DESCRIPTOR_4_ADDR + 0x16u) = 9u;
    ABS16(r, WINDOW_DESCRIPTOR_4_ADDR + 0x14u) = 0x0013u;
    ABS16(r, WINDOW_DESCRIPTOR_4_ADDR + 0x1Cu) = 8u;
    ABS16(r, WINDOW_DESCRIPTOR_4_ADDR + 0x1Eu) = 6u;
    ABS16(r, WINDOW_DESCRIPTOR_4_ADDR + 0x20u) = 0x0030u;
    ABS16(r, WINDOW_DESCRIPTOR_4_ADDR + 0x24u) = 0u;
    ABS16(r, WINDOW_DESCRIPTOR_4_ADDR + 0x28u) = 0u;
    ABS16(r, WINDOW_DESCRIPTOR_4_ADDR + 0x26u) = 0x1924u;
    ABS16(r, WINDOW_DESCRIPTOR_4_ADDR + 0x2Au) = 1u;
    ABS16(r, WINDOW_DESCRIPTOR_5_ADDR + 0x16u) = 0x0018u;
    ABS16(r, WINDOW_DESCRIPTOR_5_ADDR + 0x14u) = 7u;
    ABS16(r, WINDOW_DESCRIPTOR_5_ADDR + 0x1Cu) = 5u;
    ABS16(r, WINDOW_DESCRIPTOR_5_ADDR + 0x1Eu) = 6u;
    ABS16(r, WINDOW_DESCRIPTOR_5_ADDR + 0x20u) = 0x0030u;
    ABS16(r, WINDOW_DESCRIPTOR_5_ADDR + 0x24u) = 0u;
    ABS16(r, WINDOW_DESCRIPTOR_5_ADDR + 0x28u) = 0u;
    ABS16(r, WINDOW_DESCRIPTOR_5_ADDR + 0x26u) = 0x1924u;
    ABS16(r, WINDOW_DESCRIPTOR_5_ADDR + 0x2Au) = 1u;
    ABS16(r, WINDOW_DESCRIPTOR_7_ADDR + 0x16u) = 2u;
    ABS16(r, WINDOW_DESCRIPTOR_7_ADDR + 0x14u) = 5u;
    ABS16(r, WINDOW_DESCRIPTOR_7_ADDR + 0x1Cu) = 0x000Fu;
    ABS16(r, WINDOW_DESCRIPTOR_7_ADDR + 0x1Eu) = 2u;
    ABS16(r, WINDOW_DESCRIPTOR_7_ADDR + 0x20u) = 0x0010u;
    ABS16(r, WINDOW_DESCRIPTOR_7_ADDR + 0x24u) = 0u;
    ABS16(r, WINDOW_DESCRIPTOR_7_ADDR + 0x28u) = 0u;
    ABS16(r, WINDOW_DESCRIPTOR_7_ADDR + 0x26u) = 0x1924u;
    ABS16(r, WINDOW_DESCRIPTOR_7_ADDR + 0x2Au) = 1u;
    ABS16(r, WINDOW_DESCRIPTOR_8_ADDR + 0x16u) = 2u;
    ABS16(r, WINDOW_DESCRIPTOR_8_ADDR + 0x14u) = 0x000Cu;
    ABS16(r, WINDOW_DESCRIPTOR_8_ADDR + 0x1Cu) = 0x000Fu;
    ABS16(r, WINDOW_DESCRIPTOR_8_ADDR + 0x1Eu) = 2u;
    ABS16(r, WINDOW_DESCRIPTOR_8_ADDR + 0x20u) = 0x0010u;
    ABS16(r, WINDOW_DESCRIPTOR_8_ADDR + 0x24u) = 0u;
    ABS16(r, WINDOW_DESCRIPTOR_8_ADDR + 0x28u) = 0u;
    ABS16(r, WINDOW_DESCRIPTOR_8_ADDR + 0x26u) = 0x1924u;
    ABS16(r, WINDOW_DESCRIPTOR_8_ADDR + 0x2Au) = 1u;
    DP16(r, 0x02u) = 1u;
    DP16(r, 0x04u) = 4u;
    DP16(r, 0x06u) = 0x0011u;
    DP16(r, 0x08u) = 0x0016u;
    r->a = 0x0016u;
    soe_nz16(r, r->a);
    soe_call_rtl(0x8CB647u, r);   /* window_box_frame_render */
    soe_call_rtl(0x8CAFD0u, r);   /* dialogue_window_vram_blit_fullscreen */
    r->y = 0x046Du;
    soe_nz16(r, r->y);
    soe_call_rtl(0x8CAC8Au, r);   /* window_open_setup */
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
    r->y = 0x0499u;
    soe_nz16(r, r->y);
    soe_call_rtl(0x8CAC8Au, r);   /* window_open_setup */
    r->y = 0x04C5u;
    soe_nz16(r, r->y);
    soe_call_rtl(0x8CAC8Au, r);   /* window_open_setup */
    ABS16(r, WINDOW_DESCRIPTOR_1_ADDR + 0x12u) |= 0x0020u;
    ABS16(r, WINDOW_DESCRIPTOR_3_ADDR + 0x12u) |= 0x0020u;
    ABS16(r, WINDOW_DESCRIPTOR_4_ADDR + 0x12u) |= 0x0020u;
    DP16(r, 0x22u) = 0xDF00u;
    DP16(r, 0x24u) = 0x008Du;
    r->a = 0x008Du;
    r->y = 0x0435u;
    soe_nz16(r, r->y);
    soe_call_rtl(0x8C9E03u, r);   /* dialogue_format_and_append_line */
    DP16(r, 0x22u) = 0xDEF3u;
    r->a = 0xDEF3u;
    r->y = 0x034Du;
    soe_nz16(r, r->y);
    soe_call_rtl(0x8C9E03u, r);   /* dialogue_format_and_append_line */
    DP16(r, 0x22u) = 0xDEF3u;
    r->a = 0xDEF3u;
    r->y = 0x03A5u;
    soe_nz16(r, r->y);
    soe_call_rtl(0x8C9E03u, r);   /* dialogue_format_and_append_line */
    r->x = ABS16(r, ACTIVE_SAVE_SLOT_ADDR);
    SOE_LOAD(0xDD4D, r->x);
    r->a = ROM16(0xC4599Au + r->x);
    saved_x = r->a;
    SOE_PUSH(0xDD55, saved_x);
    soe_carry(r, false);
    r->x = r->a;
    r->a = soe_adc16(r, r->a, 0x0026u);
    DP16(r, 0x22u) = r->a;
    DP16(r, 0x24u) = 0x0030u;
    r->a = 0x0030u;
    r->y = 0x0499u;
    soe_nz16(r, r->y);
    soe_call_rtl(0x8C9E03u, r);   /* dialogue_format_and_append_line */
    r->x = saved_x;
    SOE_LOAD(0xDD6A, r->x);
    DP16(r, 0x02u) = LONG16(0x30009Du + r->x);
    DP16(r, 0x04u) = 0u;
    DP16(r, 0x22u) = 0x2FF4u;
    DP16(r, 0x24u) = 0x007Eu;
    r->a = 0x007Eu;
    soe_nz16(r, r->a);
    soe_call_rtl(0x80B21Fu, r);   /* format_32bit_integer_to_decimal_ascii */
    r->y = 0x0379u;
    soe_nz16(r, r->y);
    soe_call_rtl(0x8C9E03u, r);   /* dialogue_format_and_append_line */
    r->a = 0x000Au;
    soe_nz16(r, r->a);
    soe_call_rtl(0x8CA3AFu, r);   /* dialogue_multiline_text_line_wrap_and_blit */
    r->x = saved_x;
    SOE_LOAD(0xDD91, r->x);
    DP16(r, 0x04u) = 0u;
    DP16(r, 0x03u) = LONG16(0x30009Bu + r->x);
    DP16(r, 0x02u) = LONG16(0x30009Au + r->x);
    DP16(r, 0x22u) = 0x2FF4u;
    r->a = 0x2FF4u;
    soe_nz16(r, r->a);
    soe_call_rtl(0x80B21Fu, r);   /* format_32bit_integer_to_decimal_ascii */
    r->y = 0x0379u;
    soe_nz16(r, r->y);
    soe_call_rtl(0x8C9E03u, r);   /* dialogue_format_and_append_line */
    r->a = 0x000Au;
    soe_nz16(r, r->a);
    soe_call_rtl(0x8CA3AFu, r);   /* dialogue_multiline_text_line_wrap_and_blit */
    r->x = saved_x;
    SOE_LOAD(0xDDB9, r->x);
    DP16(r, 0x02u) = LONG16(0x30006Eu + r->x);
    DP16(r, 0x04u) = 0u;
    DP16(r, 0x22u) = 0x2FF4u;
    r->a = 0x2FF4u;
    soe_nz16(r, r->a);
    soe_call_rtl(0x80B21Fu, r);   /* format_32bit_integer_to_decimal_ascii */
    r->y = 0x0379u;
    soe_nz16(r, r->y);
    soe_call_rtl(0x8C9E03u, r);   /* dialogue_format_and_append_line */
    soe_carry(r, false);
    r->a = soe_adc16(r, saved_x, 0x004Au);
    DP16(r, 0x22u) = r->a;
    DP16(r, 0x24u) = 0x0030u;
    r->a = 0x0030u;
    r->y = 0x04C5u;
    soe_nz16(r, r->y);
    soe_call_rtl(0x8C9E03u, r);   /* dialogue_format_and_append_line */
    r->x = saved_x;
    SOE_LOAD(0xDDE8, r->x);
    DP16(r, 0x02u) = LONG16(0x3000DEu + r->x);
    DP16(r, 0x04u) = 0u;
    DP16(r, 0x22u) = 0x2FF4u;
    DP16(r, 0x24u) = 0x007Eu;
    r->a = 0x007Eu;
    soe_nz16(r, r->a);
    soe_call_rtl(0x80B21Fu, r);   /* format_32bit_integer_to_decimal_ascii */
    r->y = 0x03DDu;
    soe_nz16(r, r->y);
    soe_call_rtl(0x8C9E03u, r);   /* dialogue_format_and_append_line */
    r->a = 0x000Au;
    soe_nz16(r, r->a);
    soe_call_rtl(0x8CA3AFu, r);   /* dialogue_multiline_text_line_wrap_and_blit */
    r->x = saved_x;
    SOE_LOAD(0xDE0F, r->x);
    DP16(r, 0x04u) = 0u;
    DP16(r, 0x02u) = LONG16(0x3000DBu + r->x);
    DP16(r, 0x03u) = LONG16(0x3000DCu + r->x);
    DP16(r, 0x22u) = 0x2FF4u;
    r->a = 0x2FF4u;
    soe_nz16(r, r->a);
    soe_call_rtl(0x80B21Fu, r);   /* format_32bit_integer_to_decimal_ascii */
    r->y = 0x03DDu;
    soe_nz16(r, r->y);
    soe_call_rtl(0x8C9E03u, r);   /* dialogue_format_and_append_line */
    r->a = 0x000Au;
    soe_nz16(r, r->a);
    soe_call_rtl(0x8CA3AFu, r);   /* dialogue_multiline_text_line_wrap_and_blit */
    r->x = saved_x;
    SOE_LOAD(0xDE37, r->x);
    DP16(r, 0x02u) = LONG16(0x3000AFu + r->x);
    DP16(r, 0x04u) = 0u;
    DP16(r, 0x22u) = 0x2FF4u;
    r->a = 0x2FF4u;
    soe_nz16(r, r->a);
    soe_call_rtl(0x80B21Fu, r);   /* format_32bit_integer_to_decimal_ascii */
    r->y = 0x03DDu;
    soe_nz16(r, r->y);
    soe_call_rtl(0x8C9E03u, r);   /* dialogue_format_and_append_line */
    r->x = saved_x;
    SOE_LOAD(0xDE52, r->x);
    DP16(r, 0x02u) = LONG16(0x3000FCu + r->x);
    DP16(r, 0x04u) = LONG16(0x3000FEu + r->x) & 0x00FFu;
    DP16(r, 0x22u) = 0x2FF4u;
    r->a = 0x2FF4u;
    soe_nz16(r, r->a);
    soe_call_rtl(0x80B21Fu, r);   /* format_32bit_integer_to_decimal_ascii */
    r->y = 0x0409u;
    soe_nz16(r, r->y);
    soe_call_rtl(0x8C9E03u, r);   /* dialogue_format_and_append_line */
    r->a = 0x000Au;
    soe_nz16(r, r->a);
    soe_call_rtl(0x8CA3AFu, r);   /* dialogue_multiline_text_line_wrap_and_blit */
    r->x = saved_x;
    SOE_LOAD(0xDE7B, r->x);
    DP16(r, 0x02u) = LONG16(0x3000FFu + r->x);
    DP16(r, 0x04u) = LONG16(0x300101u + r->x) & 0x00FFu;
    DP16(r, 0x22u) = 0x2FF4u;
    r->a = 0x2FF4u;
    soe_nz16(r, r->a);
    soe_call_rtl(0x80B21Fu, r);   /* format_32bit_integer_to_decimal_ascii */
    r->y = 0x0409u;
    soe_nz16(r, r->y);
    soe_call_rtl(0x8C9E03u, r);   /* dialogue_format_and_append_line */
    r->a = 0x000Au;
    soe_nz16(r, r->a);
    soe_call_rtl(0x8CA3AFu, r);   /* dialogue_multiline_text_line_wrap_and_blit */
    r->x = saved_x;
    SOE_LOAD(0xDEA4, r->x);
    DP16(r, 0x02u) = LONG16(0x300102u + r->x);
    DP16(r, 0x04u) = LONG16(0x300104u + r->x) & 0x00FFu;
    DP16(r, 0x22u) = 0x2FF4u;
    r->a = 0x2FF4u;
    soe_nz16(r, r->a);
    soe_call_rtl(0x80B21Fu, r);   /* format_32bit_integer_to_decimal_ascii */
    r->y = 0x0409u;
    soe_nz16(r, r->y);
    soe_call_rtl(0x8C9E03u, r);   /* dialogue_format_and_append_line */
    r->a = 0x000Au;
    soe_nz16(r, r->a);
    soe_call_rtl(0x8CA3AFu, r);   /* dialogue_multiline_text_line_wrap_and_blit */
    DP16(r, 0x02u) = LONG16(0x300105u + saved_x);
    DP16(r, 0x04u) = LONG16(0x300107u + saved_x) & 0x00FFu;
    DP16(r, 0x22u) = 0x2FF4u;
    r->a = 0x2FF4u;
    r->x = saved_x;
    soe_nz16(r, r->a);
    soe_call_rtl(0x80B21Fu, r);   /* format_32bit_integer_to_decimal_ascii */
    r->y = 0x0409u;
    soe_nz16(r, r->y);
    soe_call_rtl(0x8C9E03u, r);   /* dialogue_format_and_append_line */
    r->a = 0x000Au;
    soe_nz16(r, r->a);
    soe_call_rtl(0x8CA3AFu, r);   /* dialogue_multiline_text_line_wrap_and_blit */
}
