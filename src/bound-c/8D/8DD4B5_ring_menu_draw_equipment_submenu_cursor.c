/*
 * $8D:D4B5 ring_menu_draw_equipment_submenu_cursor, RTL, 16-bit A, 16-bit X and Y.
 * Render equipment ring submenu cursor reticle and indicator sprites to OAM.
 *
 * Renders equipment/armor ring submenu cursor sprites into OAM. Draws reticle `$CC39FB` at (160, 14) via
 * `direct_sprite_draw_oam` (`$80:9033`), followed by equipment indicator marker `$CC396C` at (210, 14).
 *
 * Drafted from the asm by tools/c-to-rom/draft.mts; the description is the knowledge entry's (confirmed).
 */
#include "soe.h"
#include "soe_ram.h"

SOE_ENTRY_DB(ring_menu_draw_equipment_submenu_cursor, 0x809033)

SOE_BIND(ring_menu_draw_equipment_submenu_cursor, 0x8DD4B5, RTL)
{
    SOE_AT(0xD4B5);
    DP16(r, 0x26u) = 0x39FBu;
    DP16(r, 0x28u) = 0x00CCu;
    DP16(r, 0x06u) = 0x0038u;
    DP16(r, 0x02u) = 0x00A0u;
    DP16(r, 0x04u) = 0x000Eu;
    r->a = 0x000Eu;
    soe_nz16(r, r->a);
    soe_call_rtl(0x809033u, r);   /* direct_sprite_draw_oam */
    DP16(r, 0x26u) = 0x396Cu;
    DP16(r, 0x28u) = 0x00CCu;
    DP16(r, 0x06u) = 0x0038u;
    DP16(r, 0x02u) = 0x00D2u;
    DP16(r, 0x04u) = 0x000Eu;
    r->a = 0x000Eu;
    soe_nz16(r, r->a);
    soe_call_rtl(0x809033u, r);   /* direct_sprite_draw_oam */
}
