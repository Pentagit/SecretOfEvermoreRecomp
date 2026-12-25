/*
 * $8E:A6CC ring_alchemy_loop, RTS, 16-bit A, 16-bit X and Y.
 * The alchemy ring's loop.
 *
 * Runs the alchemy ring while it is open: shows the selected item's name, the formula's level and casts left ($91:CE38),
 * and on confirm runs `ALCHEMY_RING_ACTIONS` by the formula.
 *
 * Drafted from the asm by tools/c-to-rom/draft.mts; the description is the knowledge entry's (confirmed).
 */
#include "soe.h"
#include "soe_ram.h"

void strcpy_24bit_pointers_bind(soe_regs r);   /* $80:B149 */

SOE_ENTRY_DB(ring_alchemy_loop, 0x8EAE85, 0x8CAF2B, 0x8C9E03, 0x91CE38, 0x8EADBC)

SOE_BIND(ring_alchemy_loop, 0x8EA6CC, RTS)
{
    uint16_t saved_x;

    SOE_AT(0xA6CC);
    for (;;) {
        SOE_AT_LOOP(0xA6CD, r);
        soe_call_rtl(0x8EAE85u, r);   /* ring_menu_close_and_restore_screen */
        r->y = 0x034Du;
        soe_nz16(r, r->y);
        soe_call_rtl(0x8CAF2Bu, r);   /* window_tilemap_buffer_init */
        r->y = DP16(r, 0x95u);
        soe_carry(r, false);
        r->a = soe_adc16(r, (uint16_t)(ABSI16(r, 0x0002u, r->y) << 1), 4u);
        r->x = ABSI16(r, DP16(r, 0x95u), r->a);
        SOE_LOAD(0xA6E5, r->x);
        r->x = ROM16(0x8E8000u + r->x);
        SOE_LOAD(0xA6EA, r->x);
        saved_x = r->x;
        SOE_PUSH(0xA6EB, saved_x);
        DP16(r, 0x22u) = LONG16(0x8E0000u + r->x);
        DP16(r, 0x24u) = 0x00C4u;
        r->a = 0x00C4u;
        r->y = 0x034Du;
        soe_nz16(r, r->y);
        soe_call_rtl(0x8C9E03u, r);   /* dialogue_format_and_append_line */
        DP16(r, 0x26u) = 0xA774u;
        DP16(r, 0x28u) = 0x008Eu;
        DP16(r, 0x22u) = 0x2FF4u;
        DP16(r, 0x24u) = 0x007Eu;
        r->a = 0x007Eu;
        soe_nz16(r, r->a);
        strcpy_24bit_pointers_bind(soe_pass(r));
        DP16(r, 0x22u)++;
        DP16(r, 0x22u)++;
        r->a = LONG16(0x8E0006u + saved_x);
        r->x = saved_x;
        soe_nz16(r, r->a);
        soe_call_rtl(0x91CE38u, r);   /* alchemy_formula_calc_available_casts */
        DP16(r, 0x02u) = r->a;
        DP16(r, 0x04u) = 0u;
        soe_call_rtl(0x80B21Fu, r);   /* format_32bit_integer_to_decimal_ascii */
        DP16(r, 0x22u)--;
        DP16(r, 0x22u)--;
        soe_bit_imm(r, ABS16(r, WINDOW_DESCRIPTOR_0_ADDR + 0x12u), 0x0020u);
        ABS16(r, WINDOW_DESCRIPTOR_0_ADDR + 0x12u) |= 0x0020u;
        ABS16(r, WINDOW_DESCRIPTOR_0_ADDR) = 0u;
        r->a = 0x0020u;
        r->y = 0x034Du;
        r->p = (uint8_t)((r->p & ~SOE_N) | ((int16_t)r->a < 0 ? SOE_N : 0));
        soe_call_rtl(0x8C9E03u, r);   /* dialogue_format_and_append_line */
        soe_bit_imm(r, ABS16(r, WINDOW_DESCRIPTOR_0_ADDR + 0x12u), 0x0020u);
        ABS16(r, WINDOW_DESCRIPTOR_0_ADDR + 0x12u) &= (uint16_t)~0x0020u;
        r->a = 0x0020u;
        r->p = (uint8_t)((r->p & ~SOE_N) | ((int16_t)r->a < 0 ? SOE_N : 0));
        soe_call_rts(0x8EADBCu, r);   /* shop_dialogue_prompt_joypad_wait_and_sfx */
        if (r->p & SOE_C) {
            SOE_AT(0xA74D);
            soe_bit_imm(r, r->a, 0x0040u);
            if ((r->a & 0x0040u) == 0) {
                SOE_AT(0xA773);
                return;
            }
            SOE_AT(0xA752);
            r->a = DP16(r, 0x95u);
            soe_carry(r, false);
            r->y = r->a;
            r->a = soe_adc16(r, r->a, ABSI16(r, 0x0002u, r->a));
            r->a = soe_adc16(r, r->a, ABSI16(r, 0x0002u, r->y));
            r->x = ABSI16(r, 0x0004u, r->a);
            SOE_LOAD(0xA760, r->x);
            r->x = ROM16(0x8E8000u + r->x);
            SOE_LOAD(0xA765, r->x);
            r->y = r->a;
            r->a = LONG16(0x8E0006u + r->x);
            r->x = r->a;
            SOE_LOAD(0xA76A, r->x);
            soe_nz16(r, r->x);
            soe_call_rts(0x8E0000u | LONG16(0x8E0000u | (0xA777u + r->x)), r);
            if (r->p & SOE_C) {
                SOE_AT(0xA773);
                return;
            }
            SOE_AT(0xA770);
        } else {
            SOE_AT(0xA74A);
        }
    }
}
