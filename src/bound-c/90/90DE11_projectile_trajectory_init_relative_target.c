/*
 * $90:DE11 projectile_trajectory_init_relative_target, RTS, 16-bit A, 16-bit X and Y.
 * Initialize projectile homing trajectory relative to target.
 *
 * Initializes trajectory and velocity vectors for homing or directed projectiles relative to target entity `$0F42`.
 * Computes coordinate deltas (`+$1A,X - +$14,Y`, `+$1C,X - +$16,Y`), converts positions to 16.16 fixed-point by shifting
 * left 4 bits, and calls trajectory math subroutines `FUN_80aeac` and `FUN_80b01d`.
 *
 * Drafted from the asm by tools/c-to-rom/draft.mts; the description is the knowledge entry's (confirmed).
 */
#include "soe.h"
#include "soe_ram.h"

SOE_BIND(projectile_trajectory_init_relative_target, 0x90DE11, RTS)
{
    uint16_t before;
    uint16_t saved_y;

    SOE_AT(0xDE11);
    r->x = DP16(r, 0x06u);
    SOE_LOAD(0xDE11, r->x);
    ABSI16(r, 0x0024u, r->y) = LONG16(0x900012u + r->x);
    DP16(r, 0x06u) = LONG16(0x90000Eu + r->x);
    r->x = ABS16(r, CAMERA_TARGET_ACTOR_PTR_ADDR);
    SOE_LOAD(0xDE20, r->x);
    DP16(r, 0x02u) = (uint16_t)(ABSI16(r, 0x001Au, r->x) - ABSI16(r, 0x0014u, r->y));
    soe_carry(r, true);
    r->a = soe_sbc16(r, ABSI16(r, 0x001Cu, r->x), ABSI16(r, 0x0016u, r->y));
    DP16(r, 0x04u) = r->a;
    ABSI16(r, 0x0014u, r->y) = (uint16_t)(ABSI16(r, 0x0014u, r->y) << 4);
    r->a = (uint16_t)(ABSI16(r, 0x0016u, r->y) << 3);
    before = r->a;
    r->a = (uint16_t)(before << 1);
    ABSI16(r, 0x0016u, r->y) = r->a;
    saved_y = r->y;
    soe_nz16(r, r->a);
    soe_carry(r, (before & 0x8000u) != 0);
    soe_call_rtl(0x80AEACu, r);   /* math_vector_2d_angle_and_distance_calc */
    soe_call_rtl(0x80B01Du, r);   /* math_fixed_point_sin_cos_multiply */
    ABSI16(r, 0x0020u, saved_y) = DP16(r, 0x02u);
    r->a = DP16(r, 0x04u);
    ABSI16(r, 0x0022u, saved_y) = r->a;
    r->y = saved_y;
    soe_nz16(r, r->a);
}
