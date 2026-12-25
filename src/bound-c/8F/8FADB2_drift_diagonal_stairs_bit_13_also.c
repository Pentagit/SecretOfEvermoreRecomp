/*
 * $8F:ADB2 drift_diagonal_stairs_bit_13_also, RTL, 16-bit A, 16-bit X and Y.
 * Apply 45-degree diagonal stairway drift for tile collision bit 13.
 *
 * Guides actors traversing diagonal stairways and ramps: tests tile collision word bit 13 (`0x2000`) and introduces
 * vertical drift to smoothly align movement along 45-degree isometric inclines. Full disassembly and clean C
 * reconstruction: `docs/disassembly/entities/entity-movement.md`.
 *
 * Drafted from the asm by tools/c-to-rom/draft.mts; the description is the knowledge entry's (confirmed).
 */
#include "soe.h"
#include "soe_ram.h"

void collision_step_success_commit_bind(soe_regs r);   /* $8F:AF0E */
void sub_8FAEEA_bind(soe_regs r);   /* $8F:AEEA */

SOE_ENTRY_DB(drift_diagonal_stairs_bit_13_also, 0x8FAF0E, 0x8FAF48, 0x8FAEEA, 0x8FC2E4)

SOE_BIND(drift_diagonal_stairs_bit_13_also, 0x8FADB2, RTL)
{
    SOE_AT(0xADB2);
    r->a = ABSI16(r, 0x001Au, r->y) ^ ABSI16(r, 0x001Cu, r->y);
    if ((r->a & 4u) != 0) {
        SOE_AT(0xADC0);
        soe_nz16(r, DP16(r, 0x1Au));
        if ((int16_t)DP16(r, 0x1Au) < 0) {
            SOE_AT(0xADE2);
            DP16(r, 0x1Cu) = 2u;
        } else {
            SOE_AT(0xADC4);
            if (r->p & SOE_Z) {
                SOE_AT(0xADC6);
                goto at_AE46;
            }
            SOE_AT(0xADC9);
            DP16(r, 0x1Cu) = 0xFFFEu;
        }
        SOE_AT(0xADE7);
        DP16(r, 0x46u) = ABSI16(r, 0x001Au, r->y);
        soe_carry(r, false);
        r->a = soe_adc16(r, ABSI16(r, 0x001Cu, r->y), DP16(r, 0x1Cu));
        DP16(r, 0x48u) = r->a;
        soe_call_rtl(0x8FAF48u, r);   /* probe_metatile_collision */
        if (!(r->p & SOE_C)) {
            SOE_AT(0xADFD);
            soe_carry(r, false);
            r->a = soe_adc16(r, ABSI16(r, 0x001Au, r->y), DP16(r, 0x1Au));
            DP16(r, 0x46u) = r->a;
            r->a = ABSI16(r, 0x001Cu, r->y);
            DP16(r, 0x48u) = r->a;
            soe_nz16(r, r->a);
            soe_call_rtl(0x8FAF48u, r);   /* probe_metatile_collision */
            if (!(r->p & SOE_C)) {
                SOE_AT(0xAE13);
                collision_step_success_commit_bind(soe_pass(r));
                return;
            }
            SOE_AT(0xAE10);
            SOE_AT(0xAEE7);
            soe_call_rtl(0x8FC2E4u, r);   /* entity_set_position_with_z */
            return;
        }
        SOE_AT(0xADFA);
        SOE_AT(0xAEE7);
        soe_call_rtl(0x8FC2E4u, r);   /* entity_set_position_with_z */
        return;
    }
    SOE_AT(0xADBD);
at_AE46:
    SOE_AT(0xAE46);
    if ((DP16(r, 0x1Au) | DP16(r, 0x1Cu)) == 0) {
        SOE_AT(0xAE4C);
        r->a = DP16(r, 0x02u);
        soe_nz16(r, r->a);
        if (r->a != 0) {
            SOE_AT(0xAE50);
            collision_step_success_commit_bind(soe_pass(r));
            return;
        }
    }
    SOE_AT(0xAE53);
    DP16(r, 0x46u) = (uint16_t)(ABSI16(r, 0x001Au, r->y) + DP16(r, 0x1Au));
    soe_carry(r, false);
    r->a = soe_adc16(r, ABSI16(r, 0x001Cu, r->y), DP16(r, 0x1Cu));
    DP16(r, 0x48u) = r->a;
    soe_call_rtl(0x8FAF48u, r);   /* probe_metatile_collision */
    if (r->p & SOE_C) {
        SOE_AT(0xAEE7);
        soe_call_rtl(0x8FC2E4u, r);   /* entity_set_position_with_z */
        return;
    }
    SOE_AT(0xAE69);
    r->a = ABSI16(r, 0x0016u, r->y);
    r->p = (uint8_t)((r->p & ~SOE_N) | ((int16_t)r->a < 0 ? SOE_N : 0));
    soe_bit_imm(r, r->a, 1u);
    if ((r->a & 1u) == 0) {
        SOE_AT(0xAE74);
        r->a = ABSI16(r, 0x0012u, r->y);
        r->p = (uint8_t)((r->p & ~SOE_N) | ((int16_t)r->a < 0 ? SOE_N : 0));
        soe_bit_imm(r, r->a, 4u);
        if ((r->a & 4u) == 0) {
            SOE_AT(0xAE7F);
            if (DP16(r, 0x1Au) != 0) {
                SOE_AT(0xAEA0);
                if (DP16(r, 0x1Cu) != 0) {
                    SOE_AT(0xAEC1);
                    r->a = ABSI16(r, 0x001Cu, r->y);
                    DP16(r, 0x48u) = r->a;
                    soe_nz16(r, r->a);
                    soe_call_rtl(0x8FAF48u, r);   /* probe_metatile_collision */
                    if (!(r->p & SOE_C)) {
                        SOE_AT(0xAECC);
                        DP16(r, 0x46u) = ABSI16(r, 0x001Au, r->y);
                        r->a = soe_adc16(r, ABSI16(r, 0x001Cu, r->y), DP16(r, 0x1Cu));
                        DP16(r, 0x48u) = r->a;
                        soe_call_rtl(0x8FAF48u, r);   /* probe_metatile_collision */
                        if (!(r->p & SOE_C)) {
                            sub_8FAEEA_bind(soe_pass(r));
                            return;
                        }
                    }
                } else {
                    SOE_AT(0xAEA4);
                    soe_carry(r, true);
                    r->a = soe_sbc16(r, ABSI16(r, 0x001Cu, r->y), DP16(r, 0x1Au));
                    DP16(r, 0x48u) = r->a;
                    soe_call_rtl(0x8FAF48u, r);   /* probe_metatile_collision */
                    if (!(r->p & SOE_C)) {
                        SOE_AT(0xAEB2);
                        r->a = soe_adc16(r, ABSI16(r, 0x001Cu, r->y), DP16(r, 0x1Au));
                        DP16(r, 0x48u) = r->a;
                        soe_call_rtl(0x8FAF48u, r);   /* probe_metatile_collision */
                        if (!(r->p & SOE_C)) {
                            SOE_AT(0xAEBF);
                            sub_8FAEEA_bind(soe_pass(r));
                            return;
                        }
                    }
                }
            } else {
                SOE_AT(0xAE83);
                r->a = soe_adc16(r, ABSI16(r, 0x001Au, r->y), DP16(r, 0x1Cu));
                DP16(r, 0x46u) = r->a;
                soe_call_rtl(0x8FAF48u, r);   /* probe_metatile_collision */
                if (!(r->p & SOE_C)) {
                    SOE_AT(0xAE90);
                    soe_carry(r, true);
                    r->a = soe_sbc16(r, ABSI16(r, 0x001Au, r->y), DP16(r, 0x1Cu));
                    DP16(r, 0x46u) = r->a;
                    soe_call_rtl(0x8FAF48u, r);   /* probe_metatile_collision */
                    if (!(r->p & SOE_C)) {
                        SOE_AT(0xAE9E);
                        sub_8FAEEA_bind(soe_pass(r));
                        return;
                    }
                }
            }
            SOE_AT(0xAEDE);
            r->a = ABSI16(r, 0x0012u, r->y) | 2u;
            ABSI16(r, 0x0012u, r->y) = r->a;
            soe_nz16(r, r->a);
            SOE_AT(0xAEE7);
            soe_call_rtl(0x8FC2E4u, r);   /* entity_set_position_with_z */
            return;
        }
        SOE_AT(0xAE7C);
        collision_step_success_commit_bind(soe_pass(r));
        return;
    }
    SOE_AT(0xAE71);
    collision_step_success_commit_bind(soe_pass(r));
}
