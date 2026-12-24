/*
 * $8D:87B4 ring_menu_draw_weapon_stat_box_borders, RTL, 16-bit A, 16-bit X and Y.
 * Render weapon ring menu stat box frame border sprites to OAM.
 *
 * Renders weapon stat border sprites on weapon ring menu. Draws upper border corner sprite `$CC37B3` at (108, 60) with
 * priority `$30` via `direct_sprite_draw_oam` (`$80:9033`), then draws lower border at (108, 115).
 *
 * Drafted from the asm by tools/c-to-rom/draft.mts; the description is the knowledge entry's (confirmed).
 */
#include "soe.h"
#include "soe_ram.h"

SOE_ENTRY_DB(ring_menu_draw_weapon_stat_box_borders, 0x809033)

SOE_BIND(ring_menu_draw_weapon_stat_box_borders, 0x8D87B4, RTL)
{
    SOE_AT(0x87B4);
    DP16(r, 0x02u) = 0x006Cu;
    DP16(r, 0x04u) = 0x003Cu;
    DP16(r, 0x06u) = 0x0030u;
    DP16(r, 0x26u) = 0x37B3u;
    DP16(r, 0x28u) = 0x00CCu;
    r->a = 0x00CCu;
    soe_nz16(r, r->a);
    soe_call_rtl(0x809033u, r);   /* direct_sprite_draw_oam */
    DP16(r, 0x04u) = 0x0073u;
    r->a = 0x0073u;
    soe_nz16(r, r->a);
    soe_call_rtl(0x809033u, r);   /* direct_sprite_draw_oam */
}
