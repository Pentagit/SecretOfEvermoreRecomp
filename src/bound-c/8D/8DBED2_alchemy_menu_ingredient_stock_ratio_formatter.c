/*
 * $8D:BED2 alchemy_menu_ingredient_stock_ratio_formatter, RTS, 16-bit A, 16-bit X and Y.
 * Formats required vs owned alchemy ingredient count fractions into the menu string buffer.
 *
 * Low confidence — Formats required vs owned alchemy ingredient count fractions into the menu string buffer.
 *
 * Drafted from the asm by tools/c-to-rom/draft.mts; the description is the knowledge entry's (guess).
 */
#include "soe.h"
#include "soe_ram.h"

SOE_ENTRY_DB(alchemy_menu_ingredient_stock_ratio_formatter, 0x8C9E03)

SOE_BIND(alchemy_menu_ingredient_stock_ratio_formatter, 0x8DBED2, RTS)
{
    uint16_t saved_x;

    SOE_AT(0xBED2);
    DP16(r, 0x24u) = 0x00C4u;
    r->a = ROM16(0xC45D09u + r->x);
    DP16(r, 0x22u) = r->a;
    saved_x = r->x;
    r->y = 0x0379u;
    soe_nz16(r, r->y);
    soe_call_rtl(0x8C9E03u, r);   /* dialogue_format_and_append_line */
    RAM16(CURRENCY_FORMATTED_STRING_BUF_ADDR) = 9u;
    r->x = (uint16_t)(saved_x << 1);
    SOE_LOAD(0xBEEE, r->x);
    r->a = ROM16(0xC46021u + r->x);
    DP16(r, 0x12u) = r->a;
    DP16(r, 0x02u) = r->a & 0x00FFu;
    DP16(r, 0x04u) = 0u;
    DP16(r, 0x22u) = 0x2FF5u;
    DP16(r, 0x24u) = 0x007Eu;
    r->a = 0x007Eu;
    soe_nz16(r, r->a);
    soe_carry(r, (saved_x & 0x8000u) != 0);
    soe_call_rtl(0x80B21Fu, r);   /* format_32bit_integer_to_decimal_ascii */
    RAM16(r->x) = 9u;
    DP16(r, 0x22u) = (uint16_t)(r->x + 1u);
    r->a = DP16(r, 0x13u) & 0x00FFu;
    DP16(r, 0x02u) = r->a;
    soe_nz16(r, r->a);
    soe_call_rtl(0x80B21Fu, r);   /* format_32bit_integer_to_decimal_ascii */
    DP16(r, 0x22u) = 0x2FF4u;
    r->a = 0x2FF4u;
    r->y = 0x0379u;
    soe_nz16(r, r->y);
    soe_call_rtl(0x8C9E03u, r);   /* dialogue_format_and_append_line */
    soe_bit_imm(r, ABS16(r, WINDOW_DESCRIPTOR_1_ADDR + 0x12u), 8u);
    ABS16(r, WINDOW_DESCRIPTOR_1_ADDR + 0x12u) &= (uint16_t)~8u;
    r->a = 8u;
    r->p = (uint8_t)((r->p & ~SOE_N) | ((int16_t)r->a < 0 ? SOE_N : 0));
}
