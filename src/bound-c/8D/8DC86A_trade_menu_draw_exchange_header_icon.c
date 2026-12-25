/*
 * $8D:C86A trade_menu_draw_exchange_header_icon, RTL, 16-bit A, 16-bit X and Y.
 * Render market exchange menu banner icon sprite to OAM.
 *
 * Renders market trade / exchange menu header icon. Commits sprite definition `$CC38B5` at (160, 14) with priority `$3A`
 * via `direct_sprite_draw_oam` (`$80:9033`).
 *
 * Drafted from the asm by tools/c-to-rom/draft.mts; the description is the knowledge entry's (confirmed).
 */
#include "soe.h"
#include "soe_ram.h"

SOE_ENTRY_DB(trade_menu_draw_exchange_header_icon, 0x809033)

SOE_BIND(trade_menu_draw_exchange_header_icon, 0x8DC86A, RTL)
{
    SOE_AT(0xC86A);
    DP16(r, 0x26u) = 0x38B5u;
    DP16(r, 0x28u) = 0x00CCu;
    DP16(r, 0x06u) = 0x003Au;
    DP16(r, 0x02u) = 0x00A0u;
    DP16(r, 0x04u) = 0x000Eu;
    r->a = 0x000Eu;
    soe_nz16(r, r->a);
    soe_call_rtl(0x809033u, r);   /* direct_sprite_draw_oam */
}
