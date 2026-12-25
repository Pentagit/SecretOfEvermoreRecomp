/*
 * $8D:88F7 action_screen_labels_draw, RTL, 16-bit A, 16-bit X and Y.
 * Action screen: the words of its two rows.
 *
 * Four sprite records in bank `$CC`, drawn every frame: DEFENSIVE and AGGRESSIVE above the Boy's row, SEARCH and FIGHT
 * below the Dog's. Fixed: it never asks who is in the party.
 *
 * Drafted from the asm by tools/c-to-rom/draft.mts; the description is the knowledge entry's (confirmed).
 */
#include "soe.h"
#include "soe_ram.h"

SOE_ENTRY_DB(action_screen_labels_draw, 0x809033)

SOE_BIND(action_screen_labels_draw, 0x8D88F7, RTL)
{
    SOE_AT(0x88F7);
    DP16(r, 0x26u) = 0x3A24u;
    DP16(r, 0x28u) = 0x00CCu;
    DP16(r, 0x06u) = 0x0038u;
    DP16(r, 0x02u) = 0x0018u;
    DP16(r, 0x04u) = 0x0030u;
    r->a = 0x0030u;
    soe_nz16(r, r->a);
    soe_call_rtl(0x809033u, r);   /* direct_sprite_draw_oam */
    DP16(r, 0x26u) = 0x3A57u;
    DP16(r, 0x28u) = 0x00CCu;
    DP16(r, 0x06u) = 0x0038u;
    DP16(r, 0x02u) = 0x008Fu;
    DP16(r, 0x04u) = 0x0030u;
    r->a = 0x0030u;
    soe_nz16(r, r->a);
    soe_call_rtl(0x809033u, r);   /* direct_sprite_draw_oam */
    DP16(r, 0x26u) = 0x3A8Fu;
    DP16(r, 0x28u) = 0x00CCu;
    DP16(r, 0x06u) = 0x0038u;
    DP16(r, 0x02u) = 0x0018u;
    DP16(r, 0x04u) = 0x0097u;
    r->a = 0x0097u;
    soe_nz16(r, r->a);
    soe_call_rtl(0x809033u, r);   /* direct_sprite_draw_oam */
    DP16(r, 0x26u) = 0x3AB3u;
    DP16(r, 0x28u) = 0x00CCu;
    DP16(r, 0x06u) = 0x0038u;
    DP16(r, 0x02u) = 0x00A7u;
    DP16(r, 0x04u) = 0x0097u;
    r->a = 0x0097u;
    soe_nz16(r, r->a);
    soe_call_rtl(0x809033u, r);   /* direct_sprite_draw_oam */
}
