/*
 * $8E:A8DC shop_item_purchase_prompt_loop, RTS, 16-bit A, 16-bit X and Y.
 * Shop consumable item purchase prompt loop.
 *
 * Interactive purchase prompt loop for buying consumable recovery items from general merchants.
 *
 * Drafted from the asm by tools/c-to-rom/draft.mts; the description is the knowledge entry's (likely).
 */
#include "soe.h"
#include "soe_ram.h"

SOE_ENTRY_DB(shop_item_purchase_prompt_loop, 0x8EAE85, 0x8CAF2B, 0x8C9E03, 0x8CA3AF, 0x8EADBC, 0x8E8D6C)

SOE_BIND(shop_item_purchase_prompt_loop, 0x8EA8DC, RTS)
{
    uint16_t saved_x;
    uint16_t before;

    for (;;) {
        SOE_AT_LOOP(0xA8DC, r);
        soe_call_rtl(0x8EAE85u, r);   /* ring_menu_close_and_restore_screen */
        r->y = 0x034Du;
        soe_nz16(r, r->y);
        soe_call_rtl(0x8CAF2Bu, r);   /* window_tilemap_buffer_init */
        r->y = DP16(r, 0x95u);
        soe_carry(r, false);
        r->a = soe_adc16(r, (uint16_t)(ABSI16(r, 0x0002u, r->y) << 1), 4u);
        r->x = ABSI16(r, DP16(r, 0x95u), r->a);
        SOE_LOAD(0xA8F4, r->x);
        r->x = ROM16(0x8E8000u + r->x);
        SOE_LOAD(0xA8F9, r->x);
        saved_x = r->x;
        SOE_PUSH(0xA8FA, saved_x);
        DP16(r, 0x22u) = LONG16(0x8E0000u + r->x);
        DP16(r, 0x24u) = 0x00C4u;
        r->a = 0x00C4u;
        r->y = 0x034Du;
        soe_nz16(r, r->y);
        soe_call_rtl(0x8C9E03u, r);   /* dialogue_format_and_append_line */
        r->a = 0x0020u;
        soe_nz16(r, r->a);
        soe_call_rtl(0x8CA3AFu, r);   /* dialogue_multiline_text_line_wrap_and_blit */
        r->a = 0x002Au;
        soe_nz16(r, r->a);
        soe_call_rtl(0x8CA3AFu, r);   /* dialogue_multiline_text_line_wrap_and_blit */
        r->x = saved_x;
        SOE_LOAD(0xA91D, r->x);
        r->x = LONG16(0x8E0006u + r->x);
        SOE_LOAD(0xA922, r->x);
        DP16(r, 0x02u) = RAM16(ING_QTY_WAX_ADDR + r->x) & 0x00FFu;
        DP16(r, 0x04u) = 0u;
        DP16(r, 0x22u) = 0x2FF4u;
        DP16(r, 0x24u) = 0x007Eu;
        r->a = 0x007Eu;
        soe_nz16(r, r->a);
        soe_call_rtl(0x80B21Fu, r);   /* format_32bit_integer_to_decimal_ascii */
        r->y = 0x034Du;
        soe_nz16(r, r->y);
        soe_call_rtl(0x8C9E03u, r);   /* dialogue_format_and_append_line */
        RAM16(CURRENCY_FORMATTED_STRING_BUF_ADDR) = 0x0035u;
        RAM16(CURRENCY_FORMATTED_STRING_BUF_ADDR + 1u) = 0x0040u;
        r->y = DP16(r, 0x95u);
        r->a = ABSI16(r, 0x0002u, r->y);
        before = r->a;
        r->x = (uint16_t)(before << 1);
        SOE_LOAD(0xA958, r->x);
        DP16(r, 0x02u) = ABSI16(r, SHOP_CATALOG_PRICES_BUF_ADDR, r->x);
        DP16(r, 0x04u) = 0u;
        DP16(r, 0x22u) = 0x2FF6u;
        DP16(r, 0x24u) = 0x007Eu;
        r->a = 0x007Eu;
        soe_nz16(r, r->a);
        soe_carry(r, (before & 0x8000u) != 0);
        soe_call_rtl(0x80B21Fu, r);   /* format_32bit_integer_to_decimal_ascii */
        ABS16(r, WINDOW_DESCRIPTOR_0_ADDR + 0x12u) |= 0x0020u;
        ABS16(r, WINDOW_DESCRIPTOR_0_ADDR) = 0x0010u;
        ABS16(r, WINDOW_DESCRIPTOR_0_ADDR + 0x0Au) = 0x0010u;
        DP16(r, 0x22u) = 0x2FF4u;
        r->a = 0x2FF4u;
        r->y = 0x034Du;
        soe_nz16(r, r->a);
        soe_call_rtl(0x8C9E03u, r);   /* dialogue_format_and_append_line */
        ABS16(r, WINDOW_DESCRIPTOR_0_ADDR + 0x12u) &= (uint16_t)~0x0020u;
        ABS16(r, WINDOW_DESCRIPTOR_0_ADDR + 0x0Au) = 4u;
        r->a = 4u;
        soe_nz16(r, r->a);
        soe_call_rts(0x8EADBCu, r);   /* shop_dialogue_prompt_joypad_wait_and_sfx */
        if (r->p & SOE_C) {
            SOE_AT(0xA99D);
            soe_bit_imm(r, r->a, 0x0040u);
            if ((r->a & 0x0040u) == 0) {
                SOE_AT(0xA9AA);
                return;
            }
            SOE_AT(0xA9A2);
            soe_call_rts(0x8E8D6Cu, r);   /* shop_item_sale_price_and_balance_refresh */
            if (r->p & SOE_C) {
                SOE_AT(0xA9AA);
                return;
            }
            SOE_AT(0xA9A7);
        } else {
            SOE_AT(0xA99A);
        }
    }
}
