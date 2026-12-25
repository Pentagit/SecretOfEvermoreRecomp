/*
 * $80:ADF0 face_8, RTL, 16-bit A, 16-bit X and Y.
 * Eight-way direction code from signed coordinate deltas.
 *
 * Reads signed `dx` from DP `$02` and signed `dy` from DP `$04`; caller `$8F:D715` sets these to target position minus
 * entity position. The routine uses quadrant-specific 16-bit comparisons and double/half transformations, so its
 * thresholds are not captured by a single symmetric 2:1 rule. Several paths execute `TDC`, returning the current 65816
 * direct-page register value; the C model therefore accepts that register value explicitly instead of assuming it is
 * zero. The model reproduces the raw branch outputs in `reconstructed-c/80/8080ADF0_face_8.c`.
 *
 * Drafted from the asm by tools/c-to-rom/draft.mts; the description is the knowledge entry's (confirmed).
 */
#include "soe.h"
#include "soe_ram.h"

SOE_BIND(face_8, 0x80ADF0, RTL)
{
    SOE_AT(0xADF0);
    if ((int16_t)DP16(r, 0x04u) < 0) {
        SOE_AT(0xAE28);
        r->a = DP16(r, 0x02u);
        if ((int16_t)r->a < 0) {
            SOE_AT(0xAE47);
            if ((int16_t)(r->a - DP16(r, 0x04u)) < 0) {
                SOE_AT(0xAE52);
                r->a = (r->a >> 1) | 0x8000u;
                soe_cmp16(r, r->a, DP16(r, 0x04u));
                if ((int16_t)(r->a - DP16(r, 0x04u)) < 0) {
                    SOE_AT(0xAE1B);
                    r->a = 0x000Cu;
                    soe_nz16(r, r->a);
                    return;
                }
                SOE_AT(0xAE58);
                r->a = 0x000Eu;
                soe_nz16(r, r->a);
                return;
            }
            SOE_AT(0xAE4B);
            r->a = (uint16_t)(r->a << 1);
            soe_cmp16(r, r->a, DP16(r, 0x04u));
            if ((int16_t)(r->a - DP16(r, 0x04u)) < 0) {
                SOE_AT(0xAE58);
                r->a = 0x000Eu;
                soe_nz16(r, r->a);
                return;
            }
            SOE_AT(0xAE50);
            r->a = r->d;
            soe_nz16(r, r->a);
            return;
        }
        SOE_AT(0xAE2C);
        r->a = (uint16_t)((r->a - 1u) ^ 0xFFFFu);
        if ((int16_t)(r->a - DP16(r, 0x04u)) < 0) {
            SOE_AT(0xAE3D);
            r->a = (r->a >> 1) | 0x8000u;
            soe_cmp16(r, r->a, DP16(r, 0x04u));
            if ((int16_t)(r->a - DP16(r, 0x04u)) >= 0) {
                SOE_AT(0xAE39);
                r->a = 2u;
                soe_nz16(r, r->a);
                return;
            }
            SOE_AT(0xAE43);
            r->a = 4u;
            soe_nz16(r, r->a);
            return;
        }
        SOE_AT(0xAE34);
        r->a = (uint16_t)(r->a << 1);
        soe_cmp16(r, r->a, DP16(r, 0x04u));
        if ((int16_t)(r->a - DP16(r, 0x04u)) >= 0) {
            SOE_AT(0xAE50);
            r->a = r->d;
            soe_nz16(r, r->a);
            return;
        }
        SOE_AT(0xAE39);
        r->a = 2u;
        soe_nz16(r, r->a);
        return;
    }
    SOE_AT(0xADF4);
    r->a = DP16(r, 0x02u);
    if ((int16_t)r->a < 0) {
        SOE_AT(0xAE0E);
        r->a = (uint16_t)((r->a - 1u) ^ 0xFFFFu);
        if ((int16_t)(r->a - DP16(r, 0x04u)) < 0) {
            SOE_AT(0xAE1F);
            r->a = (uint16_t)(r->a << 1);
            soe_cmp16(r, r->a, DP16(r, 0x04u));
            if ((int16_t)(r->a - DP16(r, 0x04u)) < 0) {
                SOE_AT(0xAE0A);
                r->a = 8u;
                soe_nz16(r, r->a);
                return;
            }
            SOE_AT(0xAE24);
            r->a = 0x000Au;
            soe_nz16(r, r->a);
            return;
        }
        SOE_AT(0xAE16);
        r->a = r->a >> 1;
        soe_cmp16(r, r->a, DP16(r, 0x04u));
        if ((int16_t)(r->a - DP16(r, 0x04u)) < 0) {
            SOE_AT(0xAE24);
            r->a = 0x000Au;
            soe_nz16(r, r->a);
            return;
        }
        SOE_AT(0xAE1B);
        r->a = 0x000Cu;
        soe_nz16(r, r->a);
        return;
    }
    SOE_AT(0xADF8);
    if ((int16_t)(r->a - DP16(r, 0x04u)) < 0) {
        SOE_AT(0xAE05);
        r->a = (uint16_t)(r->a << 1);
        soe_cmp16(r, r->a, DP16(r, 0x04u));
        if ((int16_t)(r->a - DP16(r, 0x04u)) >= 0) {
            SOE_AT(0xAE01);
            r->a = 6u;
            soe_nz16(r, r->a);
            return;
        }
        SOE_AT(0xAE0A);
        r->a = 8u;
        soe_nz16(r, r->a);
        return;
    }
    SOE_AT(0xADFC);
    r->a = r->a >> 1;
    soe_cmp16(r, r->a, DP16(r, 0x04u));
    if ((int16_t)(r->a - DP16(r, 0x04u)) >= 0) {
        SOE_AT(0xAE43);
        r->a = 4u;
        soe_nz16(r, r->a);
        return;
    }
    SOE_AT(0xAE01);
    r->a = 6u;
    soe_nz16(r, r->a);
}
