/*
 * $8E:A456 ring_weapons_loop, RTS, 16-bit A, 16-bit X and Y.
 * The weapons ring's loop.
 *
 * Runs the weapons ring while it is open: shows the selected item's name, its level from the weapon records
 * (`$C4:3874`), and on confirm equips the weapon.
 *
 * Drafted from the asm by tools/c-to-rom/draft.mts; the description is the knowledge entry's (confirmed).
 */
#include "soe.h"
#include "soe_ram.h"

SOE_ENTRY_DB(ring_weapons_loop, 0x8EAE85, 0x8CAF2B, 0x8C9E03, 0x8EADBC, 0x8E91AC)

SOE_BIND(ring_weapons_loop, 0x8EA456, RTS)
{
    uint16_t saved_x;
    uint16_t saved_a;
    bool kept;

    for (;;) {
        SOE_AT_LOOP(0xA456, r);
        soe_call_rtl(0x8EAE85u, r);   /* ring_menu_close_and_restore_screen */
        r->y = 0x034Du;
        soe_nz16(r, r->y);
        soe_call_rtl(0x8CAF2Bu, r);   /* window_tilemap_buffer_init */
        r->y = DP16(r, 0x95u);
        SOE_LOAD(0xA461, r->y);
        soe_carry(r, false);
        r->a = soe_adc16(r, (uint16_t)(ABSI16(r, 0x0002u, r->y) << 1), 4u);
        r->y = r->a;
        SOE_LOAD(0xA46B, r->y);
        r->x = ABSI16(r, DP16(r, 0x95u), r->y);
        SOE_LOAD(0xA46E, r->x);
        r->x = ROM16(0x8E8000u + r->x);
        SOE_LOAD(0xA473, r->x);
        saved_x = r->x;
        SOE_AT(0xA478);
        SOE_PUSH(0xA478, saved_x);
        DP16(r, 0x22u) = LONG16(0x8E0000u + r->x);
        DP16(r, 0x24u) = 0x00C4u;
        r->a = 0x00C4u;
        r->y = 0x034Du;
        soe_nz16(r, r->y);
        soe_call_rtl(0x8C9E03u, r);   /* dialogue_format_and_append_line */
        ABS16(r, WINDOW_DESCRIPTOR_0_ADDR + 0x12u) |= 0x0020u;
        r->x = saved_x;
        SOE_LOAD(0xA48F, r->x);
        soe_cmp16(r, LONG16(0x8E0006u + r->x), 0x001Au);
        if (LONG16(0x8E0006u + r->x) != 0x001Au) {
            SOE_AT(0xA49A);
            r->x = ABS16(r, EQUIPPED_WEAPON_ADDR);
            SOE_LOAD(0xA49A, r->x);
            r->x = ROM16(0xC43874u + r->x);
            SOE_LOAD(0xA4A1, r->x);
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
            SOE_AT(0xA4C2);
            DP16(r, 0x22u) = (uint16_t)(r->a + 1u);
            r->x = saved_x;
            SOE_LOAD(0xA4C6, r->x);
            r->x = LONG16(0x8E0006u + r->x);
            SOE_LOAD(0xA4CB, r->x);
            r->x = ROM16(0xC43874u + r->x);
            SOE_LOAD(0xA4D0, r->x);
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
        }
        SOE_AT(0xA4E9);
        ABS16(r, WINDOW_DESCRIPTOR_0_ADDR + 0x12u) &= (uint16_t)~0x0020u;
        r->a = LONG16(0x8E0006u + saved_x);
        r->x = saved_x;
        soe_cmp16(r, r->a, 0x001Au);
        if (r->a == 0x001Au) {
            SOE_AT(0xA4F9);
            soe_bit_imm(r, ABS16(r, RING_MENU_CATEGORY_INDEX_ADDR), 2u);
            ABS16(r, RING_MENU_CATEGORY_INDEX_ADDR) &= (uint16_t)~2u;
            r->a = 2u;
            r->p = (uint8_t)((r->p & ~SOE_N) | ((int16_t)r->a < 0 ? SOE_N : 0));
        }
        SOE_AT(0xA4FF);
        soe_call_rts(0x8EADBCu, r);   /* shop_dialogue_prompt_joypad_wait_and_sfx */
        saved_a = r->a;
        ABS16(r, RING_MENU_CATEGORY_INDEX_ADDR) |= 2u;
        r->a = saved_a;
        kept = r->p & SOE_C;
        soe_nz16(r, r->a);
        if (kept) {
            SOE_AT(0xA50F);
            soe_bit_imm(r, r->a, 0x0040u);
            if ((r->a & 0x0040u) == 0) {
                SOE_AT(0xA51C);
                return;
            }
            SOE_AT(0xA514);
            soe_call_rts(0x8E91ACu, r);   /* ring_weapons_choose */
            if (r->p & SOE_C) {
                SOE_AT(0xA51C);
                return;
            }
            SOE_AT(0xA519);
        } else {
            SOE_AT(0xA50C);
        }
    }
}
