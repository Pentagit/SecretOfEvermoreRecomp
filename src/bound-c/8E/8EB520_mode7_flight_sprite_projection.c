/*
 * $8E:B520 mode7_flight_sprite_render (knowledge/routines/mode7_flight_sprite_render.md), RTL.
 *
 * Calculates on-screen perspective projection for the Windwalker flight sprite:
 * - Computes camera-relative X: DP $02 = $0615 - $59.
 * - Multiplies $0619 through hardware multiplier $4202 and shifts product right by 2 into DP $12.
 * - Computes perspective Y: DP $04 = $0617 - DP $12 - $5B.
 * - Configures sprite parameters: DP $06 = $003C, DP $26 = $32C9, DP $28 = $00CC.
 * - Renders sprite to OAM via $80:9033.
 */

#include "soe.h"
#include "soe_ram.h"

#define RDMPYL      0x4216u
#define WRMPYA      0x4202u

SOE_ENTRY_DB(mode7_flight_sprite_render, 0x809033)

/* The body is a draft (tools/c-to-rom/draft.mts --replace): the hand-written one was off where the recordings do not go
 * (the recomp's bind check: registers, flags or clocks). */
SOE_BIND(mode7_flight_sprite_render, 0x8EB520, RTL)
{
    SOE_AT(0xB520);
    DP16(r, 0x02u) = (uint16_t)(ABS16(r, RING_MENU_ORIGIN_X_ADDR) - DP16(r, 0x59u));
    soe_db_write16(r, WRMPYA, (uint16_t)((ABS16(r, FLIGHT_CRUISE_SPEED_ADDR) << 8 | ABS16(r, FLIGHT_CRUISE_SPEED_ADDR) >> 8) |
        3u));
    SOE_AT(0xB534);
    r->a = soe_db_read16(r, RDMPYL);
    DP16(r, 0x12u) = r->a >> 2;
    soe_carry(r, true);
    r->a = soe_sbc16(r, ABS16(r, RING_MENU_ORIGIN_Y_ADDR), DP16(r, 0x12u));
    r->a = soe_sbc16(r, r->a, DP16(r, 0x5Bu));
    DP16(r, 0x04u) = r->a;
    DP16(r, 0x06u) = 0x003Cu;
    DP16(r, 0x26u) = 0x32C9u;
    DP16(r, 0x28u) = 0x00CCu;
    r->a = 0x00CCu;
    soe_nz16(r, r->a);
    soe_call_rtl(0x809033u, r);   /* direct_sprite_draw_oam */
}
