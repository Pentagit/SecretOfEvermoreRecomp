/*
 * $8D:88BD ring_menu_draw_weapon_submenu_cursor, RTL, 16-bit A, 16-bit X and Y.
 * Render weapon ring submenu cursor reticle and highlight sprites to OAM.
 *
 * Renders the weapon ring submenu cursor reticle and highlight markers into OAM. Draws primary reticle sprite `$CC39FB`
 * at screen position (160, 14) with priority `$38` via `direct_sprite_draw_oam` (`$80:9033`), then draws companion
 * highlight marker `$CC3995` at (210, 14).
 *
 * Drafted from the asm by tools/c-to-rom/draft.mts; the description is the knowledge entry's (confirmed).
 */
#include "soe.h"
#include "soe_ram.h"

SOE_ENTRY_DB(ring_menu_draw_weapon_submenu_cursor, 0x809033)

SOE_BIND(ring_menu_draw_weapon_submenu_cursor, 0x8D88BD, RTL)
{
    SOE_AT(0x88BD);
    DP16(r, 0x26u) = 0x39FBu;
    DP16(r, 0x28u) = 0x00CCu;
    DP16(r, 0x06u) = 0x0038u;
    DP16(r, 0x02u) = 0x00A0u;
    DP16(r, 0x04u) = 0x000Eu;
    r->a = 0x000Eu;
    soe_nz16(r, r->a);
    soe_call_rtl(0x809033u, r);   /* direct_sprite_draw_oam */
    DP16(r, 0x26u) = 0x3995u;
    DP16(r, 0x28u) = 0x00CCu;
    DP16(r, 0x06u) = 0x0038u;
    DP16(r, 0x02u) = 0x00D2u;
    DP16(r, 0x04u) = 0x000Eu;
    r->a = 0x000Eu;
    soe_nz16(r, r->a);
    soe_call_rtl(0x809033u, r);   /* direct_sprite_draw_oam */
}
