/*
 * $8D:D932 equip_menu_draw_armor_header_icon, RTL, 16-bit A, 16-bit X and Y.
 * Render equipment / armor menu banner marker sprite to OAM.
 *
 * Renders equipment / armor menu top banner marker sprite. Draws sprite `$CC3995` at (210, 14) with priority `$38` via
 * `direct_sprite_draw_oam` (`$80:9033`).
 *
 * Drafted from the asm by tools/c-to-rom/draft.mts; the description is the knowledge entry's (confirmed).
 */
#include "soe.h"
#include "soe_ram.h"

SOE_ENTRY_DB(equip_menu_draw_armor_header_icon, 0x809033)

SOE_BIND(equip_menu_draw_armor_header_icon, 0x8DD932, RTL)
{
    SOE_AT(0xD932);
    DP16(r, 0x26u) = 0x3995u;
    DP16(r, 0x28u) = 0x00CCu;
    DP16(r, 0x06u) = 0x0038u;
    DP16(r, 0x02u) = 0x00D2u;
    DP16(r, 0x04u) = 0x000Eu;
    r->a = 0x000Eu;
    soe_nz16(r, r->a);
    soe_call_rtl(0x809033u, r);   /* direct_sprite_draw_oam */
}
