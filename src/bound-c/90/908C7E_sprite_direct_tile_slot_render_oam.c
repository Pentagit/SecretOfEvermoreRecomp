/*
 * $90:8C7E sprite_direct_tile_slot_render_oam, RTS, 8-bit A, 16-bit X and Y.
 * Renders 16x16 sprite tile entries directly into the hardware OAM buffer from indirect asset pointers.
 *
 * Low confidence — Renders 16x16 sprite tile entries directly into the hardware OAM buffer from indirect asset pointers.
 *
 * Drafted from the asm by tools/c-to-rom/draft.mts; the description is the knowledge entry's (guess).
 */
#include "soe.h"
#include "soe_ram.h"

SOE_ENTRY_DB(sprite_direct_tile_slot_render_oam, 0x809033)

SOE_BIND(sprite_direct_tile_slot_render_oam, 0x908C7E, RTS)
{
    uint16_t saved_y;

    SOE_AT(0x8C7E);
    saved_y = r->y;
    DP16(r, 0x26u) = LONG16(SOE_DPPTR(r, 0x5Du));
    DP16(r, 0x5Du)++;
    r->a = LONG16(SOE_DPPTR(r, 0x5Du));
    DP16(r, 0x5Du)++;
    DP16(r, 0x5Du)++;
    DP16(r, 0x27u) = r->a;
    DP16(r, 0x06u) = ABSI16(r, 0x000Cu, r->y) | 0x0030u;
    DP16(r, 0x02u) = 0x0016u;
    DP16(r, 0x04u) = 0x005Cu;
    r->a = 0x005Cu;
    soe_nz16(r, r->a);
    r->p &= (uint8_t)~SOE_M;
    soe_call_rtl(0x809033u, r);   /* direct_sprite_draw_oam */
    DP16(r, 0x26u) = LONG16(SOE_DPPTR(r, 0x5Du));
    DP16(r, 0x5Du)++;
    r->a = LONG16(SOE_DPPTR(r, 0x5Du));
    DP16(r, 0x5Du)++;
    DP16(r, 0x5Du)++;
    DP16(r, 0x27u) = r->a;
    DP16(r, 0x04u) = 0x0067u;
    r->a = 0x0067u;
    soe_nz16(r, r->a);
    soe_call_rtl(0x809033u, r);   /* direct_sprite_draw_oam */
    DP16(r, 0x26u) = LONG16(SOE_DPPTR(r, 0x5Du));
    DP16(r, 0x5Du)++;
    r->a = LONG16(SOE_DPPTR(r, 0x5Du));
    DP16(r, 0x5Du)++;
    DP16(r, 0x5Du)++;
    DP16(r, 0x27u) = r->a;
    DP16(r, 0x04u) = 0x0072u;
    r->a = 0x0072u;
    soe_nz16(r, r->a);
    soe_call_rtl(0x809033u, r);   /* direct_sprite_draw_oam */
    DP16(r, 0x26u) = LONG16(SOE_DPPTR(r, 0x5Du));
    DP16(r, 0x5Du)++;
    r->a = LONG16(SOE_DPPTR(r, 0x5Du));
    DP16(r, 0x5Du)++;
    DP16(r, 0x5Du)++;
    DP16(r, 0x27u) = r->a;
    DP16(r, 0x04u) = 0x007Du;
    r->a = 0x007Du;
    soe_nz16(r, r->a);
    soe_call_rtl(0x809033u, r);   /* direct_sprite_draw_oam */
    r->y = saved_y;
    soe_nz16(r, r->y);
    r->p |= SOE_M;
}
