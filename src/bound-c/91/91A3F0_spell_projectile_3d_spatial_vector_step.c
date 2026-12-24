/*
 * $91:A3F0 spell_projectile_3d_spatial_vector_step, RTS, 16-bit A, 16-bit X and Y.
 * Advances spell projectile 3D coordinates (X, Y, Z elevation) along its velocity vector.
 *
 * Low confidence — Advances spell projectile 3D coordinates (X, Y, Z elevation) along its velocity vector.
 *
 * Drafted from the asm by tools/c-to-rom/draft.mts; the description is the knowledge entry's (guess).
 */
#include "soe.h"
#include "soe_ram.h"

SOE_ENTRY_DB(spell_projectile_3d_spatial_vector_step, 0x9080D2, 0x9081BD)

SOE_BIND(spell_projectile_3d_spatial_vector_step, 0x91A3F0, RTS)
{
    uint16_t saved_a;
    uint16_t saved_a_2;
    uint16_t saved_a_3;
    uint16_t saved_a_4;
    uint16_t saved_a_5;
    uint16_t saved_y;
    uint16_t saved_y_2;

    SOE_AT(0xA3F0);
    DP16(r, 0x42u) = ABSI16(r, 0x0016u, r->y);
    r->a = ABSI16(r, 0x0022u, r->y);
    saved_a = r->a;
    SOE_PUSH(0xA3F8, saved_a);
    ABSI16(r, 0x0022u, r->y) = (uint16_t)(r->a - ABSI16(r, 0x001Au, r->y));
    r->a = ABSI16(r, 0x0020u, r->y);
    saved_a_2 = r->a;
    SOE_PUSH(0xA403, saved_a_2);
    ABSI16(r, 0x0020u, r->y) = (r->a + ABSI16(r, 0x001Cu, r->y)) & 0x00FFu;
    r->a = ABSI16(r, 0x0024u, r->y);
    saved_a_3 = r->a;
    SOE_PUSH(0xA411, saved_a_3);
    soe_carry(r, true);
    r->a = soe_sbc16(r, r->a, ABSI16(r, 0x001Eu, r->y));
    ABSI16(r, 0x0024u, r->y) = r->a;
    for (;;) {
        SOE_AT_LOOP(0xA419, r);
        DP16(r, 0x06u) = saved_a_3;
        r->a = saved_a_2;
        soe_nz16(r, r->a);
        soe_call_rtl(0x80B01Du, r);   /* math_fixed_point_sin_cos_multiply */
        saved_a_4 = (uint16_t)((DP16(r, 0x02u) ^ 0xFFFFu) + 1u);
        SOE_PUSH(0xA429, saved_a_4);
        saved_a_5 = (uint16_t)((DP16(r, 0x04u) ^ 0xFFFFu) + 1u);
        SOE_PUSH(0xA430, saved_a_5);
        r->x = DP16(r, 0x4Cu);
        soe_carry(r, false);
        r->a = soe_adc16(r, DP16(r, 0x02u), ABSI16(r, 0x001Au, r->x));
        DP16(r, 0x02u) = (uint16_t)(r->a + ABSI16(r, 0x0042u, r->x) + (r->p & SOE_C) - DP16(r, 0x59u));
        r->a = (uint16_t)((DP16(r, 0x04u) ^ 0xFFFFu) + 1u);
        DP16(r, 0x12u) = r->a;
        soe_carry(r, (DP16(r, 0x12u) & 0x8000u) != 0);
        DP16(r, 0x12u) = (uint16_t)(DP16(r, 0x12u) << 1);
        DP16(r, 0x04u) = (uint16_t)(((r->a >> 1) | ((r->p & SOE_C) ? 0x8000 : 0)) - saved_a);
        soe_carry(r, true);
        r->a = soe_sbc16(r, (ABSI16(r, 0x001Eu, r->x) ^ 0x7FFFu) >> 4, 0x0800u);
        r->a = (uint16_t)(r->a - DP16(r, 0x5Bu) - 1u + (r->p & SOE_C));
        soe_carry(r, false);
        r->a = soe_adc16(r, r->a, ABSI16(r, 0x001Cu, r->x));
        r->a = soe_adc16(r, r->a, ABSI16(r, 0x0044u, r->x));
        r->a = soe_adc16(r, r->a, DP16(r, 0x04u));
        DP16(r, 0x04u) = r->a;
        DP16(r, 0x06u) = 0x0030u;
        saved_y = r->y;
        r->a = 0x0030u;
        soe_nz16(r, r->a);
        soe_call_rtl(0x9080D2u, r);   /* entity_anim_frame_advance_step */
        soe_call_rtl(0x9081BDu, r);   /* anim_record_draw_sprite_to_oam */
        DP16(r, 0x04u) = saved_a_5;
        DP16(r, 0x02u) = saved_a_4;
        r->x = DP16(r, 0x4Cu);
        soe_carry(r, false);
        r->a = soe_adc16(r, DP16(r, 0x02u), ABSI16(r, 0x001Au, r->x));
        DP16(r, 0x02u) = (uint16_t)(r->a + ABSI16(r, 0x0042u, r->x) + (r->p & SOE_C) - DP16(r, 0x59u));
        r->a = (uint16_t)((DP16(r, 0x04u) ^ 0xFFFFu) + 1u);
        DP16(r, 0x12u) = r->a;
        soe_carry(r, (DP16(r, 0x12u) & 0x8000u) != 0);
        DP16(r, 0x12u) = (uint16_t)(DP16(r, 0x12u) << 1);
        DP16(r, 0x04u) = (uint16_t)(((r->a >> 1) | ((r->p & SOE_C) ? 0x8000 : 0)) - saved_a);
        soe_carry(r, true);
        r->a = soe_sbc16(r, (ABSI16(r, 0x001Eu, r->x) ^ 0x7FFFu) >> 4, 0x0800u);
        r->a = (uint16_t)(r->a - DP16(r, 0x5Bu) - 1u + (r->p & SOE_C));
        soe_carry(r, false);
        r->a = soe_adc16(r, r->a, ABSI16(r, 0x001Cu, r->x));
        r->a = soe_adc16(r, r->a, ABSI16(r, 0x0044u, r->x));
        r->a = soe_adc16(r, r->a, DP16(r, 0x04u));
        DP16(r, 0x04u) = r->a;
        DP16(r, 0x06u) = 0x0030u;
        saved_y_2 = saved_y;
        SOE_PUSH(0xA4C1, saved_y_2);
        r->a = 0x0030u;
        r->y = saved_y;
        soe_nz16(r, r->a);
        soe_call_rtl(0x9080D2u, r);   /* entity_anim_frame_advance_step */
        soe_call_rtl(0x9081BDu, r);   /* anim_record_draw_sprite_to_oam */
        DP16(r, 0x42u)--;
        r->y = saved_y_2;
        if (DP16(r, 0x42u) == 0) {
            break;
        }
        SOE_AT(0xA4CF);
        soe_carry(r, true);
        r->a = soe_sbc16(r, saved_a, ABSI16(r, 0x001Au, r->y));
        DP16(r, 0x12u) = r->a;
        r->a = saved_a_3 >> 1;
        if ((int16_t)(r->a - DP16(r, 0x12u)) >= 0) {
            break;
        }
        SOE_AT(0xA4DE);
        saved_a = DP16(r, 0x12u);
        SOE_PUSH(0xA4E0, saved_a);
        saved_a_3 = (uint16_t)(saved_a_3 - ABSI16(r, 0x001Eu, r->y));
        SOE_PUSH(0xA4E8, saved_a_3);
        soe_carry(r, false);
        r->a = soe_adc16(r, saved_a_2, ABSI16(r, 0x0018u, r->y));
        saved_a_2 = r->a;
        SOE_PUSH(0xA4F0, saved_a_2);
    }
    SOE_AT(0xA4F5);
    if ((int16_t)saved_a >= 0) {
        SOE_AT(0xA504);
        r->a = ABSI16(r, 0x0003u, r->y);
        ABSI16(r, DIRECT_PAGE_BLOCK_ADDR, r->y) = r->a;
        soe_nz16(r, r->a);
        soe_carry(r, false);
        return;
    }
    SOE_AT(0xA4FC);
    ABSI16(r, 0x0014u, r->y) += 2u;
    SOE_AT(0xA504);
    r->a = ABSI16(r, 0x0003u, r->y);
    ABSI16(r, DIRECT_PAGE_BLOCK_ADDR, r->y) = r->a;
    soe_nz16(r, r->a);
    soe_carry(r, false);
}
