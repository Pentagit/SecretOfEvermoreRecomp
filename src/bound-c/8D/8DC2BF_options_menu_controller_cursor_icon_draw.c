/*
 * $8D:C2BF options_menu_controller_cursor_icon_draw, RTS, 16-bit A, 16-bit X and Y.
 * Renders the button selection cursor sprite in the Options Menu controller configuration screen.
 *
 * Low confidence — Renders the button selection cursor sprite in the Options Menu controller configuration screen.
 *
 * Drafted from the asm by tools/c-to-rom/draft.mts; the description is the knowledge entry's (guess).
 */
#include "soe.h"
#include "soe_ram.h"

SOE_ENTRY_DB(options_menu_controller_cursor_icon_draw, 0x809033)

SOE_BIND(options_menu_controller_cursor_icon_draw, 0x8DC2BF, RTS)
{
    uint16_t saved_x;

    SOE_AT(0xC2BF);
    ABS16(r, SAVE_PROMPT_YES_NO_SELECTION_ADDR) = 0x0026u;
    ABS16(r, ALCHEMY_MENU_PAGE_INDEX_ADDR) = 0x002Cu;
    r->a = 0x002Cu;
    r->x = 0x0015u;
    soe_nz16(r, r->x);
    do {
        SOE_AT_LOOP(0xC2CE, r);
        r->a = RAM16(ING_QTY_WAX_ADDR + r->x) & 0x00FFu;
        if (r->a != 0) {
            SOE_AT(0xC2D7);
            saved_x = r->x;
            SOE_PUSH(0xC2D7, saved_x);
            DP16(r, 0x12u) = r->x;
            soe_carry(r, false);
            r->a = soe_adc16(r, (uint16_t)(r->x << 1), DP16(r, 0x12u));
            r->x = r->a;
            SOE_LOAD(0xC2DF, r->x);
            DP16(r, 0x04u) = ABS16(r, ALCHEMY_MENU_PAGE_INDEX_ADDR);
            r->a = ABS16(r, SAVE_PROMPT_YES_NO_SELECTION_ADDR);
            DP16(r, 0x02u) = r->a;
            soe_cmp16(r, r->a, 0x0026u);
            if (r->a == 0x0026u) {
                SOE_AT(0xC301);
                ABS16(r, SAVE_PROMPT_YES_NO_SELECTION_ADDR) = 0x0097u;
            } else {
                SOE_AT(0xC2EF);
                ABS16(r, SAVE_PROMPT_YES_NO_SELECTION_ADDR) = 0x0026u;
                soe_carry(r, false);
                r->a = soe_adc16(r, ABS16(r, ALCHEMY_MENU_PAGE_INDEX_ADDR), 0x000Eu);
                ABS16(r, ALCHEMY_MENU_PAGE_INDEX_ADDR) = r->a;
            }
            SOE_AT(0xC307);
            DP16(r, 0x26u) = ROM16(0xC45CC7u + r->x);
            DP16(r, 0x27u) = ROM16(0xC45CC8u + r->x);
            DP16(r, 0x06u) = 0x0036u;
            r->a = 0x0036u;
            soe_nz16(r, r->a);
            soe_call_rtl(0x809033u, r);   /* direct_sprite_draw_oam */
            r->x = saved_x;
        }
        SOE_AT(0xC31D);
        r->x--;
        soe_nz16(r, r->x);
    } while ((int16_t)r->x >= 0);
    SOE_AT(0xC320);
}
