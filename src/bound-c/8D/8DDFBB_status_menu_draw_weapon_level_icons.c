/*
 * $8D:DFBB status_menu_draw_weapon_level_icons, RTL, 16-bit A, 16-bit X and Y.
 * Render weapon level icons and gauge sprites on status screen.
 *
 * Draws weapon level gauge and icon sprites on the status menu screen. Commits base gauge frame sprite `$CA0165` at
 * position (26, 88) via `direct_sprite_draw_oam` (`$80:9033`). Resolves the active weapon record from `$C4:599A,X` and
 * `$30:02E7`, fetches level icon sprite pointer from table `$8D:E00B`, and draws the level indicator at (26, 140).
 *
 * Drafted from the asm by tools/c-to-rom/draft.mts; the description is the knowledge entry's (confirmed).
 */
#include "soe.h"
#include "soe_ram.h"

SOE_ENTRY_DB(status_menu_draw_weapon_level_icons, 0x809033)

SOE_BIND(status_menu_draw_weapon_level_icons, 0x8DDFBB, RTL)
{
    SOE_AT(0xDFBB);
    DP16(r, 0x26u) = 0x0165u;
    DP16(r, 0x27u) = 0xCA01u;
    DP16(r, 0x06u) = 0x0034u;
    DP16(r, 0x02u) = 0x001Au;
    DP16(r, 0x04u) = 0x0058u;
    r->a = 0x0058u;
    soe_nz16(r, r->a);
    soe_call_rtl(0x809033u, r);   /* direct_sprite_draw_oam */
    r->x = ABS16(r, ACTIVE_SAVE_SLOT_ADDR);
    SOE_LOAD(0xDFD8, r->x);
    r->x = ROM16(0xC4599Au + r->x);
    SOE_LOAD(0xDFDF, r->x);
    r->a = LONG16(0x3002E7u + r->x);
    DP16(r, 0x12u) = r->a;
    soe_carry(r, false);
    r->a = soe_adc16(r, r->a >> 1, DP16(r, 0x12u));
    r->x = r->a;
    SOE_LOAD(0xDFEA, r->x);
    DP16(r, 0x26u) = ROM16(0x8DE00Bu + r->x);
    DP16(r, 0x27u) = ROM16(0x8DE00Cu + r->x);
    DP16(r, 0x06u) = 0x0036u;
    DP16(r, 0x02u) = 0x001Au;
    DP16(r, 0x04u) = 0x008Cu;
    r->a = 0x008Cu;
    soe_nz16(r, r->a);
    soe_call_rtl(0x809033u, r);   /* direct_sprite_draw_oam */
}
