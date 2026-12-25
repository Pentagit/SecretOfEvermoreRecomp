/*
 * $8E:A3EB ring_options_loop, RTS, 16-bit A, 16-bit X and Y.
 * The options (Boy and Dog) ring's loop.
 *
 * Runs the options (Boy and Dog) ring while it is open: shows the selected item's name, and on confirm runs
 * `RING_OPTION_ACTIONS` by the item's index. `$8E:A3EA` (an `rts`) is the debug ring's loop.
 *
 * Drafted from the asm by tools/c-to-rom/draft.mts; the description is the knowledge entry's (confirmed).
 */
#include "soe.h"
#include "soe_ram.h"

SOE_ENTRY_DB(ring_options_loop, 0x8EAE85, 0x8CAF2B, 0x8C9E03, 0x8EADBC)

SOE_BIND(ring_options_loop, 0x8EA3EB, RTS)
{
    for (;;) {
        SOE_AT_LOOP(0xA3EB, r);
        soe_call_rtl(0x8EAE85u, r);   /* ring_menu_close_and_restore_screen */
        r->y = 0x034Du;
        soe_nz16(r, r->y);
        soe_call_rtl(0x8CAF2Bu, r);   /* window_tilemap_buffer_init */
        r->y = DP16(r, 0x95u);
        soe_carry(r, false);
        r->a = soe_adc16(r, (uint16_t)(ABSI16(r, 0x0002u, r->y) << 1), 4u);
        r->x = ABSI16(r, DP16(r, 0x95u), r->a);
        SOE_LOAD(0xA403, r->x);
        r->x = ROM16(0x8E8000u + r->x);
        SOE_LOAD(0xA408, r->x);
        DP16(r, 0x22u) = LONG16(0x8E0000u + r->x);
        DP16(r, 0x24u) = 0x00C4u;
        r->a = 0x00C4u;
        r->y = 0x034Du;
        soe_nz16(r, r->y);
        soe_call_rtl(0x8C9E03u, r);   /* dialogue_format_and_append_line */
        soe_call_rts(0x8EADBCu, r);   /* shop_dialogue_prompt_joypad_wait_and_sfx */
        if (r->p & SOE_C) {
            SOE_AT(0xA420);
            soe_bit_imm(r, r->a, 0x0040u);
            if ((r->a & 0x0040u) == 0) {
                SOE_AT(0xA443);
                return;
            }
            SOE_AT(0xA425);
            r->a = DP16(r, 0x95u);
            soe_carry(r, false);
            r->y = r->a;
            r->a = soe_adc16(r, r->a, ABSI16(r, 0x0002u, r->a));
            r->a = soe_adc16(r, r->a, ABSI16(r, 0x0002u, r->y));
            r->x = ABSI16(r, 0x0004u, r->a);
            SOE_LOAD(0xA433, r->x);
            r->x = ROM16(0x8E8000u + r->x);
            SOE_LOAD(0xA438, r->x);
            r->y = r->a;
            r->a = LONG16(0x8E0006u + r->x);
            r->x = r->a;
            SOE_LOAD(0xA43D, r->x);
            soe_nz16(r, r->x);
            soe_call_rts(0x8E0000u | LONG16(0x8E0000u | (0xA444u + r->x)), r);
            if (r->p & SOE_C) {
                SOE_AT(0xA443);
                return;
            }
        }
    }
}
