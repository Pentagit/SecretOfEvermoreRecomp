/*
 * $80:CBD1 mode7_flight_waypoint_path_step, RTS, 16-bit A, 16-bit X and Y.
 * Mode 7 cutscene flight waypoint path stepper.
 *
 * Steps through waypoint coordinates and timers in table `$80:CAAD` during scripted Mode 7 flight sequences (`$0E70 >=
 * 10`).
 *
 * Drafted from the asm by tools/c-to-rom/draft.mts; the description is the knowledge entry's (likely).
 */
#include "soe.h"
#include "soe_ram.h"

#define BGMODE      0x2105u
#define CGADSUB     0x2131u
#define HDMAEN      0x420Cu
#define HVBJOY      0x4212u
#define INIDISP     0x2100u
#define M7A         0x211Bu
#define M7B         0x211Cu
#define M7C         0x211Du
#define M7D         0x211Eu
#define M7X         0x211Fu
#define M7Y         0x2120u
#define TM          0x212Cu
#define TS          0x212Du

void calc_quadratic_attenuation_from_timer_bind(soe_regs r);   /* $80:C3E2 */
void camera_accumulate_fractional_subpixel_scroll_bind(soe_regs r);   /* $80:C48D */
void apu_fade_volume_step_from_scene_timer_bind(soe_regs r);   /* $80:C40A */
void ppu_fade_brightness_step_from_scene_timer_bind(soe_regs r);   /* $80:C450 */
void joypad_acknowledge_or_clear_buttons_bind(soe_regs r);   /* $80:8597 */
void enable_nmi_auto_joypad_bind(soe_regs r);   /* $80:8507 */
void hide_window_frame_sprites_bind(soe_regs r);   /* $80:D763 */
void mode7_aircraft_banking_roll_matrix_calc_bind(soe_regs r);   /* $80:D8AA */
void mode7_flight_compass_needle_smooth_tracking_step_bind(soe_regs r);   /* $80:DEC4 */
void oam_finalize_and_blank_unused_bind(soe_regs r);   /* $80:8FEE */
void vram_oam_buffer_dma_commit_on_nmi_bind(soe_regs r);   /* $80:8F85 */
void fade_brightness_step_towards_target_bind(soe_regs r);   /* $80:DE96 */

SOE_WRAM_DB(mode7_flight_waypoint_path_step)

SOE_ENTRY_DB(mode7_flight_waypoint_path_step, 0x80C35E, 0x80C3E2, 0x8C81FD, 0x80CDF3, 0x808507, 0x808E9A, 0x80D7B0, 0x80D8AA, 0x80DBB3, 0x80CE35, 0x80DEC4, 0x80858C, 0x808F85, 0x80C4A3, 0x80DE1B)

SOE_BIND(mode7_flight_waypoint_path_step, 0x80CBD1, RTS)
{
    uint16_t before;
    uint16_t saved_a;
    uint16_t saved_a_2;
    uint16_t saved_a_3;
    uint16_t saved_a_4;
    uint16_t saved_a_5;
    uint16_t saved_a_6;
    uint16_t pulled;
    uint16_t pulled_2;
    bool kept;
    bool kept_2;

    SOE_AT(0xCBD1);
    r->a = ABS16(r, MODE7_FLIGHT_STATE_ADDR);
    if (r->a != 0) {
        SOE_AT(0xCBD9);
        if ((int16_t)(r->a - 0x000Au) >= 0) {
            SOE_AT(0xCBE1);
            soe_carry(r, true);
            r->a = soe_sbc16(r, r->a, 0x000Au);
            r->x = (uint16_t)(r->a << 1);
            SOE_LOAD(0xCBE6, r->x);
            DP16(r, 0x26u) = ROM16(0x80CAADu + r->x);
            DP16(r, 0x28u) = 0x0080u;
            r->y = ABS16(r, MODE7_DEPARTURE_MAP_Y_ADDR);
            SOE_LOAD(0xCBF2, r->y);
            ABS16(r, MODE7_FLIGHT_PITCH_ANGLE_ADDR)--;
            soe_carry(r, (r->a & 0x8000u) != 0);
            if (ABS16(r, MODE7_FLIGHT_PITCH_ANGLE_ADDR) == 0) {
                SOE_AT(0xCBFA);
                r->y += 2u;
                r->a = LONG16(SOE_DPPTR(r, 0x26u) + r->y);
                soe_nz16(r, r->a);
                if (r->a != 0) {
                    SOE_AT(0xCC00);
                    if (r->p & SOE_N) {
                        SOE_AT(0xCC02);
                        soe_cmp16(r, r->a, 0xFFFFu);
                        if (r->a != 0xFFFFu) {
                            SOE_AT(0xCC3F);
                            ABS16(r, AUDIO_TARGET_VOLUME_ADDR) = 0x8000u;
                            r->y += 2u;
                            r->a = LONG16(SOE_DPPTR(r, 0x26u) + r->y);
                            if (r->a == 0) {
                                goto at_CC5B;
                            }
                        } else {
                            SOE_AT(0xCC07);
                            r->y += 2u;
                            ABS16(r, MODE7_CAMERA_WORLD_X_ADDR) = (uint16_t)(((((LONG16(SOE_DPPTR(r, 0x26u) + r->y) << 1) | 1u)
                                << 2) - 0x0080u) << 1);
                            r->y += 2u;
                            soe_carry(r, true);
                            r->a = soe_sbc16(r, (uint16_t)(((LONG16(SOE_DPPTR(r, 0x26u) + r->y) << 1) | 1u) << 2), 0x00E0u);
                            ABS16(r, MODE7_CAMERA_WORLD_Y_ADDR) = (uint16_t)(r->a << 1);
                            r->y += 2u;
                            ABS16(r, MODE7_SCENE_TRANSITION_STEP_ADDR) = LONG16(SOE_DPPTR(r, 0x26u) + r->y);
                            r->y += 2u;
                            kept = (r->a & 0x8000u) != 0;
                            r->a = LONG16(SOE_DPPTR(r, 0x26u) + r->y);
                            DP16(r, 0xBBu) = r->a;
                            ABS16(r, MODE7_CAMERA_HEADING_ANGLE_ADDR) = r->a;
                            r->y += 2u;
                            r->a = LONG16(SOE_DPPTR(r, 0x26u) + r->y);
                            soe_carry(r, kept);
                            if (r->a == 0) {
                                goto at_CC5B;
                            }
                            SOE_AT(0xCC3D);
                        }
                    }
                    SOE_AT(0xCC4B);
                    ABS16(r, MODE7_FLIGHT_PITCH_ANGLE_ADDR) = r->a;
                    r->y += 2u;
                    ABS16(r, MODE7_DEPARTURE_MAP_Y_ADDR) = r->y;
                    goto at_CC53;
                }
            at_CC5B:
                SOE_AT(0xCC5B);
                r->a = soe_db_read16(r, 0x4000u);
                ABS16(r, JOYPAD1_HELD_ADDR) = r->a;
                soe_nz16(r, r->a);
                goto at_CD04;
            }
        at_CC53:
            SOE_AT(0xCC53);
            r->a = LONG16(SOE_DPPTR(r, 0x26u) + r->y);
            ABS16(r, JOYPAD1_HELD_ADDR) = r->a;
            soe_nz16(r, r->a);
            goto at_CD04;
        }
        SOE_AT(0xCBDE);
        SOE_AT(0xCC64);
        if (r->a != 5u) {
            SOE_AT(0xCC9A);
            soe_cmp16(r, r->a, 4u);
            if (r->a == 4u) {
                SOE_AT(0xCCA5);
                r->a = ABS16(r, MODE7_FLIGHT_PITCH_ANGLE_ADDR);
                soe_cmp16(r, r->a, 0x0180u);
                if ((int16_t)(r->a - 0x0180u) >= 0) {
                    SOE_AT(0xCCAD);
                    ABS16(r, JOYPAD1_TRIGGERED_ADDR) = 0x0080u;
                    r->x = 0x0080u;
                    soe_nz16(r, r->x);
                    goto at_CE1B;
                }
                SOE_AT(0xCCB6);
                soe_call_rtl(0x80C35Eu, r);   /* mode7_camera_altitude_zoom_perspective_calc */
                calc_quadratic_attenuation_from_timer_bind(soe_pass(r));
                r->a = ABS16(r, MODE7_CAMERA_PAN_DEFAULT_SPEED_ADDR);
                before = r->a;
                r->a = (uint16_t)(before << 1);
                soe_nz16(r, r->a);
                soe_carry(r, (before & 0x8000u) != 0);
                camera_accumulate_fractional_subpixel_scroll_bind(soe_pass(r));
                apu_fade_volume_step_from_scene_timer_bind(soe_pass(r));
                ppu_fade_brightness_step_from_scene_timer_bind(soe_pass(r));
                r->a = ABS16(r, MODE7_FLIGHT_PITCH_ANGLE_ADDR);
                if ((int16_t)(r->a - 0x0178u) >= 0) {
                    SOE_AT(0xCCD6);
                    ABS16(r, JOYPAD1_TRIGGERED_ADDR) = (uint16_t)((r->a ^ 0x017Fu) << 1);
                }
                SOE_AT(0xCCDD);
                ABS16(r, AUDIO_TARGET_VOLUME_ADDR) = (DP16(r, 0x02u) >> 5) | 0x8000u;
                soe_carry(r, true);
                r->a = soe_sbc16(r, 0x0096u, ABS16(r, MODE7_SCENE_TRANSITION_STEP_ADDR));
                r->y = (uint16_t)(r->a << 2);
                kept_2 = ((r->a << 1) & 0x8000u) != 0;
                r->a = 0x002Cu;
                soe_nz16(r, r->a);
                soe_carry(r, kept_2);
                soe_call_rtl(0x8C81FDu, r);   /* apu_command_handshake */
                ABS16(r, MODE7_FLIGHT_PITCH_ANGLE_ADDR)++;
            } else {
                SOE_AT(0xCC9F);
                ABS16(r, MODE7_FLIGHT_STATE_ADDR) = 0u;
            }
        } else {
            SOE_AT(0xCC69);
            r->a = ABS16(r, MODE7_SCENE_TRANSITION_STEP_ADDR);
            soe_cmp16(r, r->a, 0x0030u);
            if ((int16_t)(r->a - 0x0030u) < 0) {
                SOE_AT(0xCC77);
                r->a = r->a >> 1;
                soe_cmp16(r, r->a, 0x0010u);
                if ((int16_t)(r->a - 0x0010u) >= 0) {
                    SOE_AT(0xCC8C);
                    r->a = ABS16(r, PPU_FRAME_COUNTER_LOW_ADDR) & 1u;
                    soe_nz16(r, r->a);
                    if (r->a != 0) {
                        SOE_AT(0xCC94);
                        ABS16(r, JOYPAD1_HELD_ADDR) = 0u;
                        goto at_CD04;
                    }
                } else {
                    SOE_AT(0xCC7D);
                    ABS16(r, JOYPAD1_TRIGGERED_ADDR) = r->a;
                    ABS16(r, AUDIO_TARGET_VOLUME_ADDR) = 0u;
                }
                SOE_AT(0xCC83);
                ABS16(r, JOYPAD1_HELD_ADDR) = 0x8000u;
                r->a = 0x8000u;
                soe_nz16(r, r->a);
                goto at_CD04;
            }
            SOE_AT(0xCC71);
            ABS16(r, MODE7_FLIGHT_STATE_ADDR) = 0u;
        }
    } else {
        SOE_AT(0xCBD6);
    }
    SOE_AT(0xCCFE);
    r->a = ABS16(r, JOYPAD1_HELD_ADDR) & 0xBFFFu;
    soe_nz16(r, r->a);
at_CD04:
    SOE_AT(0xCD04);
    soe_bit_imm(r, r->a, 0x0800u);
    if ((r->a & 0x0800u) != 0) {
        SOE_AT(0xCD09);
        saved_a = r->a;
        SOE_PUSH(0xCD09, saved_a);
        soe_call_rts(0x80CD81u, r);   /* camera_alt_velocity_accelerate_and_clamp */
        r->a = saved_a;
        soe_nz16(r, r->a);
    }
    SOE_AT(0xCD0E);
    soe_bit_imm(r, r->a, 0x0400u);
    if ((r->a & 0x0400u) != 0) {
        SOE_AT(0xCD13);
        saved_a_2 = r->a;
        SOE_PUSH(0xCD13, saved_a_2);
        soe_call_rts(0x80CD9Du, r);   /* camera_alt_velocity_decelerate_and_clamp_neg */
        r->a = saved_a_2;
        soe_nz16(r, r->a);
    }
    SOE_AT(0xCD18);
    soe_bit_imm(r, r->a, 0x0200u);
    if ((r->a & 0x0200u) != 0) {
        SOE_AT(0xCD1D);
        saved_a_3 = r->a;
        SOE_PUSH(0xCD1D, saved_a_3);
        soe_call_rts(0x80CDDAu, r);   /* camera_pan_velocity_accel_step_b */
        r->a = saved_a_3;
        soe_nz16(r, r->a);
    }
    SOE_AT(0xCD22);
    soe_bit_imm(r, r->a, 0x0100u);
    if ((r->a & 0x0100u) != 0) {
        SOE_AT(0xCD27);
        saved_a_4 = r->a;
        SOE_PUSH(0xCD27, saved_a_4);
        soe_call_rts(0x80CDB9u, r);   /* camera_alt_scroll_velocity_decelerate_and_clamp */
        r->a = saved_a_4;
        soe_nz16(r, r->a);
    }
    SOE_AT(0xCD2C);
    soe_bit_imm(r, r->a, 0x0080u);
    if ((r->a & 0x0080u) != 0) {
        SOE_AT(0xCD31);
        saved_a_5 = r->a;
        SOE_PUSH(0xCD31, saved_a_5);
        soe_call_rts(0x80CE0Fu, r);   /* scene_transition_step_decrement */
        r->a = saved_a_5;
        soe_nz16(r, r->a);
    }
    SOE_AT(0xCD36);
    soe_bit_imm(r, r->a, 0x8000u);
    if ((r->a & 0x8000u) != 0) {
        SOE_AT(0xCD3B);
        saved_a_6 = r->a;
        SOE_PUSH(0xCD3B, saved_a_6);
        soe_call_rts(0x80CDF3u, r);   /* scene_transition_timer_increment_and_trigger */
        r->a = saved_a_6;
    }
    SOE_AT(0xCD40);
    if ((r->a & 0x0030u) == 0) {
        SOE_AT(0xCD4F);
        if ((r->a & 0x4000u) == 0) {
            SOE_AT(0xCD57);
            if ((r->a & 0x0040u) == 0) {
                SOE_AT(0xCD64);
                r->x = ABS16(r, MODE7_CAMERA_PAN_DEFAULT_SPEED_ADDR);
                ABS16(r, MODE7_CAMERA_PAN_MAX_SPEED_ADDR) = r->x;
                soe_nz16(r, r->x);
            } else {
                SOE_AT(0xCD5C);
                r->x = ABS16(r, MODE7_CAMERA_BOOST_SPEED_ADDR);
                ABS16(r, MODE7_CAMERA_PAN_MAX_SPEED_ADDR) = r->x;
                soe_nz16(r, r->x);
            }
            SOE_AT(0xCD6A);
            soe_bit_imm(r, r->a, 0x1000u);
            if ((r->a & 0x1000u) == 0) {
                SOE_AT(0xCD80);
                return;
            }
            SOE_AT(0xCD6F);
            r->a = 0x1000u;
            soe_nz16(r, r->a);
            joypad_acknowledge_or_clear_buttons_bind(soe_pass(r));
            r->a = ABS16(r, MODE7_FLIGHT_HUD_VISIBLE_ADDR) ^ 1u;
            ABS16(r, MODE7_FLIGHT_HUD_VISIBLE_ADDR) = r->a;
            soe_nz16(r, r->a);
            return;
        }
        SOE_AT(0xCD54);
        SOE_AT(0xCE23);
        r->a = ABS16(r, MODE7_FLIGHT_STATE_ADDR);
        soe_cmp16(r, r->a, 0x000Au);
        if ((int16_t)(r->a - 0x000Au) >= 0) {
            SOE_AT(0xCE30);
            soe_call_rts(0x80DDF8u, r);   /* fade_screen_to_black_sync */
            SOE_AT(0xCE33);
            pulled_2 = soe_pull16(0x80CE33u);
            r->a = pulled_2;
            soe_nz16(r, r->a);
            return;
        }
        SOE_AT(0xCE2B);
        soe_call_rts(0x80DE1Bu, r);
        SOE_AT(0xCE33);
        pulled_2 = soe_pull16(0x80CE33u);
        r->a = pulled_2;
        soe_nz16(r, r->a);
        return;
    }
    SOE_AT(0xCD45);
    r->a = 0x0030u;
    soe_nz16(r, r->a);
    joypad_acknowledge_or_clear_buttons_bind(soe_pass(r));
    SOE_AT(0xCE18);
    soe_call_rts(0x80DDF8u, r);   /* fade_screen_to_black_sync */
at_CE1B:
    SOE_AT(0xCE1B);
    enable_nmi_auto_joypad_bind(soe_pass(r));
    pulled = soe_pull16(0x80CE1Fu);
    r->a = pulled;
    soe_nz16(r, r->a);
    SOE_AT(0xC1A2);
    r->p |= SOE_M;
    do {
        SOE_AT_LOOP(0xC1A4, r);
        soe_set_a8(r, soe_db_read8(r, HVBJOY));
        soe_nz8(r, SOE_A8(r));
    } while ((int8_t)SOE_A8(r) >= 0);
    SOE_AT(0xC1A9);
    ABS8(r, JOYPAD1_TRIGGERED_ADDR) = 0u;
    soe_db_write8(r, INIDISP, 0u);
    DP8(r, 0x72u) = 0u;
    soe_db_write8(r, HDMAEN, 0u);
    soe_db_write8(r, BGMODE, 7u);
    soe_db_write8(r, TM, 0x11u);
    soe_db_write8(r, TS, 1u);
    soe_db_write8(r, CGADSUB, 0x10u);
    soe_set_a8(r, 0x10u);
    r->p &= (uint8_t)~SOE_M;
    ABS16(r, AUDIO_TARGET_VOLUME_ADDR) = 0x800Fu;
    r->a = 0x800Fu;
    r->p |= SOE_M;
    ABS8(r, JOYPAD1_TRIGGERED_ADDR) = 0x80u;
    soe_db_write8(r, INIDISP, 0x80u);
    soe_set_a8(r, 0x80u);
    r->p &= (uint8_t)~SOE_M;
    soe_nz8(r, SOE_A8(r));
    soe_call_rtl(0x808E9Au, r);   /* map_decompression_terrain_collision_words_dma */
    r->p |= SOE_M;
    ABS8(r, JOYPAD1_TRIGGERED_ADDR) = 0u;
    soe_db_write8(r, INIDISP, 0u);
    r->p &= (uint8_t)~SOE_M;
    r->a = ABS16(r, MODE7_FLIGHT_HUD_VISIBLE_ADDR);
    soe_nz16(r, r->a);
    if (r->a == 0) {
        SOE_AT(0xC1F1);
        soe_call_rts(0x80D7B0u, r);   /* mode7_sky_color_gradient_and_fade_cgram_dma */
        hide_window_frame_sprites_bind(soe_pass(r));
    }
    SOE_AT(0xC1F7);
    soe_call_rts(0x80DA9Au, r);   /* camera_rotated_pan_step */
    mode7_aircraft_banking_roll_matrix_calc_bind(soe_pass(r));
    soe_call_rts(0x80DBB3u, r);   /* mode7_flight_speed_and_altitude_throttle_update */
    soe_call_rts(0x80CE35u, r);   /* screen_scroll_and_shake_step */
    mode7_flight_compass_needle_smooth_tracking_step_bind(soe_pass(r));
    soe_call_rts(0x80D786u, r);   /* dialog_window_slide_transition_step */
    oam_finalize_and_blank_unused_bind(soe_pass(r));
    DP16(r, 0x2Eu) = 0x6000u;
    DP16(r, 0x30u) = 0x65FFu;
    r->a = 0x65FFu;
    soe_nz16(r, r->a);
    soe_call_rtl(0x808DB5u, r);   /* map_tile_index_from_world_coordinates */
    DP16(r, 0x2Eu) = 0x6700u;
    DP16(r, 0x30u) = 0x6FFFu;
    r->a = 0x6FFFu;
    soe_nz16(r, r->a);
    soe_call_rtl(0x808DB5u, r);   /* map_tile_index_from_world_coordinates */
    soe_call_rts(0x80C6D2u, r);   /* mode7_flight_aircraft_sprite_animation_tick */
    r->p |= SOE_M;
    soe_db_write8(r, M7A, ABS8(r, MODE7_SHADOW_MATRIX_M7A_ADDR));
    soe_db_write8(r, M7A, ABS8(r, MODE7_SHADOW_MATRIX_M7A_ADDR + 1u));
    soe_db_write8(r, M7B, ABS8(r, MODE7_SHADOW_MATRIX_M7B_ADDR));
    soe_db_write8(r, M7B, ABS8(r, MODE7_SHADOW_MATRIX_M7B_ADDR + 1u));
    soe_db_write8(r, M7C, ABS8(r, MODE7_SHADOW_MATRIX_M7C_ADDR));
    soe_db_write8(r, M7C, ABS8(r, MODE7_SHADOW_MATRIX_M7C_ADDR + 1u));
    soe_db_write8(r, M7D, ABS8(r, MODE7_SHADOW_MATRIX_M7D_ADDR));
    soe_db_write8(r, M7D, ABS8(r, MODE7_SHADOW_MATRIX_M7D_ADDR + 1u));
    soe_db_write8(r, M7X, ABS8(r, MODE7_CENTER_X_ADDR));
    soe_db_write8(r, M7X, ABS8(r, MODE7_CENTER_X_ADDR + 1u));
    soe_db_write8(r, M7Y, ABS8(r, MODE7_CENTER_Y_ADDR));
    soe_set_a8(r, ABS8(r, MODE7_CENTER_Y_ADDR + 1u));
    soe_db_write8(r, M7Y, SOE_A8(r));
    r->p &= (uint8_t)~SOE_M;
    soe_nz8(r, SOE_A8(r));
    soe_call_rtl(0x80858Cu, r);   /* wait_for_nmi */
    vram_oam_buffer_dma_commit_on_nmi_bind(soe_pass(r));
    oam_finalize_and_blank_unused_bind(soe_pass(r));
    for (;;) {
        SOE_AT_LOOP(0xC284, r);
        r->p |= SOE_M;
        do {
            SOE_AT_LOOP(0xC286, r);
            soe_set_a8(r, soe_db_read8(r, HVBJOY));
            soe_nz8(r, SOE_A8(r));
        } while ((int8_t)SOE_A8(r) >= 0);
        SOE_AT(0xC28B);
        soe_db_write8(r, M7A, ABS8(r, MODE7_SHADOW_MATRIX_M7A_ADDR));
        soe_db_write8(r, M7A, ABS8(r, MODE7_SHADOW_MATRIX_M7A_ADDR + 1u));
        soe_db_write8(r, M7B, ABS8(r, MODE7_SHADOW_MATRIX_M7B_ADDR));
        soe_db_write8(r, M7B, ABS8(r, MODE7_SHADOW_MATRIX_M7B_ADDR + 1u));
        soe_db_write8(r, M7C, ABS8(r, MODE7_SHADOW_MATRIX_M7C_ADDR));
        soe_db_write8(r, M7C, ABS8(r, MODE7_SHADOW_MATRIX_M7C_ADDR + 1u));
        soe_db_write8(r, M7D, ABS8(r, MODE7_SHADOW_MATRIX_M7D_ADDR));
        soe_db_write8(r, M7D, ABS8(r, MODE7_SHADOW_MATRIX_M7D_ADDR + 1u));
        soe_db_write8(r, M7X, ABS8(r, MODE7_CENTER_X_ADDR));
        soe_db_write8(r, M7X, ABS8(r, MODE7_CENTER_X_ADDR + 1u));
        soe_db_write8(r, M7Y, ABS8(r, MODE7_CENTER_Y_ADDR));
        soe_set_a8(r, ABS8(r, MODE7_CENTER_Y_ADDR + 1u));
        soe_db_write8(r, M7Y, SOE_A8(r));
        r->p &= (uint8_t)~SOE_M;
        r->p |= SOE_M;
        soe_nz8(r, SOE_A8(r));
        do {
            SOE_AT_LOOP(0xC2D7, r);
            soe_set_a8(r, soe_db_read8(r, HVBJOY));
            soe_nz8(r, SOE_A8(r));
        } while ((int8_t)SOE_A8(r) < 0);
        SOE_AT(0xC2DC);
        r->p &= (uint8_t)~SOE_M;
        vram_oam_buffer_dma_commit_on_nmi_bind(soe_pass(r));
        soe_call_rts(0x80C4A3u, r);   /* mode7_flight_input_simulation */
        soe_call_rts(0x80DA9Au, r);   /* camera_rotated_pan_step */
        mode7_aircraft_banking_roll_matrix_calc_bind(soe_pass(r));
        soe_call_rts(0x80DBB3u, r);   /* mode7_flight_speed_and_altitude_throttle_update */
        soe_call_rts(0x80CE35u, r);   /* screen_scroll_and_shake_step */
        soe_call_rts(0x80D786u, r);   /* dialog_window_slide_transition_step */
        mode7_flight_compass_needle_smooth_tracking_step_bind(soe_pass(r));
        fade_brightness_step_towards_target_bind(soe_pass(r));
        soe_call_rts(0x80C7BCu, r);   /* mode7_flight_cloud_shadow_and_terrain_occlusion_tick */
        soe_call_rtl(0x90D55Fu, r);   /* palette_family_reload_queue_process */
        oam_finalize_and_blank_unused_bind(soe_pass(r));
    }
}
