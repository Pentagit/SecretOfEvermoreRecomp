/*
 * Routine: $91:CBB1 (spell_projectile_polar_to_cartesian_trajectory_calc)
 * Calculates trajectory step vector and updates projectile coordinates $46/$48.
 */

#include "soe.h"

void random_number_generator_bind(soe_regs r);   /* $80:859B */

extern void math_vector_2d_angle_and_distance_calc_bind(soe_regs r);
extern void random_number_generator_bind(soe_regs r);

/* The body is a draft (tools/c-to-rom/draft.mts --replace): the hand-written one was off where the recordings do not go
 * (the recomp's bind check: registers, flags or clocks). */
SOE_BIND(spell_projectile_polar_to_cartesian_trajectory_calc, 0x91CBB1, RTL)
{
    SOE_AT(0xCBB1);
    DP16(r, 0x02u) = (uint16_t)(DP16(r, 0x3Eu) - DP16(r, 0x46u));
    soe_carry(r, true);
    r->a = soe_sbc16(r, DP16(r, 0x40u), DP16(r, 0x48u));
    DP16(r, 0x04u) = r->a;
    soe_call_rtl(0x80AEACu, r);   /* math_vector_2d_angle_and_distance_calc */
    DP16(r, 0x02u) = r->a;
    r->a = DP16(r, 0x12u);
    if (r->a < DP16(r, 0x14u)) {
        SOE_AT(0xCBCB);
        r->a = DP16(r, 0x14u);
    }
    SOE_AT(0xCBCD);
    soe_cmp16(r, r->a, 0x000Cu);
    if (r->a >= 0x000Cu) {
        SOE_AT(0xCBD4);
        random_number_generator_bind(soe_pass(r));
        soe_carry(r, (r->a & 1u) != 0);
        r->a = soe_sbc16(r, (r->a & 0x007Fu) >> 1, 0x0020u);
        r->a = (r->a + DP16(r, 0x02u) + (r->p & SOE_C)) & 0x00F8u;
        DP16(r, 0x02u) = r->a;
        r->y = (uint16_t)(((r->a >> 3) ^ 0xFFFFu) + DP16(r, 0x02u) + 1u);
        SOE_LOAD(0xCBEF, r->y);
        DP16(r, 0x02u) = DP16(r, 0x46u);
        DP16(r, 0x04u) = DP16(r, 0x48u);
        DP16(r, 0x26u) = LONG16(SOE_DPPTR(r, 0x2Eu) + r->y);
        r->y += 2u;
        DP16(r, 0x28u) = LONG16(SOE_DPPTR(r, 0x2Eu) + r->y);
        r->y++;
        DP16(r, 0x46u) = (uint16_t)(LONG16(SOE_DPPTR(r, 0x2Eu) + r->y) + DP16(r, 0x46u));
        r->y += 2u;
        soe_carry(r, false);
        r->a = soe_adc16(r, LONG16(SOE_DPPTR(r, 0x2Eu) + r->y), DP16(r, 0x48u));
        DP16(r, 0x48u) = r->a;
        soe_carry(r, true);
        return;
    }
    SOE_AT(0xCBD2);
    soe_carry(r, false);
}
