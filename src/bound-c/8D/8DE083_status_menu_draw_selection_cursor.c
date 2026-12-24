/*
 * $8D:E083 status_menu_draw_selection_cursor, RTL, 16-bit A, 16-bit X and Y.
 * Render selection cursor reticle sprite on status menu screen.
 *
 * Draws status screen selection cursor indicator sprite. Fetches cursor sprite `$CC36B9`, sets priority `$30`,
 * horizontal position `X = 183`, and looks up vertical Y position from table `$8D:E0A5` indexed by selection `$0D0D`.
 * Draws via `direct_sprite_draw_oam` (`$80:9033`).
 *
 * Drafted from the asm by tools/c-to-rom/draft.mts; the description is the knowledge entry's (confirmed).
 */
#include "soe.h"
#include "soe_ram.h"

SOE_ENTRY_DB(status_menu_draw_selection_cursor, 0x809033)

SOE_BIND(status_menu_draw_selection_cursor, 0x8DE083, RTL)
{
    SOE_AT(0xE083);
    DP16(r, 0x26u) = 0x36B9u;
    DP16(r, 0x28u) = 0x00CCu;
    DP16(r, 0x06u) = 0x0030u;
    r->x = ABS16(r, SAVE_PROMPT_YES_NO_SELECTION_ADDR);
    SOE_LOAD(0xE092, r->x);
    DP16(r, 0x02u) = 0x00B7u;
    r->a = ROM16(0x8DE0A5u + r->x);
    DP16(r, 0x04u) = r->a;
    soe_nz16(r, r->a);
    soe_call_rtl(0x809033u, r);   /* direct_sprite_draw_oam */
}
