/*
 * $90:89C8 alchemy_projectile_oam_render_indexed, RTS, 8-bit A, 16-bit X and Y.
 * Render indexed multi-frame projectile sprite to OAM.
 *
 * Resolves animation coordinate offsets via `$91:9823` and `$91:9932`. Indexes 24-bit sprite descriptor table from
 * `[<$5D]` using offset `A * 3`, advances pointer by 24 bytes, converts entity world coordinates `(+$48,Y, +$4A,Y)` to
 * screen space by subtracting camera registers (`<$59`, `<$5B`), and draws the projectile frame into OAM via
 * `direct_sprite_draw_oam` (`$80:9033`).
 *
 * Drafted from the asm by tools/c-to-rom/draft.mts; the description is the knowledge entry's (confirmed).
 */
#include "soe.h"
#include "soe_ram.h"

SOE_ENTRY_DB(alchemy_projectile_oam_render_indexed, 0x919823, 0x919932, 0x809033)

SOE_BIND(alchemy_projectile_oam_render_indexed, 0x9089C8, RTS)
{
    uint16_t saved_y;

    SOE_AT(0x89C8);
    r->p &= (uint8_t)~SOE_M;
    soe_call_rtl(0x919823u, r);   /* spell_homing_bearing_and_interpolated_velocity_step */
    soe_call_rtl(0x919932u, r);   /* projectile_homing_angle_quadrant_bias_calc */
    DP16(r, 0x12u) = r->a;
    DP16(r, 0x12u) = (uint16_t)(DP16(r, 0x12u) << 1);
    soe_carry(r, false);
    r->a = soe_adc16(r, r->a, DP16(r, 0x12u));
    r->x = r->y;
    r->y = r->a;
    SOE_LOAD(0x89DA, r->y);
    r->a = LONG16(SOE_DPPTR(r, 0x5Du) + r->y);
    ABSI16(r, 0x0006u, r->x) = r->a;
    DP16(r, 0x26u) = r->a;
    r->y++;
    r->a = LONG16(SOE_DPPTR(r, 0x5Du) + r->y);
    ABSI16(r, 0x0007u, r->x) = r->a;
    DP16(r, 0x27u) = r->a;
    SOE_AT(0x89EF);
    DP16(r, 0x5Du) = (uint16_t)(DP16(r, 0x5Du) + 0x0018u + (r->p & SOE_C));
    DP16(r, 0x02u) = (uint16_t)(ABSI16(r, 0x0048u, r->x) - DP16(r, 0x59u));
    soe_carry(r, true);
    r->a = soe_sbc16(r, ABSI16(r, 0x004Au, r->x), DP16(r, 0x5Bu));
    DP16(r, 0x04u) = r->a;
    r->a = ABSI16(r, 0x000Cu, r->x) | 0x0030u;
    DP16(r, 0x06u) = r->a;
    saved_y = r->x;
    SOE_PUSH(0x8A0A, saved_y);
    r->y = r->x;
    soe_nz16(r, r->a);
    soe_call_rtl(0x809033u, r);   /* direct_sprite_draw_oam */
    r->y = saved_y;
    soe_nz16(r, r->y);
    r->p |= SOE_M;
}
