/*
 * $90:8984 alchemy_particle_spray_draw_oam, RTS, 8-bit A, 16-bit X and Y.
 * Render alchemy particle spray frame to OAM.
 *
 * Renders an alchemy particle spray frame to OAM. Calls `func_919823` to calculate animation frame. Fetches 24-bit
 * sprite descriptor from `[<$5D]`, advances pointer, converts entity coordinates to screen coordinates relative to
 * camera (`<$59`, `<$5B`), applies OAM priority `$30`, and commits sprites via `direct_sprite_draw_oam` (`$80:9033`).
 *
 * Drafted from the asm by tools/c-to-rom/draft.mts; the description is the knowledge entry's (confirmed).
 */
#include "soe.h"
#include "soe_ram.h"

SOE_ENTRY_DB(alchemy_particle_spray_draw_oam, 0x919823, 0x809033)

SOE_BIND(alchemy_particle_spray_draw_oam, 0x908984, RTS)
{
    uint16_t saved_y;

    SOE_AT(0x8984);
    r->p &= (uint8_t)~SOE_M;
    soe_call_rtl(0x919823u, r);   /* spell_homing_bearing_and_interpolated_velocity_step */
    r->a = LONG16(SOE_DPPTR(r, 0x5Du));
    ABSI16(r, 0x0006u, r->y) = r->a;
    DP16(r, 0x26u) = r->a;
    r->x = (uint16_t)(DP16(r, 0x5Du) + 1u);
    SOE_AT(0x8994);
    DP16(r, 0x5Du) = r->x;
    r->a = LONG16(SOE_DPPTR(r, 0x5Du));
    ABSI16(r, 0x0007u, r->y) = r->a;
    DP16(r, 0x27u) = r->a;
    r->x += 2u;
    SOE_AT(0x899F);
    DP16(r, 0x5Du) = r->x;
    DP16(r, 0x02u) = (ABSI16(r, 0x0048u, r->y) - DP16(r, 0x59u)) & 0xFFFEu;
    soe_carry(r, true);
    r->a = soe_sbc16(r, ABSI16(r, 0x004Au, r->y), DP16(r, 0x5Bu));
    DP16(r, 0x04u) = r->a & 0xFFFEu;
    r->a = ABSI16(r, 0x000Cu, r->y) | 0x0030u;
    DP16(r, 0x06u) = r->a;
    saved_y = r->y;
    soe_nz16(r, r->a);
    soe_call_rtl(0x809033u, r);   /* direct_sprite_draw_oam */
    r->y = saved_y;
    soe_nz16(r, r->y);
    r->p |= SOE_M;
}
