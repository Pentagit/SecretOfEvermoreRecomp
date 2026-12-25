/*
 * $91:9932 projectile_homing_angle_quadrant_bias_calc, RTL, 16-bit A, 16-bit X and Y.
 * Calculates quadrant steering bias flags (clockwise vs counter-clockwise) for homing projectiles.
 *
 * Low confidence — Calculates quadrant steering bias flags (clockwise vs counter-clockwise) for homing projectiles.
 *
 * Drafted from the asm by tools/c-to-rom/draft.mts; the description is the knowledge entry's (guess).
 */
#include "soe.h"
#include "soe_ram.h"

SOE_BIND(projectile_homing_angle_quadrant_bias_calc, 0x919932, RTL)
{
    bool kept;
    bool kept_2;

    SOE_AT(0x9932);
    soe_set_a8(r, ABSI8(r, 0x0044u, r->y));
    if ((int8_t)SOE_A8(r) < 0) {
        SOE_AT(0x9967);
        soe_carry(r, false);
        soe_set_a8(r, soe_adc8(r, ((SOE_A8(r) ^ 0xFFu) + 1u) & 0xF0u, 0x10u));
        kept = (SOE_A8(r) & 0x80u) != 0;
        soe_set_a8(r, (uint8_t)(SOE_A8(r) << 1));
        soe_nz8(r, SOE_A8(r));
        soe_carry(r, kept);
        if (kept) {
            SOE_AT(0x9961);
            r->a = 4u;
            soe_nz16(r, r->a);
            return;
        }
        SOE_AT(0x9972);
        if (r->p & SOE_N) {
            SOE_AT(0x997D);
            soe_carry(r, (SOE_A8(r) & 0x80u) != 0);
            if ((int8_t)(SOE_A8(r) << 1) < 0) {
                SOE_AT(0x9986);
                r->a = 5u;
                soe_nz16(r, r->a);
                return;
            }
            SOE_AT(0x9980);
            r->a = 6u;
            soe_nz16(r, r->a);
            return;
        }
        SOE_AT(0x9974);
        soe_carry(r, (SOE_A8(r) & 0x80u) != 0);
        if ((int8_t)(SOE_A8(r) << 1) >= 0) {
            SOE_AT(0x994C);
            r->a = 0u;
            soe_nz16(r, r->a);
            return;
        }
        SOE_AT(0x9977);
        r->a = 7u;
        soe_nz16(r, r->a);
        return;
    }
    SOE_AT(0x9939);
    soe_carry(r, false);
    soe_set_a8(r, soe_adc8(r, SOE_A8(r) & 0xF0u, 0x10u));
    kept_2 = (SOE_A8(r) & 0x80u) != 0;
    soe_set_a8(r, (uint8_t)(SOE_A8(r) << 1));
    soe_nz8(r, SOE_A8(r));
    soe_carry(r, kept_2);
    if (kept_2) {
        SOE_AT(0x9961);
        r->a = 4u;
        soe_nz16(r, r->a);
        return;
    }
    SOE_AT(0x9941);
    if (r->p & SOE_N) {
        SOE_AT(0x9952);
        soe_carry(r, (SOE_A8(r) & 0x80u) != 0);
        if ((int8_t)(SOE_A8(r) << 1) < 0) {
            SOE_AT(0x995B);
            r->a = 3u;
            soe_nz16(r, r->a);
            return;
        }
        SOE_AT(0x9955);
        r->a = 2u;
        soe_nz16(r, r->a);
        return;
    }
    SOE_AT(0x9943);
    soe_carry(r, (SOE_A8(r) & 0x80u) != 0);
    if ((int8_t)(SOE_A8(r) << 1) >= 0) {
        SOE_AT(0x994C);
        r->a = 0u;
        soe_nz16(r, r->a);
        return;
    }
    SOE_AT(0x9946);
    r->a = 1u;
    soe_nz16(r, r->a);
}
