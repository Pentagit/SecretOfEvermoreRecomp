/*
 * $8D:CF1A save_menu_slot_stats_formatter, RTL, 16-bit A, 16-bit X and Y.
 * In-game save menu slot summary card formatter.
 *
 * Formats the four save slot summary cards for the in-game save menu triggered by save points or script opcode 0x8C,
 * rendering metadata for existing save files.
 *
 * Drafted from the asm by tools/c-to-rom/draft.mts; the description is the knowledge entry's (likely).
 */
#include "soe.h"
#include "soe_ram.h"

void cgram_palette_dma_enqueue_or_immediate_bind(soe_regs r);   /* $80:85FA */

SOE_ENTRY_DB(save_menu_slot_stats_formatter, 0x8085FA, 0x8CB647, 0x8CAFD0, 0x8CAC8A, 0x8C9E03, 0x8CA3AF)

SOE_BIND(save_menu_slot_stats_formatter, 0x8DCF1A, RTL)
{
    SOE_AT(0xCF1A);
    ABS16(r, WINDOW_DESCRIPTOR_1_ADDR + 0x18u) = 0xA540u;
    ABS16(r, WINDOW_DESCRIPTOR_2_ADDR + 0x18u) = 0xAA80u;
    ABS16(r, WINDOW_DESCRIPTOR_3_ADDR + 0x18u) = 0xAFC0u;
    ABS16(r, WINDOW_DESCRIPTOR_4_ADDR + 0x18u) = 0xB500u;
    ABS16(r, WINDOW_DESCRIPTOR_1_ADDR + 0x1Au) = 0x0EA0u;
    ABS16(r, WINDOW_DESCRIPTOR_2_ADDR + 0x1Au) = 0x1140u;
    ABS16(r, WINDOW_DESCRIPTOR_3_ADDR + 0x1Au) = 0x13E0u;
    ABS16(r, WINDOW_DESCRIPTOR_4_ADDR + 0x1Au) = 0x1680u;
    DP16(r, 0x26u) = 0x1EE4u;
    DP16(r, 0x28u) = 0x00C4u;
    DP16(r, 0x2Eu) = 0u;
    r->a = 0u;
    r->x = 8u;
    soe_nz16(r, r->x);
    cgram_palette_dma_enqueue_or_immediate_bind(soe_pass(r));
    ABS16(r, WINDOW_DESCRIPTOR_0_ADDR + 0x0Au) = 0u;
    ABS16(r, WINDOW_DESCRIPTOR_0_ADDR + 0x0Cu) = 7u;
    ABS16(r, WINDOW_DESCRIPTOR_0_ADDR + 4u) = 4u;
    ABS16(r, WINDOW_DESCRIPTOR_0_ADDR + 6u) = 1u;
    ABS16(r, WINDOW_DESCRIPTOR_0_ADDR + 8u) = 0xFFFFu;
    ABS16(r, WINDOW_DESCRIPTOR_1_ADDR + 0x0Au) = 0u;
    ABS16(r, WINDOW_DESCRIPTOR_1_ADDR + 0x0Cu) = 0u;
    ABS16(r, WINDOW_DESCRIPTOR_1_ADDR + 4u) = 4u;
    ABS16(r, WINDOW_DESCRIPTOR_1_ADDR + 6u) = 1u;
    ABS16(r, WINDOW_DESCRIPTOR_1_ADDR + 8u) = 0xFFFFu;
    ABS16(r, WINDOW_DESCRIPTOR_2_ADDR + 0x0Au) = 0u;
    ABS16(r, WINDOW_DESCRIPTOR_2_ADDR + 0x0Cu) = 0u;
    ABS16(r, WINDOW_DESCRIPTOR_2_ADDR + 4u) = 4u;
    ABS16(r, WINDOW_DESCRIPTOR_2_ADDR + 6u) = 1u;
    ABS16(r, WINDOW_DESCRIPTOR_2_ADDR + 8u) = 0xFFFFu;
    ABS16(r, WINDOW_DESCRIPTOR_3_ADDR + 0x0Au) = 0u;
    ABS16(r, WINDOW_DESCRIPTOR_3_ADDR + 0x0Cu) = 0u;
    ABS16(r, WINDOW_DESCRIPTOR_3_ADDR + 4u) = 4u;
    ABS16(r, WINDOW_DESCRIPTOR_3_ADDR + 6u) = 1u;
    ABS16(r, WINDOW_DESCRIPTOR_3_ADDR + 8u) = 0xFFFFu;
    ABS16(r, WINDOW_DESCRIPTOR_4_ADDR + 0x0Au) = 0u;
    ABS16(r, WINDOW_DESCRIPTOR_4_ADDR + 0x0Cu) = 0u;
    ABS16(r, WINDOW_DESCRIPTOR_4_ADDR + 4u) = 4u;
    ABS16(r, WINDOW_DESCRIPTOR_4_ADDR + 6u) = 1u;
    ABS16(r, WINDOW_DESCRIPTOR_4_ADDR + 8u) = 0xFFFFu;
    ABS16(r, WINDOW_DESCRIPTOR_0_ADDR + 0x16u) = 2u;
    ABS16(r, WINDOW_DESCRIPTOR_0_ADDR + 0x14u) = 1u;
    ABS16(r, WINDOW_DESCRIPTOR_0_ADDR + 0x1Cu) = 0x000Eu;
    ABS16(r, WINDOW_DESCRIPTOR_0_ADDR + 0x1Eu) = 3u;
    ABS16(r, WINDOW_DESCRIPTOR_0_ADDR + 0x20u) = 0x0018u;
    ABS16(r, WINDOW_DESCRIPTOR_0_ADDR + 0x24u) = 0u;
    ABS16(r, WINDOW_DESCRIPTOR_0_ADDR + 0x28u) = 0u;
    ABS16(r, WINDOW_DESCRIPTOR_0_ADDR + 0x26u) = 0x1924u;
    ABS16(r, WINDOW_DESCRIPTOR_0_ADDR + 0x2Au) = 1u;
    ABS16(r, WINDOW_DESCRIPTOR_1_ADDR + 0x16u) = 2u;
    ABS16(r, WINDOW_DESCRIPTOR_1_ADDR + 0x14u) = 6u;
    ABS16(r, WINDOW_DESCRIPTOR_1_ADDR + 0x1Cu) = 0x001Cu;
    ABS16(r, WINDOW_DESCRIPTOR_1_ADDR + 0x1Eu) = 3u;
    ABS16(r, WINDOW_DESCRIPTOR_1_ADDR + 0x20u) = 0x0018u;
    ABS16(r, WINDOW_DESCRIPTOR_1_ADDR + 0x24u) = 0u;
    ABS16(r, WINDOW_DESCRIPTOR_1_ADDR + 0x28u) = 0u;
    ABS16(r, WINDOW_DESCRIPTOR_1_ADDR + 0x26u) = 0x1924u;
    ABS16(r, WINDOW_DESCRIPTOR_1_ADDR + 0x2Au) = 1u;
    ABS16(r, WINDOW_DESCRIPTOR_2_ADDR + 0x16u) = 2u;
    ABS16(r, WINDOW_DESCRIPTOR_2_ADDR + 0x14u) = 0x000Bu;
    ABS16(r, WINDOW_DESCRIPTOR_2_ADDR + 0x1Cu) = 0x001Cu;
    ABS16(r, WINDOW_DESCRIPTOR_2_ADDR + 0x1Eu) = 3u;
    ABS16(r, WINDOW_DESCRIPTOR_2_ADDR + 0x20u) = 0x0018u;
    ABS16(r, WINDOW_DESCRIPTOR_2_ADDR + 0x24u) = 0u;
    ABS16(r, WINDOW_DESCRIPTOR_2_ADDR + 0x28u) = 0u;
    ABS16(r, WINDOW_DESCRIPTOR_2_ADDR + 0x26u) = 0x1924u;
    ABS16(r, WINDOW_DESCRIPTOR_2_ADDR + 0x2Au) = 1u;
    ABS16(r, WINDOW_DESCRIPTOR_3_ADDR + 0x16u) = 2u;
    ABS16(r, WINDOW_DESCRIPTOR_3_ADDR + 0x14u) = 0x0010u;
    ABS16(r, WINDOW_DESCRIPTOR_3_ADDR + 0x1Cu) = 0x001Cu;
    ABS16(r, WINDOW_DESCRIPTOR_3_ADDR + 0x1Eu) = 3u;
    ABS16(r, WINDOW_DESCRIPTOR_3_ADDR + 0x20u) = 0x0018u;
    ABS16(r, WINDOW_DESCRIPTOR_3_ADDR + 0x24u) = 0u;
    ABS16(r, WINDOW_DESCRIPTOR_3_ADDR + 0x28u) = 0u;
    ABS16(r, WINDOW_DESCRIPTOR_3_ADDR + 0x26u) = 0x1924u;
    ABS16(r, WINDOW_DESCRIPTOR_3_ADDR + 0x2Au) = 1u;
    ABS16(r, WINDOW_DESCRIPTOR_4_ADDR + 0x16u) = 2u;
    ABS16(r, WINDOW_DESCRIPTOR_4_ADDR + 0x14u) = 0x0015u;
    ABS16(r, WINDOW_DESCRIPTOR_4_ADDR + 0x1Cu) = 0x001Cu;
    ABS16(r, WINDOW_DESCRIPTOR_4_ADDR + 0x1Eu) = 3u;
    ABS16(r, WINDOW_DESCRIPTOR_4_ADDR + 0x20u) = 0x0018u;
    ABS16(r, WINDOW_DESCRIPTOR_4_ADDR + 0x24u) = 0u;
    ABS16(r, WINDOW_DESCRIPTOR_4_ADDR + 0x28u) = 0u;
    ABS16(r, WINDOW_DESCRIPTOR_4_ADDR + 0x26u) = 0x1924u;
    ABS16(r, WINDOW_DESCRIPTOR_4_ADDR + 0x2Au) = 1u;
    DP16(r, 0x02u) = 1u;
    DP16(r, 0x04u) = 5u;
    DP16(r, 0x06u) = 0x001Eu;
    DP16(r, 0x08u) = 5u;
    r->a = 5u;
    soe_nz16(r, r->a);
    soe_call_rtl(0x8CB647u, r);   /* window_box_frame_render */
    DP16(r, 0x02u) = 1u;
    DP16(r, 0x04u) = 0x000Au;
    DP16(r, 0x06u) = 0x001Eu;
    DP16(r, 0x08u) = 5u;
    r->a = 5u;
    soe_nz16(r, r->a);
    soe_call_rtl(0x8CB647u, r);   /* window_box_frame_render */
    DP16(r, 0x02u) = 1u;
    DP16(r, 0x04u) = 0x000Fu;
    DP16(r, 0x06u) = 0x001Eu;
    DP16(r, 0x08u) = 5u;
    r->a = 5u;
    soe_nz16(r, r->a);
    soe_call_rtl(0x8CB647u, r);   /* window_box_frame_render */
    DP16(r, 0x02u) = 1u;
    DP16(r, 0x04u) = 0x0014u;
    DP16(r, 0x06u) = 0x001Eu;
    DP16(r, 0x08u) = 5u;
    r->a = 5u;
    soe_nz16(r, r->a);
    soe_call_rtl(0x8CB647u, r);   /* window_box_frame_render */
    soe_call_rtl(0x8CAFD0u, r);   /* dialogue_window_vram_blit_fullscreen */
    r->y = 0x034Du;
    soe_nz16(r, r->y);
    soe_call_rtl(0x8CAC8Au, r);   /* window_open_setup */
    DP16(r, 0x22u) = 0xD2F9u;
    DP16(r, 0x24u) = 0x008Du;
    r->a = 0x008Du;
    soe_nz16(r, r->a);
    soe_call_rtl(0x8C9E03u, r);   /* dialogue_format_and_append_line */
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
    ABS16(r, SAVE_MENU_SLOT_INDEX_ADDR) = 0u;
    ABS16(r, SAVE_MENU_SLOT_BITMASK_ADDR) = 1u;
    ABS16(r, SAVE_MENU_SRAM_PTR_ADDR) = 0x6002u;
    r->a = 0x6002u;
    soe_nz16(r, r->a);
    for (;;) {
        SOE_AT_LOOP(0xD1A8, r);
        r->a = ABS16(r, VALID_SAVE_SLOTS_MASK_ADDR);
        r->p = (uint8_t)((r->p & ~SOE_V) | ((ABS16(r, SAVE_MENU_SLOT_BITMASK_ADDR) & 0x4000u) != 0 ? SOE_V : 0));
        if ((r->a & ABS16(r, SAVE_MENU_SLOT_BITMASK_ADDR)) != 0) {
            SOE_AT(0xD1DB);
            DP16(r, 0x24u) = 0x0030u;
            r->x = ABS16(r, SAVE_MENU_SLOT_INDEX_ADDR);
            SOE_LOAD(0xD1E0, r->x);
            soe_carry(r, false);
            r->a = soe_adc16(r, ABS16(r, SAVE_MENU_SRAM_PTR_ADDR), 2u);
            DP16(r, 0x22u) = r->a;
            r->y = ROM16(0x8DD2DBu + r->x);
            soe_call_rtl(0x8C9E03u, r);   /* dialogue_format_and_append_line */
            ABSI16(r, DIRECT_PAGE_BLOCK_ADDR, r->y) = 0x0070u;
            DP16(r, 0x22u) = 0xD2E3u;
            DP16(r, 0x24u) = 0x008Du;
            r->a = 0x008Du;
            soe_nz16(r, r->a);
            soe_call_rtl(0x8C9E03u, r);   /* dialogue_format_and_append_line */
            r->x = ABS16(r, SAVE_MENU_SRAM_PTR_ADDR);
            SOE_LOAD(0xD209, r->x);
            DP16(r, 0x02u) = LONG16(0x30009Du + r->x);
            DP16(r, 0x04u) = 0u;
            DP16(r, 0x22u) = 0x2FF4u;
            DP16(r, 0x24u) = 0x007Eu;
            r->a = 0x007Eu;
            soe_nz16(r, r->a);
            soe_call_rtl(0x80B21Fu, r);   /* format_32bit_integer_to_decimal_ascii */
            r->x = ABS16(r, SAVE_MENU_SLOT_INDEX_ADDR);
            SOE_LOAD(0xD222, r->x);
            r->a = ROM16(0x8DD2DBu + r->x);
            r->y = r->a;
            soe_nz16(r, r->y);
            soe_call_rtl(0x8C9E03u, r);   /* dialogue_format_and_append_line */
            ABSI16(r, DIRECT_PAGE_BLOCK_ADDR, r->y) = 0x00A8u;
            DP16(r, 0x22u) = 0xD2E8u;
            DP16(r, 0x24u) = 0x008Du;
            r->a = 0x008Du;
            soe_nz16(r, r->a);
            soe_call_rtl(0x8C9E03u, r);   /* dialogue_format_and_append_line */
            r->x = ABS16(r, SAVE_MENU_SRAM_PTR_ADDR);
            SOE_LOAD(0xD242, r->x);
            DP16(r, 0x02u) = LONG16(0x30006Eu + r->x);
            DP16(r, 0x04u) = 0u;
            DP16(r, 0x22u) = 0x2FF4u;
            DP16(r, 0x24u) = 0x007Eu;
            r->a = 0x007Eu;
            soe_nz16(r, r->a);
            soe_call_rtl(0x80B21Fu, r);   /* format_32bit_integer_to_decimal_ascii */
            r->x = ABS16(r, SAVE_MENU_SLOT_INDEX_ADDR);
            SOE_LOAD(0xD25B, r->x);
            r->a = ROM16(0x8DD2DBu + r->x);
            r->y = r->a;
            soe_nz16(r, r->y);
            soe_call_rtl(0x8C9E03u, r);   /* dialogue_format_and_append_line */
            DP16(r, 0x24u) = 0x0030u;
            r->a = 0x000Au;
            soe_nz16(r, r->a);
            soe_call_rtl(0x8CA3AFu, r);   /* dialogue_multiline_text_line_wrap_and_blit */
            soe_carry(r, false);
            r->a = soe_adc16(r, ABS16(r, SAVE_MENU_SRAM_PTR_ADDR), 0x0026u);
            DP16(r, 0x22u) = r->a;
            soe_call_rtl(0x8C9E03u, r);   /* dialogue_format_and_append_line */
            ABSI16(r, DIRECT_PAGE_BLOCK_ADDR, r->y) = 0x0070u;
            DP16(r, 0x22u) = 0xD2EDu;
            DP16(r, 0x24u) = 0x008Du;
            r->a = 0x008Du;
            soe_nz16(r, r->a);
            soe_call_rtl(0x8C9E03u, r);   /* dialogue_format_and_append_line */
            r->x = ABS16(r, SAVE_MENU_SRAM_PTR_ADDR);
            SOE_LOAD(0xD294, r->x);
            DP16(r, 0x04u) = 0u;
            DP16(r, 0x02u) = LONG16(0x30009Au + r->x);
            DP16(r, 0x03u) = LONG16(0x30009Bu + r->x);
            DP16(r, 0x22u) = 0x2FF4u;
            DP16(r, 0x24u) = 0x007Eu;
            r->a = 0x007Eu;
            soe_nz16(r, r->a);
            soe_call_rtl(0x80B21Fu, r);   /* format_32bit_integer_to_decimal_ascii */
            r->x = ABS16(r, SAVE_MENU_SLOT_INDEX_ADDR);
            SOE_LOAD(0xD2B3, r->x);
            r->a = ROM16(0x8DD2DBu + r->x);
            r->y = r->a;
            soe_nz16(r, r->y);
            soe_call_rtl(0x8C9E03u, r);   /* dialogue_format_and_append_line */
        } else {
            SOE_AT(0xD1B0);
            r->x = ABS16(r, SAVE_MENU_SLOT_INDEX_ADDR);
            SOE_LOAD(0xD1B0, r->x);
            DP16(r, 0x22u) = 0xD2F3u;
            DP16(r, 0x24u) = 0x008Du;
            r->y = ROM16(0x8DD2DBu + r->x);
            r->a = 8u | ABSI16(r, 0x0012u, r->y);
            ABSI16(r, 0x0012u, r->y) = r->a;
            soe_nz16(r, r->a);
            soe_call_rtl(0x8C9E03u, r);   /* dialogue_format_and_append_line */
            ABSI16(r, 0x0012u, r->y) &= 0xFFF7u;
        }
        SOE_AT(0xD2BF);
        r->a = ABS16(r, SAVE_MENU_SRAM_PTR_ADDR);
        soe_cmp16(r, r->a, 0x6995u);
        if (r->a == 0x6995u) {
            SOE_AT(0xD2DA);
            return;
        }
        SOE_AT(0xD2C7);
        soe_carry(r, false);
        r->a = soe_adc16(r, r->a, 0x0331u);
        ABS16(r, SAVE_MENU_SRAM_PTR_ADDR) = r->a;
        ABS16(r, SAVE_MENU_SLOT_INDEX_ADDR)++;
        ABS16(r, SAVE_MENU_SLOT_INDEX_ADDR)++;
        soe_carry(r, (ABS16(r, SAVE_MENU_SLOT_BITMASK_ADDR) & 0x8000u) != 0);
        ABS16(r, SAVE_MENU_SLOT_BITMASK_ADDR) = (uint16_t)(ABS16(r, SAVE_MENU_SLOT_BITMASK_ADDR) << 1);
        soe_nz16(r, ABS16(r, SAVE_MENU_SLOT_BITMASK_ADDR));
    }
}
