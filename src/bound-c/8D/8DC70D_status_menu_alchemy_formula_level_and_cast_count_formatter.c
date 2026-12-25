/*
 * $8D:C70D status_menu_alchemy_formula_level_and_cast_count_formatter, RTS, 16-bit A, 16-bit X and Y.
 * Calculates remaining available formula casts and formats level text for the Status Menu Alchemy page.
 *
 * Low confidence — Calculates remaining available formula casts and formats level text for the Status Menu Alchemy page.
 *
 * Drafted from the asm by tools/c-to-rom/draft.mts; the description is the knowledge entry's (guess).
 */
#include "soe.h"
#include "soe_ram.h"

SOE_ENTRY_DB(status_menu_alchemy_formula_level_and_cast_count_formatter, 0x91CE38, 0x8C9E03, 0x8CA3AF)

SOE_BIND(status_menu_alchemy_formula_level_and_cast_count_formatter, 0x8DC70D, RTS)
{
    uint16_t saved_x;

    SOE_AT(0xC70D);
    saved_x = r->x;
    r->a = r->x;
    soe_nz16(r, r->a);
    soe_call_rtl(0x91CE38u, r);   /* alchemy_formula_calc_available_casts */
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
    r->a = 0x002Au;
    r->y = 0x034Du;
    soe_nz16(r, r->y);
    soe_call_rtl(0x8C9E03u, r);   /* dialogue_format_and_append_line */
    r->a = 0x000Au;
    soe_nz16(r, r->a);
    soe_call_rtl(0x8CA3AFu, r);   /* dialogue_multiline_text_line_wrap_and_blit */
    SOE_AT(0xC741);
    DP16(r, 0x24u) = 0x00C4u;
    r->x = saved_x;
    SOE_LOAD(0xC745, r->x);
    r->a = ROM16(0xC45D09u + r->x);
    DP16(r, 0x22u) = r->a;
    r->y = 0x0379u;
    soe_nz16(r, r->y);
    soe_call_rtl(0x8C9E03u, r);   /* dialogue_format_and_append_line */
    r->a = 0x000Au;
    soe_nz16(r, r->a);
    soe_call_rtl(0x8CA3AFu, r);   /* dialogue_multiline_text_line_wrap_and_blit */
    r->x = saved_x;
    SOE_LOAD(0xC75C, r->x);
    DP16(r, 0x02u) = RAM16(FORMULA_COMBAT_POWER_ARRAY_ADDR + r->x);
    DP16(r, 0x04u) = 0u;
    DP16(r, 0x22u) = 0x2FF4u;
    DP16(r, 0x24u) = 0x007Eu;
    r->a = 0x007Eu;
    soe_nz16(r, r->a);
    soe_call_rtl(0x80B21Fu, r);   /* format_32bit_integer_to_decimal_ascii */
    LONG16(SOE_DPPTR(r, 0x22u) + r->y) = 0x003Au;
    r->a = 0x003Au;
    r->y = 0x03A5u;
    soe_nz16(r, r->y);
    soe_call_rtl(0x8C9E03u, r);   /* dialogue_format_and_append_line */
    r->a = 0x000Au;
    soe_nz16(r, r->a);
    soe_call_rtl(0x8CA3AFu, r);   /* dialogue_multiline_text_line_wrap_and_blit */
    r->x = saved_x;
    SOE_LOAD(0xC788, r->x);
    DP16(r, 0x02u) = RAM16(FORMULA_XP_ACID_RAIN_ADDR + r->x);
    DP16(r, 0x04u) = 0u;
    SOE_AT(0xC794);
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
    r->x = (uint16_t)(saved_x << 1);
    SOE_LOAD(0xC7B0, r->x);
    DP16(r, 0x02u) = ROM16(0xC46021u + r->x) & 0x00FFu;
    DP16(r, 0x04u) = 0u;
    DP16(r, 0x22u) = 0x2FF4u;
    DP16(r, 0x24u) = 0x007Eu;
    r->a = 0x007Eu;
    soe_nz16(r, r->a);
    soe_carry(r, (saved_x & 0x8000u) != 0);
    soe_call_rtl(0x80B21Fu, r);   /* format_32bit_integer_to_decimal_ascii */
    r->y = 0x0409u;
    soe_nz16(r, r->y);
    soe_call_rtl(0x8C9E03u, r);   /* dialogue_format_and_append_line */
    r->a = 0x000Au;
    soe_nz16(r, r->a);
    soe_call_rtl(0x8CA3AFu, r);   /* dialogue_multiline_text_line_wrap_and_blit */
    r->x = (uint16_t)(saved_x << 1);
    SOE_LOAD(0xC7DA, r->x);
    DP16(r, 0x02u) = ROM16(0xC46022u + r->x) & 0x00FFu;
    DP16(r, 0x04u) = 0u;
    DP16(r, 0x22u) = 0x2FF4u;
    DP16(r, 0x24u) = 0x007Eu;
    r->a = 0x007Eu;
    soe_nz16(r, r->a);
    soe_carry(r, (saved_x & 0x8000u) != 0);
    soe_call_rtl(0x80B21Fu, r);   /* format_32bit_integer_to_decimal_ascii */
    r->y = 0x0435u;
    soe_nz16(r, r->y);
    soe_call_rtl(0x8C9E03u, r);   /* dialogue_format_and_append_line */
    r->a = 0x000Au;
    soe_nz16(r, r->a);
    soe_call_rtl(0x8CA3AFu, r);   /* dialogue_multiline_text_line_wrap_and_blit */
}
