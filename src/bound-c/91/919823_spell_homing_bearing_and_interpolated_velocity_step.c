/*
 * $91:9823 spell_homing_bearing_and_interpolated_velocity_step, RTL, 16-bit A, 16-bit X and Y.
 * Updates homing spell tracking, interpolating velocity and steering vectors towards target entities.
 *
 * Low confidence — Updates homing spell tracking, interpolating velocity and steering vectors towards target entities.
 *
 * Drafted from the asm by tools/c-to-rom/draft.mts; the description is the knowledge entry's (guess).
 */
#include "soe.h"
#include "soe_ram.h"

SOE_ENTRY_DB(spell_homing_bearing_and_interpolated_velocity_step, 0x8EDFB2)

SOE_BIND(spell_homing_bearing_and_interpolated_velocity_step, 0x919823, RTL)
{
    SOE_AT(0x9823);
    r->a = ABSI16(r, 0x0042u, r->y);
    r->x = ABSI16(r, 0x004Cu, r->y);
    ABSI16(r, 0x0006u, r->x) = r->a;
    ABSI16(r, 0x000Cu, r->x) = 0u;
    soe_nz16(r, r->a);
    soe_call_rtl(0x8EDFB2u, r);   /* entity_linear_interpolation_fixed_point_multiply */
    r->a = ABSI16(r, 0x000Eu, r->x);
    ABSI16(r, 0x0042u, r->y) = r->a;
    ABSI16(r, 0x0044u, r->y) = (uint16_t)(r->a + ABSI16(r, 0x0046u, r->y));
    r->x = ABSI16(r, 0x002Cu, r->y);
    r->x = ABSI16(r, DIRECT_PAGE_BLOCK_ADDR, r->x);
    DP16(r, 0x02u) = (uint16_t)(ABSI16(r, 0x001Au, r->x) - ABSI16(r, 0x0048u, r->y));
    soe_carry(r, true);
    r->a = soe_sbc16(r, (uint16_t)(((ABSI16(r, 0x001Eu, r->x) ^ 0x7FFFu) >> 4) - 0x0800u + ABSI16(r, 0x001Cu, r->x)), ABSI16(r,
        0x004Au, r->y));
    DP16(r, 0x04u) = r->a;
    soe_call_rtl(0x80AEACu, r);   /* math_vector_2d_angle_and_distance_calc */
    ABSI16(r, 0x0046u, r->y) = r->a;
    DP16(r, 0x06u) = ABSI16(r, 0x0040u, r->y);
    r->a = ABSI16(r, 0x0044u, r->y);
    soe_nz16(r, r->a);
    soe_call_rtl(0x80B01Du, r);   /* math_fixed_point_sin_cos_multiply */
    ABSI16(r, 0x0048u, r->y) = (uint16_t)(DP16(r, 0x02u) + ABSI16(r, 0x0048u, r->y));
    soe_carry(r, false);
    r->a = soe_adc16(r, DP16(r, 0x04u), ABSI16(r, 0x004Au, r->y));
    ABSI16(r, 0x004Au, r->y) = r->a;
}
