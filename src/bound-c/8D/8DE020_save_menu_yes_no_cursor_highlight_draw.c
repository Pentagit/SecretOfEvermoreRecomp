/*
 * $8D:E020 save_menu_yes_no_cursor_highlight_draw, RTL, 16-bit A, 16-bit X and Y.
 * Renders the flashing selection cursor over Yes or No options in the Save Menu confirmation prompt.
 *
 * Low confidence — Renders the flashing selection cursor over Yes or No options in the Save Menu confirmation prompt.
 *
 * Drafted from the asm by tools/c-to-rom/draft.mts; the description is the knowledge entry's (guess).
 */
#include "soe.h"
#include "soe_ram.h"

SOE_ENTRY_DB(save_menu_yes_no_cursor_highlight_draw, 0x809033)

SOE_BIND(save_menu_yes_no_cursor_highlight_draw, 0x8DE020, RTL)
{
    SOE_AT(0xE020);
    DP16(r, 0x06u) = 0x0032u;
    DP16(r, 0x02u) = 0x002Cu;
    DP16(r, 0x04u) = 0x009Au;
    DP16(r, 0x26u) = 0x35F9u;
    DP16(r, 0x27u) = 0xD035u;
    r->a = 0xD035u;
    soe_nz16(r, r->a);
    soe_call_rtl(0x809033u, r);   /* direct_sprite_draw_oam */
    DP16(r, 0x04u) = 0x00A6u;
    DP16(r, 0x26u) = 0x3600u;
    DP16(r, 0x27u) = 0xD036u;
    r->a = 0xD036u;
    soe_nz16(r, r->a);
    soe_call_rtl(0x809033u, r);   /* direct_sprite_draw_oam */
    DP16(r, 0x04u) = 0x00B2u;
    DP16(r, 0x26u) = 0x3607u;
    DP16(r, 0x27u) = 0xD036u;
    r->a = 0xD036u;
    soe_nz16(r, r->a);
    soe_call_rtl(0x809033u, r);   /* direct_sprite_draw_oam */
    DP16(r, 0x04u) = 0x00BEu;
    DP16(r, 0x26u) = 0x360Eu;
    DP16(r, 0x27u) = 0xD036u;
    r->a = 0xD036u;
    soe_nz16(r, r->a);
    soe_call_rtl(0x809033u, r);   /* direct_sprite_draw_oam */
}
