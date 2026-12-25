/*
 * $8D:A01D ring_menu_draw_prompt_cursor_sprite, RTL, 16-bit A, 16-bit X and Y.
 * Ring menu prompt cursor directional arrow sprite renderer.
 *
 * Renders the directional prompt arrow sprite for ring menu navigation into the SNES OAM table, calculating floating
 * sinusoidal bobbing offsets for active submenus.
 *
 * Drafted from the asm by tools/c-to-rom/draft.mts; the description is the knowledge entry's (confirmed).
 */
#include "soe.h"
#include "soe_ram.h"

SOE_ENTRY_DB(ring_menu_draw_prompt_cursor_sprite, 0x809033)

SOE_BIND(ring_menu_draw_prompt_cursor_sprite, 0x8DA01D, RTL)
{
    SOE_AT(0xA01D);
    DP16(r, 0x26u) = 0x35EFu;
    DP16(r, 0x28u) = 0x00CCu;
    DP16(r, 0x02u) = 0x007Cu;
    DP16(r, 0x04u) = 0x0040u;
    DP16(r, 0x06u) = 0x003Au;
    r->a = 0x003Au;
    soe_nz16(r, r->a);
    soe_call_rtl(0x809033u, r);   /* direct_sprite_draw_oam */
    r->x = ABS16(r, CONTROL_CONFIGURATION_ADDR);
    SOE_LOAD(0xA03A, r->x);
    soe_nz16(r, r->x);
    switch (r->x) {
    case 0u: goto at_A044;
    case 2u: goto at_A061;
    default: break;
    }
    soe_call_rtl(0x8D0000u | LONG16(0x8D0000u | (0xA040u + r->x)), r);   /* a jump: the handler returns for this routine */
    return;
at_A061:
    SOE_AT(0xA061);
    DP16(r, 0x26u) = 0x355Du;
    DP16(r, 0x28u) = 0x00CCu;
    DP16(r, 0x02u) = 0x007Cu;
    DP16(r, 0x04u) = 0x0040u;
    DP16(r, 0x06u) = 0x003Au;
    r->a = 0x003Au;
    soe_nz16(r, r->a);
    soe_call_rtl(0x809033u, r);   /* direct_sprite_draw_oam */
    return;
at_A044:
    SOE_AT(0xA044);
    DP16(r, 0x26u) = 0x34CBu;
    DP16(r, 0x28u) = 0x00CCu;
    DP16(r, 0x02u) = 0x007Cu;
    DP16(r, 0x04u) = 0x0040u;
    DP16(r, 0x06u) = 0x003Au;
    r->a = 0x003Au;
    soe_nz16(r, r->a);
    soe_call_rtl(0x809033u, r);   /* direct_sprite_draw_oam */
}
