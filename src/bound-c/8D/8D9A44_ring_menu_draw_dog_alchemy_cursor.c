/*
 * $8D:9A44 ring_menu_draw_dog_alchemy_cursor, RTL, 16-bit A, 16-bit X and Y.
 * Render Dog alchemy formula ring menu cursor sprites to OAM.
 *
 * Renders Dog alchemy formula ring menu cursor sprites into OAM. Draws dog formula selection cursor `$CC3B33` at screen
 * position (144, 14) via `direct_sprite_draw_oam` (`$80:9033`), followed by submenu indicator `$CC3995` at (210, 14).
 *
 * Drafted from the asm by tools/c-to-rom/draft.mts; the description is the knowledge entry's (confirmed).
 */
#include "soe.h"
#include "soe_ram.h"

SOE_ENTRY_DB(ring_menu_draw_dog_alchemy_cursor, 0x809033)

SOE_BIND(ring_menu_draw_dog_alchemy_cursor, 0x8D9A44, RTL)
{
    SOE_AT(0x9A44);
    DP16(r, 0x26u) = 0x3B33u;
    DP16(r, 0x28u) = 0x00CCu;
    DP16(r, 0x06u) = 0x0038u;
    DP16(r, 0x02u) = 0x0090u;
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
