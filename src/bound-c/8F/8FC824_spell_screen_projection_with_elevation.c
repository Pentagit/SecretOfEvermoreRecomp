/*
 * $8F:C824 spell_screen_projection_with_elevation, RTL, 16-bit A, 16-bit X and Y.
 * Project 3D world coordinates with isometric Z elevation to screen space.
 *
 * Transforms a projectile or spell particle from 3D world space $(X, Y, Z)$ into 2D viewport coordinates. Inverts the Z
 * elevation coordinate (`EOR #$7FFF; LSR x4; SBC #$0800`) to compute isometric height projection above ground plane.
 * Full disassembly and clean C reconstruction: `docs/disassembly/combat/spell-collision.md`.
 *
 * Drafted from the asm by tools/c-to-rom/draft.mts; the description is the knowledge entry's (confirmed).
 */
#include "soe.h"
#include "soe_ram.h"

SOE_BIND(spell_screen_projection_with_elevation, 0x8FC824, RTL)
{
    SOE_AT(0xC824);
    DP16(r, 0x02u) = (uint16_t)(ABSI16(r, 0x001Au, r->y) + ABSI16(r, 0x0042u, r->y) - DP16(r, 0x59u));
    r->a = (uint16_t)(((ABSI16(r, 0x001Eu, r->y) ^ 0x7FFFu) >> 4) - 0x0800u + ABSI16(r, 0x001Cu, r->y) + ABSI16(r, 0x0044u,
        r->y));
    soe_carry(r, true);
    r->a = soe_sbc16(r, r->a, DP16(r, 0x5Bu));
    DP16(r, 0x04u) = r->a;
}
