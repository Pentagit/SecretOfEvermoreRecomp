/*
 * $90:8D2D hud_render_dog_hp_gauge_sprite, RTS, 8-bit A, 16-bit X and Y.
 * Render Dog HP status gauge sprite and status indicator to OAM.
 *
 * Renders Dog HP gauge sprite on screen. Looks up dog HP gauge frame from `$7E:2348` in table `[<$5D]`, draws status
 * marker sprite at screen position (96, 162), and if dog status flag `$05AB` bit 0 is set, also draws indicator at (232,
 * 20) via `direct_sprite_draw_oam` (`$80:9033`).
 *
 * Drafted from the asm by tools/c-to-rom/draft.mts; the description is the knowledge entry's (confirmed).
 */
#include "soe.h"
#include "soe_ram.h"

SOE_ENTRY_DB(hud_render_dog_hp_gauge_sprite, 0x809033)

SOE_BIND(hud_render_dog_hp_gauge_sprite, 0x908D2D, RTS)
{
    uint16_t saved_y;

    SOE_AT(0x8D2D);
    r->p &= (uint8_t)~SOE_M;
    DP16(r, 0x06u) = ABSI16(r, 0x000Cu, r->y) | 0x0030u;
    saved_y = r->y;
    r->y = RAM16(AMMO_RESERVED_2348_ADDR) & 0x00FFu;
    SOE_LOAD(0x8D3F, r->y);
    DP16(r, 0x26u) = LONG16(SOE_DPPTR(r, 0x5Du) + r->y);
    r->y++;
    DP16(r, 0x27u) = LONG16(SOE_DPPTR(r, 0x5Du) + r->y);
    soe_carry(r, false);
    r->a = soe_adc16(r, DP16(r, 0x5Du), 0x000Cu);
    SOE_AT(0x8D4F);
    DP16(r, 0x5Du) = r->a;
    r->a = ABS16(r, RING_MENU_CATEGORY_INDEX_ADDR);
    if ((r->a & 1u) != 0) {
        SOE_AT(0x8D59);
        DP16(r, 0x02u) = 0x00E8u;
        DP16(r, 0x04u) = 0x0014u;
        r->a = 0x0014u;
        soe_nz16(r, r->a);
        soe_call_rtl(0x809033u, r);   /* direct_sprite_draw_oam */
    }
    SOE_AT(0x8D67);
    DP16(r, 0x02u) = 0x0060u;
    DP16(r, 0x04u) = 0x00A2u;
    r->a = 0x00A2u;
    soe_nz16(r, r->a);
    soe_call_rtl(0x809033u, r);   /* direct_sprite_draw_oam */
    r->p |= SOE_M;
    r->y = saved_y;
    soe_nz16(r, r->y);
}
