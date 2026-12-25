/*
 * $8D:9F1C ring_menu_render_item_description, RTL, 16-bit A, 16-bit X and Y.
 * Ring menu item description window and text formatter.
 *
 * Initializes the description sub-window (`$0409`) for ring menus via `$8C:AF2B`, looks up the item description text
 * pointer from table `$8D:9FB2` using active ring item `$0B21`, and formats the text into VRAM via
 * `dialogue_format_and_append_line` (`$8C:9E03`).
 *
 * Drafted from the asm by tools/c-to-rom/draft.mts; the description is the knowledge entry's (confirmed).
 */
#include "soe.h"
#include "soe_ram.h"

SOE_ENTRY_DB(ring_menu_render_item_description, 0x8CAF2B, 0x8C9E03)

SOE_BIND(ring_menu_render_item_description, 0x8D9F1C, RTL)
{
    SOE_AT(0x9F1C);
    r->y = 0x0409u;
    soe_nz16(r, r->y);
    soe_call_rtl(0x8CAF2Bu, r);   /* window_tilemap_buffer_init */
    DP16(r, 0x24u) = 0x008Du;
    r->x = ABS16(r, CONTROL_CONFIGURATION_ADDR);
    SOE_LOAD(0x9F28, r->x);
    r->a = ROM16(0x8D9FB2u + r->x);
    DP16(r, 0x22u) = r->a;
    soe_nz16(r, r->a);
    soe_call_rtl(0x8C9E03u, r);   /* dialogue_format_and_append_line */
}
