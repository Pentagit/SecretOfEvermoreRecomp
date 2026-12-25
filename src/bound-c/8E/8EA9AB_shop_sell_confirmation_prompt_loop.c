/*
 * $8E:A9AB shop_sell_confirmation_prompt_loop, RTS, 16-bit A, 16-bit X and Y.
 * Shop item sell confirmation and price prompt loop.
 *
 * Interactive confirmation loop when selling weapons or items back to a shopkeeper, calculating resale credit and
 * waiting for player confirmation.
 *
 * Drafted from the asm by tools/c-to-rom/draft.mts; the description is the knowledge entry's (likely).
 */
#include "soe.h"
#include "soe_ram.h"

SOE_ENTRY_DB(shop_sell_confirmation_prompt_loop, 0x8EAE85, 0x8CAF2B, 0x8C9E03, 0x8CA3AF, 0x8EADBC, 0x8E8E39)

SOE_BIND(shop_sell_confirmation_prompt_loop, 0x8EA9AB, RTS)
{
    uint16_t saved_x;
    uint16_t before;

    for (;;) {
        SOE_AT_LOOP(0xA9AB, r);
        soe_call_rtl(0x8EAE85u, r);   /* ring_menu_close_and_restore_screen */
        r->y = 0x034Du;
        soe_nz16(r, r->y);
        soe_call_rtl(0x8CAF2Bu, r);   /* window_tilemap_buffer_init */
        r->y = DP16(r, 0x95u);
        soe_carry(r, false);
        r->a = soe_adc16(r, (uint16_t)(ABSI16(r, 0x0002u, r->y) << 1), 4u);
        r->x = ABSI16(r, DP16(r, 0x95u), r->a);
        SOE_LOAD(0xA9C3, r->x);
        r->x = ROM16(0x8E8000u + r->x);
        SOE_LOAD(0xA9C8, r->x);
        saved_x = r->x;
        SOE_PUSH(0xA9C9, saved_x);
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
        SOE_LOAD(0xA9EC, r->x);
        r->x = LONG16(0x8E0006u + r->x);
        SOE_LOAD(0xA9F1, r->x);
        DP16(r, 0x02u) = RAM16(ITEM_QTY_PETALS_ADDR + r->x) & 0x00FFu;
        DP16(r, 0x04u) = 0u;
        DP16(r, 0x22u) = 0x2FF4u;
        DP16(r, 0x24u) = 0x007Eu;
        r->a = 0x007Eu;
        soe_nz16(r, r->a);
        soe_call_rtl(0x80B21Fu, r);   /* format_32bit_integer_to_decimal_ascii */
        r->y = 0x034Du;
        soe_nz16(r, r->y);
        soe_call_rtl(0x8C9E03u, r);   /* dialogue_format_and_append_line */
        r->y = DP16(r, 0x95u);
        r->a = ABSI16(r, 0x0002u, r->y);
        before = r->a;
        r->x = (uint16_t)(before << 1);
        SOE_LOAD(0xAA19, r->x);
        DP16(r, 0x02u) = ABSI16(r, SHOP_CATALOG_PRICES_BUF_ADDR, r->x);
        DP16(r, 0x04u) = 0u;
        DP16(r, 0x22u) = 0x2FF4u;
        DP16(r, 0x24u) = 0x007Eu;
        r->a = 0x007Eu;
        soe_nz16(r, r->a);
        soe_carry(r, (before & 0x8000u) != 0);
        soe_call_rtl(0x80B21Fu, r);   /* format_32bit_integer_to_decimal_ascii */
        ABS16(r, WINDOW_DESCRIPTOR_0_ADDR + 0x12u) |= 0x0020u;
        ABS16(r, WINDOW_DESCRIPTOR_0_ADDR) = 0x0010u;
        ABS16(r, WINDOW_DESCRIPTOR_0_ADDR + 0x0Au) = 0x0010u;
        r->a = 0x0010u;
        r->y = 0x034Du;
        soe_nz16(r, r->a);
        soe_call_rtl(0x8C9E03u, r);   /* dialogue_format_and_append_line */
        ABS16(r, WINDOW_DESCRIPTOR_0_ADDR + 0x12u) &= (uint16_t)~0x0020u;
        ABS16(r, WINDOW_DESCRIPTOR_0_ADDR + 0x0Au) = 4u;
        r->a = 4u;
        soe_nz16(r, r->a);
        soe_call_rts(0x8EADBCu, r);   /* shop_dialogue_prompt_joypad_wait_and_sfx */
        if (r->p & SOE_C) {
            SOE_AT(0xAA59);
            soe_bit_imm(r, r->a, 0x0040u);
            if ((r->a & 0x0040u) == 0) {
                break;
            }
            SOE_AT(0xAA61);
            soe_call_rts(0x8E8E39u, r);   /* shop_weapon_sale_price_and_balance_refresh */
            if (r->p & SOE_C) {
                SOE_AT(0xAA69);
                return;
            }
            SOE_AT(0xAA66);
        } else {
            SOE_AT(0xAA56);
        }
    }
    SOE_AT(0xAA5E);
    SOE_AT(0xAA69);
}
