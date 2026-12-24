/*
 * $91:A0FD alchemy_vfx_particle_orbital_motion_tick, RTS, 16-bit A, 16-bit X and Y.
 * Alchemy spell VFX particle orbital trigonometric motion updater.
 *
 * Updates trigonometric orbital paths for particle clusters in alchemy formula visual effects. Multiplies radius by
 * sine/cosine angles and plays spatial panning audio effects.
 *
 * Drafted from the asm by tools/c-to-rom/draft.mts; the description is the knowledge entry's (confirmed).
 */
#include "soe.h"
#include "soe_ram.h"

void play_sound_bind(soe_regs r);   /* $8C:82DC */

SOE_ENTRY_DB(alchemy_vfx_particle_orbital_motion_tick, 0x9080D2, 0x9081BD)

SOE_BIND(alchemy_vfx_particle_orbital_motion_tick, 0x91A0FD, RTS)
{
    uint16_t saved_a;
    uint16_t saved_a_2;
    uint16_t saved_a_3;
    uint16_t saved_y;
    uint16_t saved_x;
    uint16_t saved_y_2;

    SOE_AT(0xA0FD);
    DP16(r, 0x42u) = ABSI16(r, 0x0016u, r->y);
    r->a = ABSI16(r, 0x0022u, r->y);
    saved_a = r->a;
    SOE_PUSH(0xA105, saved_a);
    ABSI16(r, 0x0022u, r->y) = (uint16_t)(r->a + ABSI16(r, 0x001Au, r->y));
    r->a = ABSI16(r, 0x0020u, r->y);
    saved_a_2 = r->a;
    SOE_PUSH(0xA110, saved_a_2);
    ABSI16(r, 0x0020u, r->y) = (r->a + ABSI16(r, 0x001Cu, r->y)) & 0x00FFu;
    r->a = ABSI16(r, 0x0024u, r->y);
    saved_a_3 = r->a;
    SOE_PUSH(0xA11E, saved_a_3);
    soe_carry(r, false);
    r->a = soe_adc16(r, r->a, ABSI16(r, 0x001Eu, r->y));
    ABSI16(r, 0x0024u, r->y) = r->a;
    for (;;) {
        SOE_AT_LOOP(0xA126, r);
        DP16(r, 0x06u) = saved_a_3;
        r->a = saved_a_2;
        soe_nz16(r, r->a);
        soe_call_rtl(0x80B01Du, r);   /* math_fixed_point_sin_cos_multiply */
        r->x = ABSI16(r, 0x002Cu, r->y);
        SOE_LOAD(0xA130, r->x);
        r->x = ABSI16(r, DIRECT_PAGE_BLOCK_ADDR, r->x);
        SOE_LOAD(0xA136, r->x);
        soe_carry(r, false);
        r->a = soe_adc16(r, DP16(r, 0x02u), ABSI16(r, 0x001Au, r->x));
        DP16(r, 0x02u) = (uint16_t)(r->a + ABSI16(r, 0x0042u, r->x) + (r->p & SOE_C) - DP16(r, 0x59u));
        r->a = DP16(r, 0x04u) >> 1;
        if ((r->a & 0x4000u) != 0) {
            SOE_AT(0xA14D);
            r->a |= 0x8000u;
        }
        SOE_AT(0xA150);
        DP16(r, 0x04u) = (uint16_t)(r->a - saved_a);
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
        SOE_PUSH(0xA175, saved_y);
        r->a = 0x0030u;
        soe_nz16(r, r->a);
        soe_call_rtl(0x9080D2u, r);   /* entity_anim_frame_advance_step */
        soe_call_rtl(0x9081BDu, r);   /* anim_record_draw_sprite_to_oam */
        DP16(r, 0x42u)--;
        r->y = saved_y;
        if (DP16(r, 0x42u) == 0) {
            break;
        }
        SOE_AT(0xA183);
        soe_carry(r, true);
        r->a = soe_sbc16(r, saved_a_3, ABSI16(r, 0x001Eu, r->y));
        if (r->p & SOE_N) {
            break;
        }
        SOE_AT(0xA18B);
        saved_a_3 = r->a;
        SOE_PUSH(0xA18B, saved_a_3);
        saved_a_2 = (uint16_t)(saved_a_2 - ABSI16(r, 0x0018u, r->y));
        SOE_PUSH(0xA193, saved_a_2);
        soe_carry(r, true);
        r->a = soe_sbc16(r, saved_a, ABSI16(r, 0x001Au, r->y));
        saved_a = r->a;
        SOE_PUSH(0xA19B, saved_a);
    }
    SOE_AT(0xA1A0);
    soe_cmp16(r, saved_a, 0x0100u);
    if ((int16_t)(saved_a - 0x0100u) < 0) {
        SOE_AT(0xA1DF);
        r->a = ABSI16(r, 0x0003u, r->y);
        ABSI16(r, DIRECT_PAGE_BLOCK_ADDR, r->y) = r->a;
        soe_nz16(r, r->a);
        soe_carry(r, false);
        return;
    }
    SOE_AT(0xA1A7);
    saved_x = r->x;
    SOE_PUSH(0xA1A7, saved_x);
    saved_y_2 = r->y;
    SOE_PUSH(0xA1A8, saved_y_2);
    r->db = 0x80u;
    r->a = ROM16(0x8C8362u + 0x0088u);
    r->x = 0x0088u;
    soe_nz16(r, r->a);
    if ((int16_t)r->a >= 0) {
        SOE_AT(0xA1B6);
        play_sound_bind(soe_pass(r));
    }
    SOE_AT(0xA1BA);
    r->db = 0x7Eu;
    r->x = (uint16_t)(RAM16(0x002Cu + saved_y_2) + 2u);
    r->y = saved_y_2;
    if (RAM16(r->x) == 0) {
        SOE_AT(0xA1D7);
        RAM16(0x0014u + r->y) += 2u;
        SOE_AT(0xA1DF);
        r->a = ABSI16(r, 0x0003u, r->y);
        ABSI16(r, DIRECT_PAGE_BLOCK_ADDR, r->y) = r->a;
        soe_nz16(r, r->a);
        soe_carry(r, false);
        return;
    }
    SOE_AT(0xA1C7);
    RAM16(0x002Cu + r->y) = r->x;
    RAM16(0x0020u + r->y) = r->d;
    RAM16(0x0022u + r->y) = r->d;
    RAM16(0x0024u + r->y) = r->d;
    SOE_AT(0xA1DF);
    r->a = ABSI16(r, 0x0003u, r->y);
    ABSI16(r, DIRECT_PAGE_BLOCK_ADDR, r->y) = r->a;
    soe_nz16(r, r->a);
    soe_carry(r, false);
}
