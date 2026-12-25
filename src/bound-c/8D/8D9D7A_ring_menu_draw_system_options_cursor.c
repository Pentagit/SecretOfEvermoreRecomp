/*
 * $8D:9D7A ring_menu_draw_system_options_cursor, RTL, 16-bit A, 16-bit X and Y.
 * Render system options ring submenu cursor reticle sprites to OAM.
 *
 * Renders system options ring submenu cursor sprites into OAM. Commits first option reticle `$CC36D3` at (62, 82) with
 * priority `$3A` via `direct_sprite_draw_oam` (`$80:9033`), then commits companion marker `$CC3729` at (61, 119).
 *
 * Drafted from the asm by tools/c-to-rom/draft.mts; the description is the knowledge entry's (confirmed).
 */
#include "soe.h"
#include "soe_ram.h"

SOE_ENTRY_DB(ring_menu_draw_system_options_cursor, 0x809033)

SOE_BIND(ring_menu_draw_system_options_cursor, 0x8D9D7A, RTL)
{
    SOE_AT(0x9D7A);
    DP16(r, 0x26u) = 0x36D3u;
    DP16(r, 0x28u) = 0x00CCu;
    DP16(r, 0x02u) = 0x003Eu;
    DP16(r, 0x04u) = 0x0052u;
    DP16(r, 0x06u) = 0x003Au;
    r->a = 0x003Au;
    soe_nz16(r, r->a);
    soe_call_rtl(0x809033u, r);   /* direct_sprite_draw_oam */
    DP16(r, 0x26u) = 0x3729u;
    DP16(r, 0x28u) = 0x00CCu;
    DP16(r, 0x02u) = 0x003Du;
    DP16(r, 0x04u) = 0x0077u;
    DP16(r, 0x06u) = 0x003Au;
    r->a = 0x003Au;
    soe_nz16(r, r->a);
    soe_call_rtl(0x809033u, r);   /* direct_sprite_draw_oam */
}
