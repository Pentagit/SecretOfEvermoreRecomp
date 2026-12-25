/*
 * $8E:A606 ring_armour_loop, RTS, 16-bit A, 16-bit X and Y.
 * The armour (body, helm, gloves, collar) ring's loop.
 *
 * Runs the armour (body, helm, gloves, collar) ring while it is open: shows the selected item's name, the armour's
 * values from `$C4:3894`, and on confirm equips it.
 *
 * Drafted from the asm by tools/c-to-rom/draft.mts; the description is the knowledge entry's (confirmed).
 */
#include "soe.h"
#include "soe_ram.h"

SOE_ENTRY_DB(ring_armour_loop, 0x8EAE85, 0x8CAF2B, 0x8C9E03, 0x8EADBC, 0x8E922B)

SOE_BIND(ring_armour_loop, 0x8EA606, RTS)
{
    uint16_t saved_x;

    for (;;) {
        SOE_AT_LOOP(0xA606, r);
        soe_call_rtl(0x8EAE85u, r);   /* ring_menu_close_and_restore_screen */
        r->y = 0x034Du;
        soe_nz16(r, r->y);
        soe_call_rtl(0x8CAF2Bu, r);   /* window_tilemap_buffer_init */
        r->y = DP16(r, 0x95u);
        SOE_LOAD(0xA611, r->y);
        soe_carry(r, false);
        r->a = soe_adc16(r, (uint16_t)(ABSI16(r, 0x0002u, r->y) << 1), 4u);
        r->y = r->a;
        SOE_LOAD(0xA61B, r->y);
        r->x = ABSI16(r, DP16(r, 0x95u), r->y);
        SOE_LOAD(0xA61E, r->x);
        r->x = ROM16(0x8E8000u + r->x);
        SOE_LOAD(0xA623, r->x);
        saved_x = r->x;
        SOE_AT(0xA628);
        SOE_PUSH(0xA628, saved_x);
        DP16(r, 0x22u) = LONG16(0x8E0000u + r->x);
        DP16(r, 0x24u) = 0x00C4u;
        r->a = 0x00C4u;
        r->y = 0x034Du;
        soe_nz16(r, r->y);
        soe_call_rtl(0x8C9E03u, r);   /* dialogue_format_and_append_line */
        ABS16(r, WINDOW_DESCRIPTOR_0_ADDR + 0x12u) |= 0x0020u;
        r->x = saved_x;
        SOE_LOAD(0xA63F, r->x);
        r->a = LONG16(0x8E0006u + r->x);
        if ((int16_t)(r->a - 0x004Au) < 0) {
            SOE_AT(0xA64E);
            if ((int16_t)(r->a - 0x0032u) < 0) {
                SOE_AT(0xA658);
                if ((int16_t)(r->a - 0x001Au) < 0) {
                    SOE_AT(0xA662);
                    r->x = ABS16(r, EQUIPPED_ACCESSORY_ADDR);
                    SOE_LOAD(0xA662, r->x);
                } else {
                    SOE_AT(0xA65D);
                    r->x = ABS16(r, EQUIPPED_BRACERS_ADDR);
                    SOE_LOAD(0xA65D, r->x);
                }
            } else {
                SOE_AT(0xA653);
                r->x = ABS16(r, EQUIPPED_BODY_ARMOR_ADDR);
                SOE_LOAD(0xA653, r->x);
            }
        } else {
            SOE_AT(0xA649);
            r->x = ABS16(r, EQUIPPED_HELMET_ADDR);
            SOE_LOAD(0xA649, r->x);
        }
        SOE_AT(0xA665);
        r->a = r->d;
        soe_carry(r, true);
        if (r->x != 0) {
            SOE_AT(0xA66B);
            r->a = ROM16(0xC40002u + r->x);
        }
        SOE_AT(0xA66F);
        DP16(r, 0x02u) = r->a;
        DP16(r, 0x04u) = 0u;
        DP16(r, 0x22u) = 0x2FF4u;
        DP16(r, 0x24u) = 0x007Eu;
        r->a = 0x007Eu;
        soe_nz16(r, r->a);
        soe_call_rtl(0x80B21Fu, r);   /* format_32bit_integer_to_decimal_ascii */
        LONG16(SOE_DPPTR(r, 0x22u) + r->y) = 0x005Eu;
        soe_carry(r, false);
        r->a = soe_adc16(r, r->y, DP16(r, 0x22u));
        SOE_AT(0xA68B);
        DP16(r, 0x22u) = (uint16_t)(r->a + 1u);
        r->x = LONG16(0x8E0006u + saved_x);
        SOE_LOAD(0xA692, r->x);
        r->x = ROM16(0xC43894u + r->x);
        SOE_LOAD(0xA697, r->x);
        r->a = ROM16(0xC40002u + r->x);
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
            SOE_AT(0xA6BE);
            soe_bit_imm(r, r->a, 0x0040u);
            if ((r->a & 0x0040u) == 0) {
                SOE_AT(0xA6CB);
                return;
            }
            SOE_AT(0xA6C3);
            soe_call_rts(0x8E922Bu, r);   /* ring_menu_gear_toggle_equip */
            if (r->p & SOE_C) {
                SOE_AT(0xA6CB);
                return;
            }
            SOE_AT(0xA6C8);
        } else {
            SOE_AT(0xA6BB);
        }
    }
}
