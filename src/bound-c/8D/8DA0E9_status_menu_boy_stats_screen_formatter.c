/*
 * $8D:A0E9 status_menu_boy_stats_screen_formatter, RTL, 16-bit A, 16-bit X and Y.
 * Boy full-screen status and equipment stats formatter.
 *
 * Renders the complete full-screen character status card for the Boy protagonist, displaying current HP, attack,
 * defense, weapon skill charge levels, and the player balances for all four game eras.
 *
 * Drafted from the asm by tools/c-to-rom/draft.mts; the description is the knowledge entry's (likely).
 */
#include "soe.h"
#include "soe_ram.h"

void string_length_count_null_terminated_bind(soe_regs r);   /* $80:B15A */

SOE_ENTRY_DB(status_menu_boy_stats_screen_formatter, 0x8CAFEB, 0x8CB647, 0x8CAFD0, 0x8CAC8A, 0x8C9E03, 0x80B15A, 0x8CA3AF)

SOE_BIND(status_menu_boy_stats_screen_formatter, 0x8DA0E9, RTL)
{
    SOE_AT(0xA0E9);
    ABS16(r, WINDOW_DESCRIPTOR_7_ADDR + 0x0Au) = 0u;
    ABS16(r, WINDOW_DESCRIPTOR_7_ADDR + 0x0Cu) = 7u;
    ABS16(r, WINDOW_DESCRIPTOR_7_ADDR + 4u) = 4u;
    ABS16(r, WINDOW_DESCRIPTOR_7_ADDR + 6u) = 1u;
    ABS16(r, WINDOW_DESCRIPTOR_7_ADDR + 8u) = 1u;
    ABS16(r, WINDOW_DESCRIPTOR_0_ADDR + 0x0Au) = 0u;
    ABS16(r, WINDOW_DESCRIPTOR_0_ADDR + 0x0Cu) = 0u;
    ABS16(r, WINDOW_DESCRIPTOR_0_ADDR + 4u) = 4u;
    ABS16(r, WINDOW_DESCRIPTOR_0_ADDR + 6u) = 1u;
    ABS16(r, WINDOW_DESCRIPTOR_0_ADDR + 8u) = 0xFFFEu;
    ABS16(r, WINDOW_DESCRIPTOR_2_ADDR + 0x0Au) = 0u;
    ABS16(r, WINDOW_DESCRIPTOR_2_ADDR + 0x0Cu) = 3u;
    ABS16(r, WINDOW_DESCRIPTOR_2_ADDR + 4u) = 4u;
    ABS16(r, WINDOW_DESCRIPTOR_2_ADDR + 6u) = 1u;
    ABS16(r, WINDOW_DESCRIPTOR_2_ADDR + 8u) = 4u;
    ABS16(r, WINDOW_DESCRIPTOR_4_ADDR + 0x0Au) = 0u;
    ABS16(r, WINDOW_DESCRIPTOR_4_ADDR + 0x0Cu) = 0u;
    ABS16(r, WINDOW_DESCRIPTOR_4_ADDR + 4u) = 4u;
    ABS16(r, WINDOW_DESCRIPTOR_4_ADDR + 6u) = 1u;
    ABS16(r, WINDOW_DESCRIPTOR_4_ADDR + 8u) = 0xFFFEu;
    r->a = 0xFFFEu;
    soe_nz16(r, r->a);
    soe_call_rtl(0x8CAFEBu, r);   /* dialogue_window_arrow_cursor_draw */
    DP16(r, 0x02u) = 1u;
    DP16(r, 0x04u) = 4u;
    DP16(r, 0x06u) = 0x001Eu;
    DP16(r, 0x08u) = 0x0016u;
    r->a = 0x0016u;
    soe_nz16(r, r->a);
    soe_call_rtl(0x8CB647u, r);   /* window_box_frame_render */
    soe_call_rtl(0x8CAFD0u, r);   /* dialogue_window_vram_blit_fullscreen */
    ABS16(r, WINDOW_DESCRIPTOR_7_ADDR + 0x16u) = 2u;
    ABS16(r, WINDOW_DESCRIPTOR_7_ADDR + 0x14u) = 1u;
    ABS16(r, WINDOW_DESCRIPTOR_7_ADDR + 0x1Cu) = 0x0014u;
    ABS16(r, WINDOW_DESCRIPTOR_7_ADDR + 0x1Eu) = 3u;
    ABS16(r, WINDOW_DESCRIPTOR_7_ADDR + 0x20u) = 0x0018u;
    ABS16(r, WINDOW_DESCRIPTOR_7_ADDR + 0x24u) = 0u;
    ABS16(r, WINDOW_DESCRIPTOR_7_ADDR + 0x28u) = 0u;
    ABS16(r, WINDOW_DESCRIPTOR_7_ADDR + 0x26u) = 0x1924u;
    ABS16(r, WINDOW_DESCRIPTOR_7_ADDR + 0x2Au) = 1u;
    r->a = 1u;
    r->y = 0x0499u;
    soe_nz16(r, r->y);
    soe_call_rtl(0x8CAC8Au, r);   /* window_open_setup */
    ABS16(r, WINDOW_DESCRIPTOR_0_ADDR + 0x16u) = 2u;
    ABS16(r, WINDOW_DESCRIPTOR_0_ADDR + 0x14u) = 5u;
    ABS16(r, WINDOW_DESCRIPTOR_0_ADDR + 0x1Cu) = 0x000Cu;
    ABS16(r, WINDOW_DESCRIPTOR_0_ADDR + 0x1Eu) = 0x000Du;
    ABS16(r, WINDOW_DESCRIPTOR_0_ADDR + 0x20u) = 0x0068u;
    ABS16(r, WINDOW_DESCRIPTOR_0_ADDR + 0x24u) = 0u;
    ABS16(r, WINDOW_DESCRIPTOR_0_ADDR + 0x28u) = 0u;
    ABS16(r, WINDOW_DESCRIPTOR_0_ADDR + 0x26u) = 0x1924u;
    ABS16(r, WINDOW_DESCRIPTOR_0_ADDR + 0x2Au) = 1u;
    r->a = 1u;
    r->y = 0x034Du;
    soe_nz16(r, r->y);
    soe_call_rtl(0x8CAC8Au, r);   /* window_open_setup */
    ABS16(r, WINDOW_DESCRIPTOR_2_ADDR + 0x16u) = 0x0012u;
    ABS16(r, WINDOW_DESCRIPTOR_2_ADDR + 0x14u) = 5u;
    ABS16(r, WINDOW_DESCRIPTOR_2_ADDR + 0x1Cu) = 0x000Cu;
    ABS16(r, WINDOW_DESCRIPTOR_2_ADDR + 0x1Eu) = 9u;
    ABS16(r, WINDOW_DESCRIPTOR_2_ADDR + 0x20u) = 0x0048u;
    ABS16(r, WINDOW_DESCRIPTOR_2_ADDR + 0x24u) = 0u;
    ABS16(r, WINDOW_DESCRIPTOR_2_ADDR + 0x28u) = 0u;
    ABS16(r, WINDOW_DESCRIPTOR_2_ADDR + 0x26u) = 0x1924u;
    ABS16(r, WINDOW_DESCRIPTOR_2_ADDR + 0x2Au) = 1u;
    r->a = 1u;
    r->y = 0x03A5u;
    soe_nz16(r, r->y);
    soe_call_rtl(0x8CAC8Au, r);   /* window_open_setup */
    ABS16(r, WINDOW_DESCRIPTOR_4_ADDR + 0x16u) = 2u;
    ABS16(r, WINDOW_DESCRIPTOR_4_ADDR + 0x14u) = 0x0012u;
    ABS16(r, WINDOW_DESCRIPTOR_4_ADDR + 0x1Cu) = 0x000Cu;
    ABS16(r, WINDOW_DESCRIPTOR_4_ADDR + 0x1Eu) = 7u;
    ABS16(r, WINDOW_DESCRIPTOR_4_ADDR + 0x20u) = 0x0038u;
    ABS16(r, WINDOW_DESCRIPTOR_4_ADDR + 0x24u) = 0u;
    ABS16(r, WINDOW_DESCRIPTOR_4_ADDR + 0x28u) = 0u;
    ABS16(r, WINDOW_DESCRIPTOR_4_ADDR + 0x26u) = 0x1924u;
    ABS16(r, WINDOW_DESCRIPTOR_4_ADDR + 0x2Au) = 1u;
    r->a = 1u;
    r->y = 0x0409u;
    soe_nz16(r, r->y);
    soe_call_rtl(0x8CAC8Au, r);   /* window_open_setup */
    ABS16(r, WINDOW_DESCRIPTOR_0_ADDR + 0x12u) |= 0x0400u;
    ABS16(r, WINDOW_DESCRIPTOR_2_ADDR + 0x12u) |= 0x0400u;
    ABS16(r, WINDOW_DESCRIPTOR_4_ADDR + 0x12u) |= 0x0400u;
    DP16(r, 0x22u) = 0x2210u;
    DP16(r, 0x23u) = 0x7E22u;
    r->a = 0x7E22u;
    r->y = 0x0499u;
    soe_nz16(r, r->a);
    soe_call_rtl(0x8C9E03u, r);   /* dialogue_format_and_append_line */
    DP16(r, 0x22u) = 0x2210u;
    r->a = 0x2210u;
    soe_nz16(r, r->a);
    string_length_count_null_terminated_bind(soe_pass(r));
    r->y = (uint16_t)(r->x - 1u);
    r->a = LONG16(SOE_DPPTR(r, 0x22u) + r->y);
    soe_cmp16(r, r->a, 0x0073u);
    if (r->a != 0x0073u) {
        SOE_AT(0xA2A7);
        soe_cmp16(r, r->a, 0x0053u);
        if (r->a != 0x0053u) {
            SOE_AT(0xA2AC);
            DP16(r, 0x22u) = 0xA692u;
            goto at_A2B8;
        }
    }
    SOE_AT(0xA2B3);
    DP16(r, 0x22u) = 0xA69Bu;
at_A2B8:
    SOE_AT(0xA2B8);
    DP16(r, 0x24u) = 0x008Du;
    r->a = 0x008Du;
    r->y = 0x0499u;
    soe_nz16(r, r->a);
    soe_call_rtl(0x8C9E03u, r);   /* dialogue_format_and_append_line */
    DP16(r, 0x22u) = 0xA6A3u;
    DP16(r, 0x24u) = 0x008Du;
    r->a = 0x008Du;
    r->y = 0x034Du;
    soe_nz16(r, r->a);
    soe_call_rtl(0x8C9E03u, r);   /* dialogue_format_and_append_line */
    r->a = 0x000Au;
    soe_nz16(r, r->a);
    soe_call_rtl(0x8CA3AFu, r);   /* dialogue_multiline_text_line_wrap_and_blit */
    DP16(r, 0x22u) = 0xA6A7u;
    DP16(r, 0x24u) = 0x008Du;
    r->a = 0x008Du;
    soe_nz16(r, r->a);
    soe_call_rtl(0x8C9E03u, r);   /* dialogue_format_and_append_line */
    r->a = 0x000Au;
    soe_nz16(r, r->a);
    soe_call_rtl(0x8CA3AFu, r);   /* dialogue_multiline_text_line_wrap_and_blit */
    DP16(r, 0x22u) = 0xA6AEu;
    DP16(r, 0x24u) = 0x008Du;
    r->a = 0x008Du;
    soe_nz16(r, r->a);
    soe_call_rtl(0x8C9E03u, r);   /* dialogue_format_and_append_line */
    r->a = 0x000Au;
    soe_nz16(r, r->a);
    soe_call_rtl(0x8CA3AFu, r);   /* dialogue_multiline_text_line_wrap_and_blit */
    DP16(r, 0x22u) = 0xA6B3u;
    DP16(r, 0x24u) = 0x008Du;
    r->a = 0x008Du;
    soe_nz16(r, r->a);
    soe_call_rtl(0x8C9E03u, r);   /* dialogue_format_and_append_line */
    ABSI16(r, 0x0002u, r->y) = 0x0034u;
    ABSI16(r, DIRECT_PAGE_BLOCK_ADDR, r->y) = 0x0010u;
    ABSI16(r, 0x000Au, r->y) = 0x0010u;
    DP16(r, 0x02u) = ABS16(r, CURRENCY_TALONS_ADDR);
    DP16(r, 0x04u) = ABS16(r, CURRENCY_TALONS_ADDR + 2u) & 0x00FFu;
    DP16(r, 0x22u) = 0x2FF4u;
    DP16(r, 0x24u) = 0x007Eu;
    r->a = 0x007Eu;
    soe_nz16(r, r->a);
    soe_call_rtl(0x80B21Fu, r);   /* format_32bit_integer_to_decimal_ascii */
    ABSI16(r, 0x0012u, 0x034Du) = 0x0020u | ABSI16(r, 0x0012u, 0x034Du);
    ABSI16(r, DIRECT_PAGE_BLOCK_ADDR, 0x034Du) = r->d;
    ABSI16(r, 0x000Au, 0x034Du) = r->d;
    r->a = r->d;
    r->y = 0x034Du;
    soe_nz16(r, r->a);
    soe_call_rtl(0x8C9E03u, r);   /* dialogue_format_and_append_line */
    r->a = 0x000Au;
    soe_nz16(r, r->a);
    soe_call_rtl(0x8CA3AFu, r);   /* dialogue_multiline_text_line_wrap_and_blit */
    DP16(r, 0x02u) = ABS16(r, CURRENCY_JEWELS_ADDR);
    DP16(r, 0x04u) = ABS16(r, CURRENCY_JEWELS_ADDR + 2u) & 0x00FFu;
    DP16(r, 0x22u) = 0x2FF4u;
    DP16(r, 0x24u) = 0x007Eu;
    r->a = 0x007Eu;
    soe_nz16(r, r->a);
    soe_call_rtl(0x80B21Fu, r);   /* format_32bit_integer_to_decimal_ascii */
    r->y = 0x034Du;
    soe_nz16(r, r->y);
    soe_call_rtl(0x8C9E03u, r);   /* dialogue_format_and_append_line */
    r->a = 0x000Au;
    soe_nz16(r, r->a);
    soe_call_rtl(0x8CA3AFu, r);   /* dialogue_multiline_text_line_wrap_and_blit */
    DP16(r, 0x02u) = ABS16(r, CURRENCY_GOLD_ADDR);
    DP16(r, 0x04u) = ABS16(r, CURRENCY_GOLD_ADDR + 2u) & 0x00FFu;
    DP16(r, 0x22u) = 0x2FF4u;
    DP16(r, 0x24u) = 0x007Eu;
    r->a = 0x007Eu;
    soe_nz16(r, r->a);
    soe_call_rtl(0x80B21Fu, r);   /* format_32bit_integer_to_decimal_ascii */
    r->y = 0x034Du;
    soe_nz16(r, r->y);
    soe_call_rtl(0x8C9E03u, r);   /* dialogue_format_and_append_line */
    r->a = 0x000Au;
    soe_nz16(r, r->a);
    soe_call_rtl(0x8CA3AFu, r);   /* dialogue_multiline_text_line_wrap_and_blit */
    DP16(r, 0x02u) = ABS16(r, CURRENCY_CREDITS_ADDR);
    DP16(r, 0x04u) = ABS16(r, CURRENCY_CREDITS_ADDR + 2u) & 0x00FFu;
    DP16(r, 0x22u) = 0x2FF4u;
    DP16(r, 0x24u) = 0x007Eu;
    r->a = 0x007Eu;
    soe_nz16(r, r->a);
    soe_call_rtl(0x80B21Fu, r);   /* format_32bit_integer_to_decimal_ascii */
    r->y = 0x034Du;
    soe_nz16(r, r->y);
    soe_call_rtl(0x8C9E03u, r);   /* dialogue_format_and_append_line */
    ABSI16(r, 0x0002u, r->y) = ABSI16(r, 0x000Cu, r->y);
    ABSI16(r, DIRECT_PAGE_BLOCK_ADDR, r->y) = r->d;
    ABSI16(r, 0x000Au, r->y) = r->d;
    ABSI16(r, 0x0012u, r->y) = 0x0020u | ABSI16(r, 0x0012u, r->y);
    r->x = DP16(r, 0x4Cu);
    SOE_LOAD(0xA3E6, r->x);
    DP16(r, 0x02u) = RAM16(0x002Au + r->x);
    DP16(r, 0x04u) = 0u;
    DP16(r, 0x22u) = 0x2FF4u;
    DP16(r, 0x24u) = 0x007Eu;
    r->a = 0x007Eu;
    soe_nz16(r, r->a);
    soe_call_rtl(0x80B21Fu, r);   /* format_32bit_integer_to_decimal_ascii */
    RAM16(r->x) = 0x002Fu;
    DP16(r, 0x22u) = (uint16_t)(r->x + 1u);
    r->x = DP16(r, 0x4Cu);
    SOE_LOAD(0xA408, r->x);
    r->x = RAM16(0x0060u + r->x);
    SOE_LOAD(0xA40E, r->x);
    r->a = ABSI16(r, 0x000Fu, r->x);
    DP16(r, 0x02u) = r->a;
    soe_nz16(r, r->a);
    soe_call_rtl(0x80B21Fu, r);   /* format_32bit_integer_to_decimal_ascii */
    DP16(r, 0x22u) = 0x2FF4u;
    DP16(r, 0x24u) = 0x007Eu;
    r->a = 0x007Eu;
    r->y = 0x034Du;
    soe_nz16(r, r->a);
    soe_call_rtl(0x8C9E03u, r);   /* dialogue_format_and_append_line */
    r->a = 0x000Au;
    soe_nz16(r, r->a);
    soe_call_rtl(0x8CA3AFu, r);   /* dialogue_multiline_text_line_wrap_and_blit */
    r->x = DP16(r, 0x4Cu);
    SOE_LOAD(0xA430, r->x);
    r->x = RAM16(0x0060u + r->x);
    SOE_LOAD(0xA436, r->x);
    r->a = ABSI16(r, 0x002Au, r->x);
    DP16(r, 0x02u) = r->a;
    DP16(r, 0x04u) = 0u;
    soe_nz16(r, r->a);
    soe_call_rtl(0x80B21Fu, r);   /* format_32bit_integer_to_decimal_ascii */
    r->y = 0x034Du;
    soe_nz16(r, r->y);
    soe_call_rtl(0x8C9E03u, r);   /* dialogue_format_and_append_line */
    r->a = 0x000Au;
    soe_nz16(r, r->a);
    soe_call_rtl(0x8CA3AFu, r);   /* dialogue_multiline_text_line_wrap_and_blit */
    DP16(r, 0x22u) = 0x2FF4u;
    DP16(r, 0x24u) = 0x007Eu;
    r->x = DP16(r, 0x4Cu);
    SOE_LOAD(0xA45A, r->x);
    r->x = RAM16(0x0060u + r->x);
    SOE_LOAD(0xA460, r->x);
    DP16(r, 0x02u) = ABSI16(r, 0x0023u, r->x);
    r->a = ABSI16(r, 0x0025u, r->x);
    DP16(r, 0x04u) = r->a;
    soe_nz16(r, r->a);
    soe_call_rtl(0x80B21Fu, r);   /* format_32bit_integer_to_decimal_ascii */
    r->y = 0x034Du;
    soe_nz16(r, r->y);
    soe_call_rtl(0x8C9E03u, r);   /* dialogue_format_and_append_line */
    r->a = 0x000Au;
    soe_nz16(r, r->a);
    soe_call_rtl(0x8CA3AFu, r);   /* dialogue_multiline_text_line_wrap_and_blit */
    r->a = ABS16(r, BOY_STATS_ADDR + 0x2Au);
    soe_cmp16(r, r->a, 0x0063u);
    if ((int16_t)(r->a - 0x0063u) < 0) {
        SOE_AT(0xA495);
        soe_carry(r, true);
        r->a = soe_sbc16(r, RAM16(ENTITY_PLAYER_BOY_ADDR + 0x94u), ABS16(r, BOY_STATS_ADDR + 0x23u));
        DP16(r, 0x02u) = r->a;
        r->a = soe_sbc16(r, RAM16(ENTITY_PLAYER_BOY_ADDR + 0x96u), ABS16(r, BOY_STATS_ADDR + 0x25u));
        DP16(r, 0x04u) = r->a;
        DP16(r, 0x22u) = 0x2FF4u;
        DP16(r, 0x24u) = 0x007Eu;
        r->a = 0x007Eu;
        soe_nz16(r, r->a);
        soe_call_rtl(0x80B21Fu, r);   /* format_32bit_integer_to_decimal_ascii */
    } else {
        SOE_AT(0xA485);
        DP16(r, 0x22u) = 0xA491u;
        DP16(r, 0x24u) = 0x008Du;
        r->a = 0x008Du;
    }
    SOE_AT(0xA4B6);
    r->y = 0x034Du;
    soe_nz16(r, r->y);
    soe_call_rtl(0x8C9E03u, r);   /* dialogue_format_and_append_line */
    r->a = 0x000Au;
    soe_nz16(r, r->a);
    soe_call_rtl(0x8CA3AFu, r);   /* dialogue_multiline_text_line_wrap_and_blit */
    ABS16(r, WINDOW_DESCRIPTOR_0_ADDR + 6u) = r->d;
    ABS16(r, WINDOW_DESCRIPTOR_0_ADDR) = r->d;
    ABS16(r, WINDOW_DESCRIPTOR_0_ADDR + 2u) = 0x002Au;
    ABS16(r, WINDOW_DESCRIPTOR_0_ADDR + 0x12u) &= (uint16_t)~0x0020u;
    DP16(r, 0x22u) = 0xA6E6u;
    DP16(r, 0x24u) = 0x008Du;
    r->a = 0x008Du;
    soe_nz16(r, r->a);
    soe_call_rtl(0x8C9E03u, r);   /* dialogue_format_and_append_line */
    ABS16(r, WINDOW_DESCRIPTOR_0_ADDR)--;
    r->a = 0x002Du;
    soe_nz16(r, r->a);
    soe_call_rtl(0x8CA3AFu, r);   /* dialogue_multiline_text_line_wrap_and_blit */
    ABS16(r, WINDOW_DESCRIPTOR_0_ADDR) = r->d;
    ABS16(r, WINDOW_DESCRIPTOR_0_ADDR + 2u) = 0x005Eu;
    DP16(r, 0x22u) = 0xA6E6u;
    r->a = 0xA6E6u;
    soe_nz16(r, r->a);
    soe_call_rtl(0x8C9E03u, r);   /* dialogue_format_and_append_line */
    ABS16(r, WINDOW_DESCRIPTOR_0_ADDR)--;
    r->a = 0x002Du;
    soe_nz16(r, r->a);
    soe_call_rtl(0x8CA3AFu, r);   /* dialogue_multiline_text_line_wrap_and_blit */
    DP16(r, 0x24u) = 0x00C4u;
    r->x = ABS16(r, EQUIPPED_WEAPON_ADDR);
    SOE_LOAD(0xA51C, r->x);
    r->y = 0x03A5u;
    if (r->x != 0) {
        SOE_AT(0xA521);
        r->x = ROM16(0xC43874u + r->x);
        SOE_LOAD(0xA525, r->x);
        r->a = ROM16(0xC40002u + r->x);
        DP16(r, 0x22u) = r->a;
        soe_nz16(r, r->a);
        soe_call_rtl(0x8C9E03u, r);   /* dialogue_format_and_append_line */
    }
    SOE_AT(0xA530);
    r->a = 0x000Au;
    soe_nz16(r, r->a);
    soe_call_rtl(0x8CA3AFu, r);   /* dialogue_multiline_text_line_wrap_and_blit */
    r->x = ABS16(r, EQUIPPED_ACCESSORY_ADDR);
    SOE_LOAD(0xA537, r->x);
    if (r->x != 0) {
        SOE_AT(0xA53C);
        r->a = ROM16(0xC40004u + r->x);
        DP16(r, 0x22u) = r->a;
        soe_nz16(r, r->a);
        soe_call_rtl(0x8C9E03u, r);   /* dialogue_format_and_append_line */
    }
    SOE_AT(0xA546);
    r->a = 0x000Au;
    soe_nz16(r, r->a);
    soe_call_rtl(0x8CA3AFu, r);   /* dialogue_multiline_text_line_wrap_and_blit */
    r->x = ABS16(r, EQUIPPED_BRACERS_ADDR);
    SOE_LOAD(0xA54D, r->x);
    if (r->x != 0) {
        SOE_AT(0xA552);
        r->a = ROM16(0xC40004u + r->x);
        DP16(r, 0x22u) = r->a;
        soe_nz16(r, r->a);
        soe_call_rtl(0x8C9E03u, r);   /* dialogue_format_and_append_line */
    }
    SOE_AT(0xA55C);
    r->a = 0x000Au;
    soe_nz16(r, r->a);
    soe_call_rtl(0x8CA3AFu, r);   /* dialogue_multiline_text_line_wrap_and_blit */
    r->x = ABS16(r, EQUIPPED_BODY_ARMOR_ADDR);
    SOE_LOAD(0xA563, r->x);
    if (r->x != 0) {
        SOE_AT(0xA568);
        r->a = ROM16(0xC40004u + r->x);
        DP16(r, 0x22u) = r->a;
        soe_nz16(r, r->a);
        soe_call_rtl(0x8C9E03u, r);   /* dialogue_format_and_append_line */
    }
    SOE_AT(0xA572);
    DP16(r, 0x22u) = 0xA6BBu;
    DP16(r, 0x24u) = 0x008Du;
    r->a = 0x008Du;
    r->y = 0x0409u;
    soe_nz16(r, r->a);
    soe_call_rtl(0x8C9E03u, r);   /* dialogue_format_and_append_line */
    r->a = 0x000Au;
    soe_nz16(r, r->a);
    soe_call_rtl(0x8CA3AFu, r);   /* dialogue_multiline_text_line_wrap_and_blit */
    DP16(r, 0x22u) = 0xA6CAu;
    DP16(r, 0x24u) = 0x008Du;
    r->a = 0x008Du;
    soe_nz16(r, r->a);
    soe_call_rtl(0x8C9E03u, r);   /* dialogue_format_and_append_line */
    r->a = 0x000Au;
    soe_nz16(r, r->a);
    soe_call_rtl(0x8CA3AFu, r);   /* dialogue_multiline_text_line_wrap_and_blit */
    DP16(r, 0x22u) = 0xA6DBu;
    DP16(r, 0x24u) = 0x008Du;
    r->a = 0x008Du;
    soe_nz16(r, r->a);
    soe_call_rtl(0x8C9E03u, r);   /* dialogue_format_and_append_line */
    r->a = 0x000Au;
    soe_nz16(r, r->a);
    soe_call_rtl(0x8CA3AFu, r);   /* dialogue_multiline_text_line_wrap_and_blit */
    DP16(r, 0x22u) = 0xA6D2u;
    DP16(r, 0x24u) = 0x008Du;
    r->a = 0x008Du;
    soe_nz16(r, r->a);
    soe_call_rtl(0x8C9E03u, r);   /* dialogue_format_and_append_line */
    r->a = 0x000Au;
    soe_nz16(r, r->a);
    soe_call_rtl(0x8CA3AFu, r);   /* dialogue_multiline_text_line_wrap_and_blit */
    DP16(r, 0x22u) = 0xA6C3u;
    DP16(r, 0x24u) = 0x008Du;
    r->a = 0x008Du;
    soe_nz16(r, r->a);
    soe_call_rtl(0x8C9E03u, r);   /* dialogue_format_and_append_line */
    r->a = 0x000Au;
    soe_nz16(r, r->a);
    soe_call_rtl(0x8CA3AFu, r);   /* dialogue_multiline_text_line_wrap_and_blit */
    DP16(r, 0x22u) = 0x2FF4u;
    DP16(r, 0x24u) = 0x007Eu;
    ABSI16(r, 0x0002u, r->y) = ABSI16(r, 0x000Cu, r->y);
    ABSI16(r, DIRECT_PAGE_BLOCK_ADDR, r->y) = r->d;
    ABSI16(r, 0x0012u, r->y) = 0x0020u | ABSI16(r, 0x0012u, r->y);
    DP16(r, 0x22u) = 0x2FF4u;
    r->a = ABS16(r, BOY_STATS_ADDR + 0x19u);
    DP16(r, 0x02u) = r->a;
    DP16(r, 0x04u) = 0u;
    soe_nz16(r, r->a);
    soe_call_rtl(0x80B21Fu, r);   /* format_32bit_integer_to_decimal_ascii */
    r->y = 0x0409u;
    soe_nz16(r, r->y);
    soe_call_rtl(0x8C9E03u, r);   /* dialogue_format_and_append_line */
    r->a = 0x000Au;
    soe_nz16(r, r->a);
    soe_call_rtl(0x8CA3AFu, r);   /* dialogue_multiline_text_line_wrap_and_blit */
    DP16(r, 0x22u) = 0x2FF4u;
    r->a = ABS16(r, BOY_STATS_ADDR + 0x1Bu);
    DP16(r, 0x02u) = r->a;
    DP16(r, 0x04u) = 0u;
    soe_nz16(r, r->a);
    soe_call_rtl(0x80B21Fu, r);   /* format_32bit_integer_to_decimal_ascii */
    r->y = 0x0409u;
    soe_nz16(r, r->y);
    soe_call_rtl(0x8C9E03u, r);   /* dialogue_format_and_append_line */
    r->a = 0x000Au;
    soe_nz16(r, r->a);
    soe_call_rtl(0x8CA3AFu, r);   /* dialogue_multiline_text_line_wrap_and_blit */
    DP16(r, 0x22u) = 0x2FF4u;
    r->a = ABS16(r, BOY_STATS_ADDR + 0x1Du);
    DP16(r, 0x02u) = r->a;
    DP16(r, 0x04u) = 0u;
    soe_nz16(r, r->a);
    soe_call_rtl(0x80B21Fu, r);   /* format_32bit_integer_to_decimal_ascii */
    r->y = 0x0409u;
    soe_nz16(r, r->y);
    soe_call_rtl(0x8C9E03u, r);   /* dialogue_format_and_append_line */
    r->a = 0x000Au;
    soe_nz16(r, r->a);
    soe_call_rtl(0x8CA3AFu, r);   /* dialogue_multiline_text_line_wrap_and_blit */
    DP16(r, 0x22u) = 0x2FF4u;
    r->a = ABS16(r, BOY_STATS_ADDR + 0x1Fu);
    DP16(r, 0x02u) = r->a;
    DP16(r, 0x04u) = 0u;
    soe_nz16(r, r->a);
    soe_call_rtl(0x80B21Fu, r);   /* format_32bit_integer_to_decimal_ascii */
    r->y = 0x0409u;
    soe_nz16(r, r->y);
    soe_call_rtl(0x8C9E03u, r);   /* dialogue_format_and_append_line */
    r->a = 0x000Au;
    soe_nz16(r, r->a);
    soe_call_rtl(0x8CA3AFu, r);   /* dialogue_multiline_text_line_wrap_and_blit */
    DP16(r, 0x22u) = 0x2FF4u;
    r->a = ABS16(r, BOY_STATS_ADDR + 0x21u);
    DP16(r, 0x02u) = r->a;
    DP16(r, 0x04u) = 0u;
    soe_nz16(r, r->a);
    soe_call_rtl(0x80B21Fu, r);   /* format_32bit_integer_to_decimal_ascii */
    r->y = 0x0409u;
    soe_nz16(r, r->y);
    soe_call_rtl(0x8C9E03u, r);   /* dialogue_format_and_append_line */
    r->a = 0x000Au;
    soe_nz16(r, r->a);
    soe_call_rtl(0x8CA3AFu, r);   /* dialogue_multiline_text_line_wrap_and_blit */
}
