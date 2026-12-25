/*
 * $91:A2AF spell_projectile_velocity_vector_update, RTS, 16-bit A, 16-bit X and Y.
 * Spell projectile velocity vector and elevation update step.
 *
 * Applies velocity and gravity vectors to airborne spell projectiles, updating 3D elevation and advancing projectile
 * animation frames.
 *
 * Drafted from the asm by tools/c-to-rom/draft.mts; the description is the knowledge entry's (likely).
 */
#include "soe.h"
#include "soe_ram.h"

void play_sound_bind(soe_regs r);   /* $8C:82DC */

SOE_ENTRY_DB(spell_projectile_velocity_vector_update, 0x9080D2, 0x9081BD)

SOE_BIND(spell_projectile_velocity_vector_update, 0x91A2AF, RTS)
{
    uint16_t saved_a;
    uint16_t saved_a_2;
    uint16_t saved_a_3;
    uint16_t saved_a_4;
    uint16_t saved_a_5;
    uint16_t saved_y;
    uint16_t saved_y_2;
    uint16_t saved_x;
    uint16_t saved_y_3;

    SOE_AT(0xA2AF);
    DP16(r, 0x42u) = ABSI16(r, 0x0016u, r->y);
    r->a = ABSI16(r, 0x0022u, r->y);
    saved_a = r->a;
    SOE_PUSH(0xA2B7, saved_a);
    ABSI16(r, 0x0022u, r->y) = (uint16_t)(r->a + ABSI16(r, 0x001Au, r->y));
    r->a = ABSI16(r, 0x0020u, r->y);
    saved_a_2 = r->a;
    SOE_PUSH(0xA2C2, saved_a_2);
    ABSI16(r, 0x0020u, r->y) = (r->a + ABSI16(r, 0x001Cu, r->y)) & 0x00FFu;
    r->a = ABSI16(r, 0x0024u, r->y);
    saved_a_3 = r->a;
    SOE_PUSH(0xA2D0, saved_a_3);
    soe_carry(r, false);
    r->a = soe_adc16(r, r->a, ABSI16(r, 0x001Eu, r->y));
    ABSI16(r, 0x0024u, r->y) = r->a;
    for (;;) {
        SOE_AT_LOOP(0xA2D8, r);
        DP16(r, 0x06u) = saved_a_3;
        r->a = saved_a_2;
        soe_nz16(r, r->a);
        soe_call_rtl(0x80B01Du, r);   /* math_fixed_point_sin_cos_multiply */
        saved_a_4 = (uint16_t)((DP16(r, 0x02u) ^ 0xFFFFu) + 1u);
        SOE_PUSH(0xA2E8, saved_a_4);
        saved_a_5 = (uint16_t)((DP16(r, 0x04u) ^ 0xFFFFu) + 1u);
        SOE_PUSH(0xA2EF, saved_a_5);
        r->x = ABSI16(r, 0x002Cu, r->y);
        SOE_LOAD(0xA2F0, r->x);
        r->x = ABSI16(r, DIRECT_PAGE_BLOCK_ADDR, r->x);
        SOE_LOAD(0xA2F6, r->x);
        soe_carry(r, false);
        r->a = soe_adc16(r, DP16(r, 0x02u), ABSI16(r, 0x001Au, r->x));
        DP16(r, 0x02u) = (uint16_t)(r->a + ABSI16(r, 0x0042u, r->x) + (r->p & SOE_C) - DP16(r, 0x59u));
        soe_carry(r, (DP16(r, 0x04u) & 0x8000u) != 0);
        DP16(r, 0x04u) = (uint16_t)(DP16(r, 0x04u) << 1);
        DP16(r, 0x04u) = (uint16_t)(((DP16(r, 0x04u) >> 1) | ((r->p & SOE_C) ? 0x8000 : 0)) - saved_a);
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
        r->x = ABSI16(r, 0x002Cu, saved_y);
        SOE_LOAD(0xA33F, r->x);
        r->x = ABSI16(r, DIRECT_PAGE_BLOCK_ADDR, r->x);
        SOE_LOAD(0xA345, r->x);
        soe_carry(r, false);
        r->a = soe_adc16(r, DP16(r, 0x02u), ABSI16(r, 0x001Au, r->x));
        DP16(r, 0x02u) = (uint16_t)(r->a + ABSI16(r, 0x0042u, r->x) + (r->p & SOE_C) - DP16(r, 0x59u));
        soe_carry(r, (DP16(r, 0x04u) & 0x8000u) != 0);
        DP16(r, 0x04u) = (uint16_t)(DP16(r, 0x04u) << 1);
        DP16(r, 0x04u) = (uint16_t)(((DP16(r, 0x04u) >> 1) | ((r->p & SOE_C) ? 0x8000 : 0)) - saved_a);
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
        SOE_PUSH(0xA37E, saved_y_2);
        r->a = 0x0030u;
        r->x = saved_y;
        r->y = saved_y;
        soe_nz16(r, r->x);
        soe_call_rtl(0x9081BDu, r);   /* anim_record_draw_sprite_to_oam */
        DP16(r, 0x42u)--;
        r->y = saved_y_2;
        if (DP16(r, 0x42u) == 0) {
            break;
        }
        SOE_AT(0xA389);
        soe_carry(r, true);
        r->a = soe_sbc16(r, saved_a_3, ABSI16(r, 0x001Eu, r->y));
        if (r->p & SOE_N) {
            break;
        }
        SOE_AT(0xA391);
        saved_a_3 = r->a;
        SOE_PUSH(0xA391, saved_a_3);
        saved_a_2 = (uint16_t)(saved_a_2 - ABSI16(r, 0x0018u, r->y));
        SOE_PUSH(0xA399, saved_a_2);
        soe_carry(r, true);
        r->a = soe_sbc16(r, saved_a, ABSI16(r, 0x001Au, r->y));
        saved_a = r->a;
        SOE_PUSH(0xA3A1, saved_a);
    }
    SOE_AT(0xA3A6);
    soe_cmp16(r, saved_a, 0x0100u);
    if ((int16_t)(saved_a - 0x0100u) < 0) {
        SOE_AT(0xA3E5);
        r->a = ABSI16(r, 0x0003u, r->y);
        ABSI16(r, DIRECT_PAGE_BLOCK_ADDR, r->y) = r->a;
        soe_nz16(r, r->a);
        soe_carry(r, false);
        return;
    }
    SOE_AT(0xA3AD);
    saved_x = r->x;
    SOE_PUSH(0xA3AD, saved_x);
    saved_y_3 = r->y;
    SOE_PUSH(0xA3AE, saved_y_3);
    r->db = 0x80u;
    r->a = ROM16(0x8C8362u + 0x0088u);
    r->x = 0x0088u;
    soe_nz16(r, r->a);
    if ((int16_t)r->a >= 0) {
        SOE_AT(0xA3BC);
        play_sound_bind(soe_pass(r));
    }
    SOE_AT(0xA3C0);
    r->db = 0x7Eu;
    r->x = (uint16_t)(RAM16(0x002Cu + saved_y_3) + 2u);
    r->y = saved_y_3;
    if (RAM16(r->x) == 0) {
        SOE_AT(0xA3DD);
        RAM16(0x0014u + r->y) += 2u;
        SOE_AT(0xA3E5);
        r->a = ABSI16(r, 0x0003u, r->y);
        ABSI16(r, DIRECT_PAGE_BLOCK_ADDR, r->y) = r->a;
        soe_nz16(r, r->a);
        soe_carry(r, false);
        return;
    }
    SOE_AT(0xA3CD);
    RAM16(0x002Cu + r->y) = r->x;
    RAM16(0x0020u + r->y) = r->d;
    RAM16(0x0022u + r->y) = r->d;
    RAM16(0x0024u + r->y) = r->d;
    SOE_AT(0xA3E5);
    r->a = ABSI16(r, 0x0003u, r->y);
    ABSI16(r, DIRECT_PAGE_BLOCK_ADDR, r->y) = r->a;
    soe_nz16(r, r->a);
    soe_carry(r, false);
}
