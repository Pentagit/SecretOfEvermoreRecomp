/*
 * $8E:A51D ring_bazooka_ammo_loop, RTS, 16-bit A, 16-bit X and Y.
 * The bazooka ammo ring's loop.
 *
 * Runs the bazooka ammo ring while it is open: shows the selected item's name, the ammo counts, and on confirm selects
 * the ammo (weapon records by ammo at `$C4:388E`).
 *
 * Drafted from the asm by tools/c-to-rom/draft.mts; the description is the knowledge entry's (confirmed).
 */
#include "soe.h"
#include "soe_ram.h"

SOE_ENTRY_DB(ring_bazooka_ammo_loop, 0x8EAE85, 0x8CAF2B, 0x8C9E03, 0x8CA3AF, 0x8EADBC, 0x8E91EF)

SOE_BIND(ring_bazooka_ammo_loop, 0x8EA51D, RTS)
{
    uint16_t saved_x;
    uint16_t before;

    for (;;) {
        SOE_AT_LOOP(0xA51D, r);
        soe_call_rtl(0x8EAE85u, r);   /* ring_menu_close_and_restore_screen */
        r->y = 0x034Du;
        soe_nz16(r, r->y);
        soe_call_rtl(0x8CAF2Bu, r);   /* window_tilemap_buffer_init */
        r->y = DP16(r, 0x95u);
        SOE_LOAD(0xA528, r->y);
        soe_carry(r, false);
        r->a = soe_adc16(r, (uint16_t)(ABSI16(r, 0x0002u, r->y) << 1), 4u);
        r->y = r->a;
        SOE_LOAD(0xA532, r->y);
        r->x = ABSI16(r, DP16(r, 0x95u), r->y);
        SOE_LOAD(0xA535, r->x);
        r->x = ROM16(0x8E8000u + r->x);
        SOE_LOAD(0xA53A, r->x);
        saved_x = r->x;
        SOE_AT(0xA53F);
        SOE_PUSH(0xA53F, saved_x);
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
        SOE_LOAD(0xA55E, r->x);
        r->a = LONG16(0x8E0006u + r->x);
        before = r->a;
        r->x = before >> 1;
        SOE_LOAD(0xA564, r->x);
        DP16(r, 0x02u) = RAM16(AMMO_THUNDER_BALL_ADDR + r->x) & 0x00FFu;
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
        ABS16(r, WINDOW_DESCRIPTOR_0_ADDR + 0x12u) |= 0x0020u;
        r->x = ABS16(r, EQUIPPED_WEAPON_ADDR);
        SOE_LOAD(0xA58B, r->x);
        soe_cmp16(r, r->x, 0x001Au);
        if (r->x == 0x001Au) {
            SOE_AT(0xA593);
            DP16(r, 0x12u) = r->x;
            soe_carry(r, false);
            r->a = soe_adc16(r, RAM16(AMMO_SELECTED_TYPE_ADDR) & 0x00FFu, DP16(r, 0x12u));
            r->x = r->a;
            SOE_LOAD(0xA59F, r->x);
        }
        SOE_AT(0xA5A0);
        r->x = ROM16(0xC43874u + r->x);
        SOE_LOAD(0xA5A4, r->x);
        DP16(r, 0x02u) = ROM16(0xC40000u + r->x);
        DP16(r, 0x04u) = 0u;
        DP16(r, 0x22u) = 0x2FF4u;
        DP16(r, 0x24u) = 0x007Eu;
        r->a = 0x007Eu;
        soe_nz16(r, r->a);
        soe_call_rtl(0x80B21Fu, r);   /* format_32bit_integer_to_decimal_ascii */
        LONG16(SOE_DPPTR(r, 0x22u) + r->y) = 0x005Eu;
        soe_carry(r, false);
        r->a = soe_adc16(r, r->y, DP16(r, 0x22u));
        SOE_AT(0xA5C5);
        DP16(r, 0x22u) = (uint16_t)(r->a + 1u);
        r->x = LONG16(0x8E0006u + saved_x);
        SOE_LOAD(0xA5CC, r->x);
        r->x = ROM16(0xC4388Eu + r->x);
        SOE_LOAD(0xA5D1, r->x);
        r->a = ROM16(0xC40000u + r->x);
        DP16(r, 0x02u) = r->a;
        DP16(r, 0x04u) = 0u;
        soe_nz16(r, r->a);
        soe_call_rtl(0x80B21Fu, r);   /* format_32bit_integer_to_decimal_ascii */
        DP16(r, 0x22u) = 0x2FF4u;
        r->a = 0x2FF4u;
        r->y = 0x034Du;
        soe_nz16(r, r->y);
        soe_call_rtl(0x8C9E03u, r);   /* dialogue_format_and_append_line */
        soe_bit_imm(r, ABS16(r, WINDOW_DESCRIPTOR_0_ADDR + 0x12u), 0x0020u);
        ABS16(r, WINDOW_DESCRIPTOR_0_ADDR + 0x12u) &= (uint16_t)~0x0020u;
        r->a = 0x0020u;
        r->p = (uint8_t)((r->p & ~SOE_N) | ((int16_t)r->a < 0 ? SOE_N : 0));
        soe_call_rts(0x8EADBCu, r);   /* shop_dialogue_prompt_joypad_wait_and_sfx */
        if (r->p & SOE_C) {
            SOE_AT(0xA5F8);
            soe_bit_imm(r, r->a, 0x0040u);
            if ((r->a & 0x0040u) == 0) {
                SOE_AT(0xA605);
                return;
            }
            SOE_AT(0xA5FD);
            soe_call_rts(0x8E91EFu, r);   /* ring_menu_equip_item_and_confirm */
            if (r->p & SOE_C) {
                SOE_AT(0xA605);
                return;
            }
            SOE_AT(0xA602);
        } else {
            SOE_AT(0xA5F5);
        }
    }
}
