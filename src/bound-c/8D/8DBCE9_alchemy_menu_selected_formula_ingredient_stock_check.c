/*
 * $8D:BCE9 alchemy_menu_selected_formula_ingredient_stock_check, RTL, 16-bit A, 16-bit X and Y.
 * Checks player inventory stocks for ingredients of the highlighted formula in the Alchemy Ring Menu.
 *
 * Low confidence — Checks player inventory stocks for ingredients of the highlighted formula in the Alchemy Ring Menu.
 *
 * Drafted from the asm by tools/c-to-rom/draft.mts; the description is the knowledge entry's (guess).
 */
#include "soe.h"
#include "soe_ram.h"

#define RDMPYL      0x4216u
#define WRMPYA      0x4202u

SOE_ENTRY_DB(alchemy_menu_selected_formula_ingredient_stock_check, 0x809033)

SOE_BIND(alchemy_menu_selected_formula_ingredient_stock_check, 0x8DBCE9, RTL)
{
    uint16_t io_value;

    SOE_AT(0xBCE9);
    r->a = ((uint16_t)(ABS16(r, RING_MENU_CALLER_CHAR_INDEX_ADDR) - ABS16(r, ALCHEMY_MENU_PAGE_INDEX_ADDR)) >> 1) | 0x0D00u;
    soe_db_write16(r, WRMPYA, r->a);
    io_value = soe_db_read16(r, RDMPYL);
    ABS16(r, SAVE_PROMPT_YES_NO_SELECTION_ADDR) = (uint16_t)(4u + io_value);
    DP16(r, 0x26u) = 0x36B9u;
    DP16(r, 0x28u) = 0x00CCu;
    DP16(r, 0x02u) = 0x000Eu;
    soe_carry(r, false);
    r->a = soe_adc16(r, ABS16(r, SAVE_PROMPT_YES_NO_SELECTION_ADDR), 0x0028u);
    DP16(r, 0x04u) = r->a;
    DP16(r, 0x06u) = 0x0030u;
    r->a = 0x0030u;
    soe_nz16(r, r->a);
    soe_call_rtl(0x809033u, r);   /* direct_sprite_draw_oam */
    if (ABS16(r, ALCHEMY_MENU_PAGE_INDEX_ADDR) != 0) {
        SOE_AT(0xBD27);
        DP16(r, 0x02u) = 0x005Fu;
        DP16(r, 0x04u) = 0x0026u;
        DP16(r, 0x06u) = 0x0030u;
        DP16(r, 0x26u) = 0x36C5u;
        DP16(r, 0x28u) = 0x00CCu;
        r->a = 0x00CCu;
        soe_nz16(r, r->a);
        soe_call_rtl(0x809033u, r);   /* direct_sprite_draw_oam */
    }
    SOE_AT(0xBD44);
    soe_carry(r, true);
    r->a = soe_sbc16(r, ABS16(r, ALCHEMY_MENU_SCROLL_OFFSET_ADDR), 0x0014u);
    soe_cmp16(r, r->a, ABS16(r, ALCHEMY_MENU_PAGE_INDEX_ADDR));
    if (r->a == ABS16(r, ALCHEMY_MENU_PAGE_INDEX_ADDR)) {
        SOE_AT(0xBD6F);
        return;
    }
    SOE_AT(0xBD50);
    if (r->p & SOE_N) {
        SOE_AT(0xBD6F);
        return;
    }
    SOE_AT(0xBD52);
    DP16(r, 0x02u) = 0x005Fu;
    DP16(r, 0x04u) = 0x00AEu;
    DP16(r, 0x06u) = 0x0030u;
    DP16(r, 0x26u) = 0x36CCu;
    DP16(r, 0x28u) = 0x00CCu;
    r->a = 0x00CCu;
    soe_nz16(r, r->a);
    soe_call_rtl(0x809033u, r);   /* direct_sprite_draw_oam */
    SOE_AT(0xBD6F);
}
