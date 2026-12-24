/*
 * $8F:AD9F dispatch_tile_drift_vector, RTL, 16-bit A, 16-bit X and Y.
 * Evaluate collision bit 13 and dispatch conveyor or diagonal stairs drift.
 *
 * Dispatches forced movement impulses from metatiles flagged with Always-Walkable / Drift (bit 13 = `0x2000`): - Tiles
 * with bit 13 force tile passability geometry to `0x00` (open via `$90:9E73`). - Reinterprets the low nibble (bits 3..0)
 * as a 16-entry direction vector dispatched through table `$8F:AF28`. - Handles conveyor belts (Omnitopia pipes, volcano
 * slides, Ivor Tower conveyors: directions `0x8`..`0xF`). - Handles diagonal 45-degree stairway shears (`0x1` and
 * `0x2`), synchronizing vertical displacement $\Delta dy$ with horizontal velocity $dx$ along isometric stair ramps. -
 * Verifies proposed displacement against target collision cell via `$8FAF48` before committing.
 *
 * Drafted from the asm by tools/c-to-rom/draft.mts; the description is the knowledge entry's (confirmed).
 */
#include "soe.h"
#include "soe_ram.h"

void collision_step_success_commit_bind(soe_regs r);   /* $8F:AF0E */
void sub_8FAEEA_bind(soe_regs r);   /* $8F:AEEA */

SOE_ENTRY_DB(dispatch_tile_drift_vector, 0x8FAF0E, 0x8FAF48, 0x8FAEEA, 0x8FC2E4)

SOE_BIND(dispatch_tile_drift_vector, 0x8FAD9F, RTL)
{
    SOE_AT(0xAD9F);
    r->a = ABSI16(r, 0x003Cu, r->y);
    if ((r->a & 0x2000u) != 0) {
        SOE_AT(0xADAA);
        r->a = (uint16_t)((r->a & 0x000Fu) << 1);
        r->x = r->a;
        SOE_LOAD(0xADAE, r->x);
        soe_nz16(r, r->x);
        soe_carry(r, false);
        soe_call_rtl(0x8F0000u | LONG16(0x8F0000u | (0xAF28u + r->x)), r);   /* a jump: the handler returns for this routine */
        return;
    }
    SOE_AT(0xADA7);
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
