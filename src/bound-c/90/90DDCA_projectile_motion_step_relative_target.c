/*
 * $90:DDCA projectile_motion_step_relative_target, RTS, 16-bit A, 16-bit X and Y.
 * Calculate projectile trajectory step relative to target entity.
 *
 * Projectile linear trajectory step calculation. Reads lifetime timer from `$90:0012,X` into `+$24,Y`, reads velocity
 * parameters from `$90:000E,X`, computes delta position relative to target `$0F42` (`+$1A,X - +$14,Y`, `+$1C,X -
 * +$16,Y`), shifts left 4 bits to 16.16 fixed-point, and calls trajectory solver `func_90DFDF` (`$90:DFDF`).
 *
 * Drafted from the asm by tools/c-to-rom/draft.mts; the description is the knowledge entry's (confirmed).
 */
#include "soe.h"
#include "soe_ram.h"

SOE_BIND(projectile_motion_step_relative_target, 0x90DDCA, RTS)
{
    uint16_t saved_a;
    uint16_t before;

    SOE_AT(0xDDCA);
    r->x = DP16(r, 0x06u);
    SOE_LOAD(0xDDCA, r->x);
    ABSI16(r, 0x0024u, r->y) = LONG16(0x900012u + r->x);
    saved_a = LONG16(0x90000Eu + r->x);
    SOE_PUSH(0xDDD7, saved_a);
    r->x = ABS16(r, CAMERA_TARGET_ACTOR_PTR_ADDR);
    SOE_LOAD(0xDDD8, r->x);
    DP16(r, 0x02u) = (uint16_t)(ABSI16(r, 0x001Au, r->x) - ABSI16(r, 0x0014u, r->y));
    soe_carry(r, true);
    r->a = soe_sbc16(r, ABSI16(r, 0x001Cu, r->x), ABSI16(r, 0x0016u, r->y));
    DP16(r, 0x04u) = r->a;
    ABSI16(r, 0x0014u, r->y) = (uint16_t)(ABSI16(r, 0x0014u, r->y) << 4);
    r->a = (uint16_t)(ABSI16(r, 0x0016u, r->y) << 3);
    before = r->a;
    ABSI16(r, 0x0016u, r->y) = (uint16_t)(before << 1);
    r->a = saved_a;
    soe_nz16(r, r->a);
    soe_carry(r, (before & 0x8000u) != 0);
    soe_call_rtl(0x90DFDFu, r);   /* math_vector_scale_and_hardware_division */
    ABSI16(r, 0x0020u, r->y) = DP16(r, 0x02u);
    r->a = DP16(r, 0x04u);
    ABSI16(r, 0x0022u, r->y) = r->a;
    soe_nz16(r, r->a);
}
