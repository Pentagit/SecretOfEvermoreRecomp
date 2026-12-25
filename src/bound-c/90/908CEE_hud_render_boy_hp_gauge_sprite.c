/*
 * $90:8CEE hud_render_boy_hp_gauge_sprite, RTS, 8-bit A, 16-bit X and Y.
 * Render Boy HP status gauge sprite to OAM.
 *
 * Renders Boy HP gauge sprite on screen. Computes gauge graphic offset from HP ratio `$0B15 - $1924`, fetches 24-bit
 * sprite descriptor from `[<$5D]`, advances pointer, and draws HP bar sprite at screen position (224, 16) via
 * `direct_sprite_draw_oam` (`$80:9033`).
 *
 * Drafted from the asm by tools/c-to-rom/draft.mts; the description is the knowledge entry's (confirmed).
 */
#include "soe.h"
#include "soe_ram.h"

SOE_ENTRY_DB(hud_render_boy_hp_gauge_sprite, 0x809033)

SOE_BIND(hud_render_boy_hp_gauge_sprite, 0x908CEE, RTS)
{
    uint16_t saved_y;

    SOE_AT(0x8CEE);
    DP16(r, 0x06u) = ABSI16(r, 0x000Cu, r->y) | 0x0030u;
    r->a = ((uint16_t)(ABS16(r, GAME_BOOT_SIGNATURE_ADDR) - 0x1924u) >> 1) >> 2;
    DP16(r, 0x12u) = r->a;
    saved_y = r->y;
    r->y = (uint16_t)((r->a >> 1) + DP16(r, 0x12u));
    SOE_LOAD(0x8D09, r->y);
    DP16(r, 0x26u) = LONG16(SOE_DPPTR(r, 0x5Du) + r->y);
    r->y++;
    DP16(r, 0x27u) = LONG16(SOE_DPPTR(r, 0x5Du) + r->y);
    soe_carry(r, false);
    r->a = soe_adc16(r, DP16(r, 0x5Du), 0x001Bu);
    SOE_AT(0x8D19);
    DP16(r, 0x5Du) = r->a;
    DP16(r, 0x02u) = 0x00E0u;
    DP16(r, 0x04u) = 0x0010u;
    r->a = 0x0010u;
    soe_nz16(r, r->a);
    r->p &= (uint8_t)~SOE_M;
    soe_call_rtl(0x809033u, r);   /* direct_sprite_draw_oam */
    r->y = saved_y;
    soe_nz16(r, r->y);
    r->p |= SOE_M;
}
