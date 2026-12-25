/*
 * $8D:9A7E ring_menu_draw_cursor_sprite, RTL, 16-bit A, 16-bit X and Y.
 * Ring menu selection cursor animation and draw.
 *
 * Renders the active ring menu selection cursor arrow. Checks suppression flag bit `$10` in `$0D15`: if unmasked, sets
 * screen coordinates `X = 208` (`$00D0`), `Y = 112` (`$0070`), and priority `$0030`, steps the cursor animation bytecode
 * interpreter (`$90:80D2`) using dedicated animation record `Y = $06A3`, and blits the sprite to OAM via `$90:81BD`.
 *
 * Drafted from the asm by tools/c-to-rom/draft.mts; the description is the knowledge entry's (confirmed).
 */
#include "soe.h"
#include "soe_ram.h"

SOE_ENTRY_DB(ring_menu_draw_cursor_sprite, 0x9080D2, 0x9081BD)

SOE_BIND(ring_menu_draw_cursor_sprite, 0x8D9A7E, RTL)
{
    SOE_AT(0x9A7E);
    soe_bit16(r, 0x0010u, ABS16(r, RING_MENU_AVAILABLE_CATEGORIES_MASK_ADDR));
    r->a = 0x0010u;
    if (r->p & SOE_Z) {
        SOE_AT(0x9A87);
        DP16(r, 0x02u) = 0x00D0u;
        DP16(r, 0x04u) = 0x0070u;
        DP16(r, 0x06u) = 0x0030u;
        r->a = 0x0030u;
        r->y = 0x06A3u;
        soe_nz16(r, r->y);
        soe_call_rtl(0x9080D2u, r);   /* entity_anim_frame_advance_step */
        soe_call_rtl(0x9081BDu, r);   /* anim_record_draw_sprite_to_oam */
        return;
    }
    SOE_AT(0x9A86);
}
