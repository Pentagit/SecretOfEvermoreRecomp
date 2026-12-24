/*
 * $8D:CEC2 ring_menu_erase_description_box_window, RTL, 16-bit A, 16-bit X and Y.
 * Clear ring menu item description text window region.
 *
 * Clears the item description text sub-window in weapon/item menus. Reads menu descriptor from `$0B3B` (fallback `$08`).
 * Looks up coordinate parameters from `$8D:CF06,X` and `$8D:CF10,X` (X=1, Y, W=30, H) and jumps to window clear routine
 * `func_8CB6C5` (`$8C:B6C5`).
 *
 * Drafted from the asm by tools/c-to-rom/draft.mts; the description is the knowledge entry's (confirmed).
 */
#include "soe.h"
#include "soe_ram.h"

SOE_ENTRY_DB(ring_menu_erase_description_box_window, 0x8CB6C5)

SOE_BIND(ring_menu_erase_description_box_window, 0x8DCEC2, RTL)
{
    SOE_AT(0xCEC2);
    r->x = ABS16(r, ACTIVE_SAVE_SLOT_ADDR);
    SOE_LOAD(0xCEC2, r->x);
    if ((int16_t)r->x < 0) {
        SOE_AT(0xCEC7);
        r->x = 8u;
    }
    SOE_AT(0xCECA);
    DP16(r, 0x02u) = 1u;
    DP16(r, 0x04u) = ROM16(0x8DCF06u + r->x);
    DP16(r, 0x06u) = 0x001Eu;
    r->a = ROM16(0x8DCF10u + r->x);
    DP16(r, 0x08u) = r->a;
    soe_nz16(r, r->a);
    soe_call_rtl(0x8CB6C5u, r);   /* menu_selection_cursor_card_border_stamp */
}
