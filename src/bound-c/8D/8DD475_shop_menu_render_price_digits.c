/*
 * $8D:D475 shop_menu_render_price_digits, RTL, 16-bit A, 16-bit X and Y.
 * Shop menu currency price number formatter.
 *
 * Formats and renders item prices in shop menus. Looks up price formatting parameters from `$8D:D4AD` indexed by
 * currency type `$0B3B`, sets screen position (X = 30, Y = 5), and dispatches numeric string renderer `$8C:B6C5`.
 *
 * Drafted from the asm by tools/c-to-rom/draft.mts; the description is the knowledge entry's (confirmed).
 */
#include "soe.h"
#include "soe_ram.h"

SOE_ENTRY_DB(shop_menu_render_price_digits, 0x8CB6C5)

SOE_BIND(shop_menu_render_price_digits, 0x8DD475, RTL)
{
    SOE_AT(0xD475);
    r->x = ABS16(r, ACTIVE_SAVE_SLOT_ADDR);
    SOE_LOAD(0xD475, r->x);
    DP16(r, 0x02u) = 1u;
    DP16(r, 0x04u) = ROM16(0x8DD4ADu + r->x);
    DP16(r, 0x06u) = 0x001Eu;
    DP16(r, 0x08u) = 5u;
    r->a = 5u;
    soe_nz16(r, r->a);
    soe_call_rtl(0x8CB6C5u, r);   /* menu_selection_cursor_card_border_stamp */
}
