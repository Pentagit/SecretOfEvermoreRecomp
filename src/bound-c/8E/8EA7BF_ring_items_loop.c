/*
 * $8E:A7BF ring_items_loop, RTS, 16-bit A, 16-bit X and Y.
 * The items ring's loop.
 *
 * Runs the items ring while it is open: shows the selected item's name, the count held, and on confirm runs
 * `ITEM_RING_ACTIONS` by the item's index.
 *
 * Drafted from the asm by tools/c-to-rom/draft.mts; the description is the knowledge entry's (confirmed).
 */
#include "soe.h"
#include "soe_ram.h"

void strcpy_24bit_pointers_bind(soe_regs r);   /* $80:B149 */

SOE_ENTRY_DB(ring_items_loop, 0x8EAE85, 0x8CAF2B, 0x8C9E03, 0x8EADBC)

SOE_BIND(ring_items_loop, 0x8EA7BF, RTS)
{
    uint16_t saved_x;
    uint16_t before;

    for (;;) {
        SOE_AT_LOOP(0xA7BF, r);
        soe_call_rtl(0x8EAE85u, r);   /* ring_menu_close_and_restore_screen */
        r->y = 0x034Du;
        soe_nz16(r, r->y);
        soe_call_rtl(0x8CAF2Bu, r);   /* window_tilemap_buffer_init */
        r->y = DP16(r, 0x95u);
        soe_carry(r, false);
        r->a = soe_adc16(r, (uint16_t)(ABSI16(r, 0x0002u, r->y) << 1), 4u);
        r->x = ABSI16(r, DP16(r, 0x95u), r->a);
        SOE_LOAD(0xA7D7, r->x);
        r->x = ROM16(0x8E8000u + r->x);
        SOE_LOAD(0xA7DC, r->x);
        saved_x = r->x;
        SOE_PUSH(0xA7DD, saved_x);
        DP16(r, 0x22u) = LONG16(0x8E0000u + r->x);
        DP16(r, 0x24u) = 0x00C4u;
        r->a = 0x00C4u;
        r->y = 0x034Du;
        soe_nz16(r, r->y);
        soe_call_rtl(0x8C9E03u, r);   /* dialogue_format_and_append_line */
        DP16(r, 0x26u) = 0xA870u;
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
        soe_cmp16(r, r->a, 8u);
        if (r->a != 8u) {
            SOE_AT(0xA816);
            r->x = r->a;
            SOE_LOAD(0xA816, r->x);
            r->a = RAM16(ITEM_QTY_PETALS_ADDR + r->x) & 0x00FFu;
            DP16(r, 0x02u) = r->a;
            DP16(r, 0x04u) = 0u;
            soe_nz16(r, r->a);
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
        }
        SOE_AT(0xA840);
        soe_call_rts(0x8EADBCu, r);   /* shop_dialogue_prompt_joypad_wait_and_sfx */
        if (r->p & SOE_C) {
            SOE_AT(0xA848);
            soe_bit_imm(r, r->a, 0x0040u);
            if ((r->a & 0x0040u) == 0) {
                SOE_AT(0xA86F);
                return;
            }
            SOE_AT(0xA84D);
            r->a = DP16(r, 0x95u);
            soe_carry(r, false);
            r->y = r->a;
            r->a = soe_adc16(r, r->a, ABSI16(r, 0x0002u, r->a));
            r->a = soe_adc16(r, r->a, ABSI16(r, 0x0002u, r->y));
            r->x = ABSI16(r, 0x0004u, r->a);
            SOE_LOAD(0xA85B, r->x);
            r->x = ROM16(0x8E8000u + r->x);
            SOE_LOAD(0xA860, r->x);
            r->y = r->a;
            r->a = LONG16(0x8E0006u + r->x);
            before = r->a;
            r->a = (uint16_t)(before << 1);
            r->x = r->a;
            SOE_LOAD(0xA866, r->x);
            soe_nz16(r, r->x);
            soe_carry(r, (before & 0x8000u) != 0);
            soe_call_rts(0x8E0000u | LONG16(0x8E0000u | (0xA873u + r->x)), r);
            if (r->p & SOE_C) {
                SOE_AT(0xA86F);
                return;
            }
            SOE_AT(0xA86C);
        } else {
            SOE_AT(0xA845);
        }
    }
}
