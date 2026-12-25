/*
 * $8C:C2C7 alchemy_menu_draw_selection_marker, RTL, 16-bit A, 16-bit X and Y.
 * Render formula selection reticle marker sprite on alchemy list.
 *
 * Renders selection reticle marker sprite on alchemy formula list. Loads reticle sprite descriptor `$CC36B9`, sets
 * priority `$34`, looks up horizontal X position from table `$8C:C2E9,X` and vertical Y from `$8C:C30D,X` based on
 * selection `$0D0D`, and commits via `direct_sprite_draw_oam` (`$80:9033`).
 *
 * Drafted from the asm by tools/c-to-rom/draft.mts; the description is the knowledge entry's (confirmed).
 */
#include "soe.h"
#include "soe_ram.h"

SOE_ENTRY_DB(alchemy_menu_draw_selection_marker, 0x809033)

SOE_BIND(alchemy_menu_draw_selection_marker, 0x8CC2C7, RTL)
{
    SOE_AT(0xC2C7);
    DP16(r, 0x26u) = 0x36B9u;
    DP16(r, 0x28u) = 0x00CCu;
    DP16(r, 0x06u) = 0x0034u;
    r->x = ABS16(r, SAVE_PROMPT_YES_NO_SELECTION_ADDR);
    SOE_LOAD(0xC2D6, r->x);
    DP16(r, 0x02u) = ROM16(0x8CC2E9u + r->x);
    r->a = ROM16(0x8CC30Du + r->x);
    DP16(r, 0x04u) = r->a;
    soe_nz16(r, r->a);
    soe_call_rtl(0x809033u, r);   /* direct_sprite_draw_oam */
}
