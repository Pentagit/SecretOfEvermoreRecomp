/*
 * $8C:C2AA alchemy_menu_draw_title_header_icon, RTL, 16-bit A, 16-bit X and Y.
 * Render alchemy menu top banner header icon sprite to OAM.
 *
 * Renders alchemy formula menu header icon sprite. Commits sprite `$CC38FC` at screen coordinates (160, 14) with
 * priority `$32` via `direct_sprite_draw_oam` (`$80:9033`).
 *
 * Drafted from the asm by tools/c-to-rom/draft.mts; the description is the knowledge entry's (confirmed).
 */
#include "soe.h"
#include "soe_ram.h"

SOE_ENTRY_DB(alchemy_menu_draw_title_header_icon, 0x809033)

SOE_BIND(alchemy_menu_draw_title_header_icon, 0x8CC2AA, RTL)
{
    SOE_AT(0xC2AA);
    DP16(r, 0x26u) = 0x38FCu;
    DP16(r, 0x28u) = 0x00CCu;
    DP16(r, 0x06u) = 0x0032u;
    DP16(r, 0x02u) = 0x00A0u;
    DP16(r, 0x04u) = 0x000Eu;
    r->a = 0x000Eu;
    soe_nz16(r, r->a);
    soe_call_rtl(0x809033u, r);   /* direct_sprite_draw_oam */
}
