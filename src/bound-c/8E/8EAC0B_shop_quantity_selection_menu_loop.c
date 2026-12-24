/*
 * $8E:AC0B shop_quantity_selection_menu_loop, RTS, 16-bit A, 16-bit X and Y.
 * Shop item quantity selection modal menu loop.
 *
 * Modal window loop managing the item purchase/sale quantity selection screen in merchant shops, delegating interactive
 * counter increments to $8E:8FD0.
 *
 * Drafted from the asm by tools/c-to-rom/draft.mts; the description is the knowledge entry's (likely).
 */
#include "soe.h"
#include "soe_ram.h"

SOE_ENTRY_DB(shop_quantity_selection_menu_loop, 0x8EAE85, 0x8CAF2B, 0x8C9E03, 0x8CA3AF, 0x8EADBC, 0x8E8FD0)

SOE_BIND(shop_quantity_selection_menu_loop, 0x8EAC0B, RTS)
{
    uint16_t saved_x;
    uint16_t before;
    uint16_t before_2;

    for (;;) {
        SOE_AT_LOOP(0xAC0B, r);
        soe_call_rtl(0x8EAE85u, r);   /* ring_menu_close_and_restore_screen */
        r->y = 0x034Du;
        soe_nz16(r, r->y);
        soe_call_rtl(0x8CAF2Bu, r);   /* window_tilemap_buffer_init */
        r->y = DP16(r, 0x95u);
        soe_carry(r, false);
        r->a = soe_adc16(r, (uint16_t)(ABSI16(r, 0x0002u, r->y) << 1), 4u);
        r->x = ABSI16(r, DP16(r, 0x95u), r->a);
        SOE_LOAD(0xAC23, r->x);
        r->x = ROM16(0x8E8000u + r->x);
        SOE_LOAD(0xAC28, r->x);
        saved_x = r->x;
        SOE_PUSH(0xAC29, saved_x);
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
        SOE_LOAD(0xAC4C, r->x);
        r->a = LONG16(0x8E0006u + r->x);
        before = r->a;
        r->x = before >> 1;
        SOE_LOAD(0xAC52, r->x);
        DP16(r, 0x02u) = RAM16(ITEM_QTY_CALL_BEADS_ADDR + r->x) & 0x00FFu;
        DP16(r, 0x04u) = 0u;
        DP16(r, 0x22u) = 0x2FF4u;
        DP16(r, 0x24u) = 0x007Eu;
        r->a = 0x007Eu;
        soe_nz16(r, r->a);
        soe_carry(r, (before & 1u) != 0);
        soe_call_rtl(0x80B21Fu, r);   /* format_32bit_integer_to_decimal_ascii */
        r->y = 0x034Du;
        soe_nz16(r, r->y);
        soe_call_rtl(0x8C9E03u, r);   /* dialogue_format_and_append_line */
        r->a = LONG16(0x8E0006u + saved_x);
        DP16(r, 0x12u) = r->a;
        r->p |= SOE_M;
        r->x = 0u;
        soe_nz16(r, r->x);
        for (;;) {
            SOE_AT_LOOP(0xAC82, r);
            soe_set_a8(r, ABSI8(r, SHOP_ITEM_STREAM_BUF_ADDR, r->x));
            if ((int8_t)SOE_A8(r) < 0) {
                goto at_AC96;
            }
            SOE_AT(0xAC87);
            soe_cmp8(r, SOE_A8(r), DP8(r, 0x12u));
            if (SOE_A8(r) == DP8(r, 0x12u)) {
                break;
            }
            SOE_AT(0xAC81);
            r->x++;
            soe_nz16(r, r->x);
        }
        SOE_AT(0xAC8B);
        r->p &= (uint8_t)~SOE_M;
        r->x = (uint16_t)(r->x << 1);
        SOE_LOAD(0xAC8F, r->x);
        r->a = ABSI16(r, SHOP_CATALOG_PRICES_BUF_ADDR, r->x);
        before_2 = r->a;
        r->a = before_2 >> 1;
        soe_carry(r, (before_2 & 1u) != 0);
        goto at_AC9F;
    at_AC96:
        SOE_AT(0xAC96);
        r->p &= (uint8_t)~SOE_M;
        r->x = DP16(r, 0x12u);
        SOE_LOAD(0xAC9A, r->x);
        r->a = ROM16(0xC45B4Au + r->x);
    at_AC9F:
        SOE_AT(0xAC9F);
        ABS16(r, WEAPON_NEXT_LEVEL_XP_THRESHOLD_ADDR) = r->a;
        DP16(r, 0x02u) = r->a;
        DP16(r, 0x04u) = 0u;
        DP16(r, 0x22u) = 0x2FF4u;
        DP16(r, 0x24u) = 0x007Eu;
        r->a = 0x007Eu;
        soe_nz16(r, r->a);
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
            SOE_AT(0xACDE);
            soe_bit_imm(r, r->a, 0x0040u);
            if ((r->a & 0x0040u) == 0) {
                SOE_AT(0xACEB);
                return;
            }
            SOE_AT(0xACE3);
            soe_call_rts(0x8E8FD0u, r);   /* shop_sell_armour */
            if (r->p & SOE_C) {
                SOE_AT(0xACEB);
                return;
            }
            SOE_AT(0xACE8);
        } else {
            SOE_AT(0xACDB);
        }
    }
}
