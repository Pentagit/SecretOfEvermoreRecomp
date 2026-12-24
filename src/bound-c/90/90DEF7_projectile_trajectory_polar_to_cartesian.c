/*
 * $90:DEF7 projectile_trajectory_polar_to_cartesian, RTS, 16-bit A, 16-bit X and Y.
 * Convert projectile polar angle and position to Cartesian offsets.
 *
 * Converts polar velocity angle `+$1A,Y` and position `(+$14,Y, +$16,Y)` into Cartesian coordinate offsets using
 * trigonometric tables `$80:8923,X` and `$80:88A3,X`, storing resulting screen trajectory into `+$20,Y` and `+$22,Y`.
 *
 * Drafted from the asm by tools/c-to-rom/draft.mts; the description is the knowledge entry's (confirmed).
 */
#include "soe.h"
#include "soe_ram.h"

SOE_BIND(projectile_trajectory_polar_to_cartesian, 0x90DEF7, RTS)
{
    SOE_AT(0xDEF7);
    ABSI16(r, 0x0014u, r->y) = (uint16_t)(ABSI16(r, 0x0014u, r->y) << 4);
    ABSI16(r, 0x0016u, r->y) = (uint16_t)(ABSI16(r, 0x0016u, r->y) << 4);
    ABSI16(r, 0x001Eu, r->y) = 0x0100u;
    r->a = (uint16_t)((ABSI16(r, 0x001Au, r->y) ^ 8u) << 5);
    ABSI16(r, 0x001Au, r->y) = r->a;
    r->x = r->a;
    SOE_LOAD(0xDF1F, r->x);
    ABSI16(r, 0x0020u, r->y) = (uint16_t)((((ROM16(0x808923u + r->x) - 1u) ^ 0xFFFFu) << 3) + ABSI16(r, 0x0014u, r->y));
    soe_carry(r, false);
    r->a = soe_adc16(r, (uint16_t)(((ROM16(0x8088A3u + r->x) - 1u) ^ 0xFFFFu) << 2), ABSI16(r, 0x0016u, r->y));
    ABSI16(r, 0x0022u, r->y) = r->a;
}
