/*
 * $80:C4A3 mode7_flight_input_simulation, RTS, 16-bit A, 16-bit X and Y.
 * Mode 7 flight joypad input simulation.
 *
 * Generates simulated joypad directional button presses into `$0104` during autonomous Mode 7 cutscene flight sequences
 * (`$0E70 == 1`).
 *
 * Drafted from the asm by tools/c-to-rom/draft.mts; the description is the knowledge entry's (likely).
 */
#include "soe.h"
#include "soe_ram.h"

#define HDMAEN      0x420Cu
#define HVBJOY      0x4212u
#define INIDISP     0x2100u

void camera_accumulate_fractional_subpixel_scroll_bind(soe_regs r);   /* $80:C48D */
void calc_quadratic_attenuation_from_timer_bind(soe_regs r);   /* $80:C3E2 */
void apu_fade_volume_step_from_scene_timer_bind(soe_regs r);   /* $80:C40A */
void ppu_fade_brightness_step_from_scene_timer_bind(soe_regs r);   /* $80:C450 */
void joypad_acknowledge_or_clear_buttons_bind(soe_regs r);   /* $80:8597 */
void hide_window_frame_sprites_bind(soe_regs r);   /* $80:D763 */
void mode7_flight_compass_needle_smooth_tracking_step_bind(soe_regs r);   /* $80:DEC4 */
void oam_finalize_and_blank_unused_bind(soe_regs r);   /* $80:8FEE */
void vram_oam_buffer_dma_commit_on_nmi_bind(soe_regs r);   /* $80:8F85 */
void vram_dma_upload_tile_block_bind(soe_regs r);   /* $80:8650 */
void fade_brightness_step_towards_target_bind(soe_regs r);   /* $80:DE96 */

SOE_ENTRY_DB(mode7_flight_input_simulation, 0x80C35E, 0x80C3E2, 0x8C81FD, 0x80C681, 0x80C672, 0x80DD72, 0x808E9A, 0x80D7B0, 0x80D91B, 0x80D934, 0x80CE35, 0x80DEC4, 0x80858C, 0x808F85, 0x80D9F5, 0x80CBD1)

SOE_BIND(mode7_flight_input_simulation, 0x80C4A3, RTS)
{
    uint16_t before;
    uint16_t before_2;
    uint16_t saved_a;
    uint16_t saved_a_2;
    uint16_t saved_a_3;
    uint16_t saved_a_4;
    uint16_t saved_a_5;
    uint16_t saved_a_6;
    uint16_t pulled;
    uint16_t pulled_2;
    uint16_t before_3;
    uint8_t caller_db;
    uint8_t caller_db_2;
    uint16_t pulled_3;
    bool kept;

    SOE_AT(0xC4A3);
    r->a = ABS16(r, MODE7_FLIGHT_STATE_ADDR);
    if (r->a != 0) {
        SOE_AT(0xC4AB);
        if (r->a != 1u) {
            SOE_AT(0xC4FF);
            soe_cmp16(r, r->a, 2u);
            if ((int16_t)(r->a - 2u) >= 0) {
                SOE_AT(0xC504);
                r->a = ABS16(r, MODE7_FLIGHT_PITCH_ANGLE_ADDR);
                soe_cmp16(r, r->a, 0x0200u);
                if ((int16_t)(r->a - 0x0200u) < 0) {
                    SOE_AT(0xC514);
                    soe_call_rtl(0x80C35Eu, r);   /* mode7_camera_altitude_zoom_perspective_calc */
                    calc_quadratic_attenuation_from_timer_bind(soe_pass(r));
                    r->a = ABS16(r, MODE7_CAMERA_PAN_DEFAULT_SPEED_ADDR);
                    before_2 = r->a;
                    r->a = (uint16_t)(before_2 << 1);
                    soe_nz16(r, r->a);
                    soe_carry(r, (before_2 & 0x8000u) != 0);
                    camera_accumulate_fractional_subpixel_scroll_bind(soe_pass(r));
                    r->a = ABS16(r, MODE7_FLIGHT_STATE_ADDR);
                    soe_cmp16(r, r->a, 4u);
                    if (r->a == 4u) {
                        SOE_AT(0xC52C);
                        r->a = ABS16(r, MODE7_CAMERA_PAN_DEFAULT_SPEED_ADDR);
                        soe_nz16(r, r->a);
                        camera_accumulate_fractional_subpixel_scroll_bind(soe_pass(r));
                    }
                    SOE_AT(0xC533);
                    apu_fade_volume_step_from_scene_timer_bind(soe_pass(r));
                    ppu_fade_brightness_step_from_scene_timer_bind(soe_pass(r));
                    ABS16(r, AUDIO_TARGET_VOLUME_ADDR) = (DP16(r, 0x02u) >> 5) | 0x8000u;
                    soe_carry(r, true);
                    r->a = soe_sbc16(r, 0x0096u, ABS16(r, MODE7_SCENE_TRANSITION_STEP_ADDR));
                    r->y = (uint16_t)(r->a << 2);
                    kept = ((r->a << 1) & 0x8000u) != 0;
                    r->a = 0x002Cu;
                    soe_nz16(r, r->a);
                    soe_carry(r, kept);
                    soe_call_rtl(0x8C81FDu, r);   /* apu_command_handshake */
                    r->a = ABS16(r, MODE7_FLIGHT_STATE_ADDR) & ABS16(r, PPU_FRAME_COUNTER_LOW_ADDR);
                    if ((r->a & 4u) == 0) {
                        SOE_AT(0xC564);
                        ABS16(r, MODE7_FLIGHT_PITCH_ANGLE_ADDR)++;
                    }
                    SOE_AT(0xC567);
                    r->a = r->d;
                    soe_nz16(r, r->a);
                    goto at_C570;
                }
                SOE_AT(0xC50C);
                ABS16(r, MODE7_FLIGHT_STATE_ADDR) = 0u;
                r->a = 0x4000u;
                soe_nz16(r, r->a);
                goto at_C570;
            }
        } else {
            SOE_AT(0xC4B0);
            r->a = ABS16(r, MODE7_SCENE_TRANSITION_STEP_ADDR);
            soe_cmp16(r, r->a, 0x001Fu);
            if ((int16_t)(r->a - 0x001Fu) < 0) {
                SOE_AT(0xC4DA);
                ABS16(r, MODE7_CAMERA_PAN_VELOCITY_ADDR) = 0u;
                r->a = RAM16(SCRIPT_EXECUTION_LOCK_FLAGS_ADDR + 1u);
                if ((r->a & 1u) != 0) {
                    SOE_AT(0xC4EF);
                    RAM16(SCRIPT_EXECUTION_LOCK_FLAGS_ADDR + 1u) = r->a & 0xFFFEu;
                    ABS16(r, JOYPAD1_HELD_ADDR) = 0x4000u;
                    r->a = 0x4000u;
                    soe_nz16(r, r->a);
                    goto at_C570;
                }
                SOE_AT(0xC4E6);
                ABS16(r, JOYPAD1_HELD_ADDR) = 0x0030u;
                r->a = 0x0030u;
                soe_nz16(r, r->a);
                goto at_C570;
            }
            SOE_AT(0xC4B8);
            r->a = ABS16(r, MODE7_CAMERA_PAN_DEFAULT_SPEED_ADDR);
            before = r->a;
            r->a = (uint16_t)(before << 1);
            soe_nz16(r, r->a);
            soe_carry(r, (before & 0x8000u) != 0);
            camera_accumulate_fractional_subpixel_scroll_bind(soe_pass(r));
            if ((ABS16(r, PPU_FRAME_COUNTER_LOW_ADDR) & 1u) == 0) {
                SOE_AT(0xC4D1);
                ABS16(r, JOYPAD1_HELD_ADDR) = 0x0100u;
                r->a = 0x0100u;
                soe_nz16(r, r->a);
                goto at_C570;
            }
            SOE_AT(0xC4C8);
            ABS16(r, JOYPAD1_HELD_ADDR) = 0x0080u;
            r->a = 0x0080u;
            soe_nz16(r, r->a);
            goto at_C570;
        }
    } else {
        SOE_AT(0xC4A8);
    }
    SOE_AT(0xC56A);
    r->a = ABS16(r, JOYPAD1_HELD_ADDR) & 0xBFFFu;
    soe_nz16(r, r->a);
at_C570:
    SOE_AT(0xC570);
    soe_bit_imm(r, r->a, 0x0800u);
    if ((r->a & 0x0800u) != 0) {
        SOE_AT(0xC575);
        saved_a = r->a;
        SOE_PUSH(0xC575, saved_a);
        soe_call_rts(0x80C600u, r);   /* camera_velocity_accelerate_and_clamp */
        r->a = saved_a;
        soe_nz16(r, r->a);
    }
    SOE_AT(0xC57A);
    soe_bit_imm(r, r->a, 0x0400u);
    if ((r->a & 0x0400u) != 0) {
        SOE_AT(0xC57F);
        saved_a_2 = r->a;
        SOE_PUSH(0xC57F, saved_a_2);
        soe_call_rts(0x80C61Cu, r);   /* camera_velocity_decelerate_and_clamp_neg */
        r->a = saved_a_2;
        soe_nz16(r, r->a);
    }
    SOE_AT(0xC584);
    soe_bit_imm(r, r->a, 0x0200u);
    if ((r->a & 0x0200u) != 0) {
        SOE_AT(0xC589);
        saved_a_3 = r->a;
        SOE_PUSH(0xC589, saved_a_3);
        soe_call_rts(0x80C659u, r);   /* camera_pan_velocity_accel_step_a */
        r->a = saved_a_3;
        soe_nz16(r, r->a);
    }
    SOE_AT(0xC58E);
    soe_bit_imm(r, r->a, 0x0100u);
    if ((r->a & 0x0100u) != 0) {
        SOE_AT(0xC593);
        saved_a_4 = r->a;
        SOE_PUSH(0xC593, saved_a_4);
        soe_call_rts(0x80C638u, r);   /* camera_scroll_velocity_decelerate_and_clamp */
        r->a = saved_a_4;
        soe_nz16(r, r->a);
    }
    SOE_AT(0xC598);
    soe_bit_imm(r, r->a, 0x0080u);
    if ((r->a & 0x0080u) != 0) {
        SOE_AT(0xC59D);
        saved_a_5 = r->a;
        SOE_PUSH(0xC59D, saved_a_5);
        soe_call_rts(0x80C681u, r);   /* scene_transition_timer_decrement_or_loop */
        r->a = saved_a_5;
        soe_nz16(r, r->a);
    }
    SOE_AT(0xC5A2);
    soe_bit_imm(r, r->a, 0x8000u);
    if ((r->a & 0x8000u) != 0) {
        SOE_AT(0xC5A7);
        saved_a_6 = r->a;
        SOE_PUSH(0xC5A7, saved_a_6);
        soe_call_rts(0x80C672u, r);   /* scene_transition_step_or_commit_at_9f */
        r->a = RAM16(MODE7_FLIGHT_STATUS_FLAG_ADDR);
        if ((int16_t)r->a < 0) {
            SOE_AT(0xC5B6);
            r->a = saved_a_6;
        } else {
            SOE_AT(0xC5B1);
            r->x = r->a;
            goto at_C6BF;
        }
    }
    SOE_AT(0xC5B7);
    if ((r->a & 0x0030u) != 0) {
        SOE_AT(0xC5BC);
        r->a = 0x0030u;
        soe_nz16(r, r->a);
        joypad_acknowledge_or_clear_buttons_bind(soe_pass(r));
        SOE_AT(0xC69E);
        r->a = ABS16(r, MODE7_SCENE_TRANSITION_STEP_ADDR);
        soe_cmp16(r, r->a, 0x0080u);
        if ((int16_t)(r->a - 0x0080u) < 0) {
            SOE_AT(0xC6A9);
            ABS16(r, SCENE_TRANSITION_PAUSE_FLAG_ADDR) = 0u;
            r->a = ABS16(r, MODE7_FLIGHT_STATE_ADDR);
            soe_nz16(r, r->a);
            if (r->a != 0) {
                SOE_AT(0xC6B8);
                soe_call_rts(0x80DDC3u, r);   /* screen_brightness_stepped_fade_down */
                pulled_2 = soe_pull16(0x80C6BBu);
                r->a = pulled_2;
                soe_nz16(r, r->a);
            } else {
                SOE_AT(0xC6B1);
                soe_call_rts(0x80DD72u, r);
                pulled = soe_pull16(0x80C6B4u);
                r->a = pulled;
                soe_nz16(r, r->a);
            }
            SOE_AT(0xC95B);
            r->p |= SOE_M;
            do {
                SOE_AT_LOOP(0xC95D, r);
                soe_set_a8(r, soe_db_read8(r, HVBJOY));
                soe_nz8(r, SOE_A8(r));
            } while ((int8_t)SOE_A8(r) >= 0);
            SOE_AT(0xC962);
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
                SOE_AT(0xC97F);
                soe_call_rts(0x80D7B0u, r);   /* mode7_sky_color_gradient_and_fade_cgram_dma */
                hide_window_frame_sprites_bind(soe_pass(r));
            }
            SOE_AT(0xC985);
            soe_call_rts(0x80D91Bu, r);   /* vram_dma_upload_window_attribute_buffer */
            r->a = ABS16(r, MODE7_SCENE_TRANSITION_STEP_ADDR) >> 2;
            before_3 = r->a;
            r->x = (uint16_t)(before_3 << 1);
            r->a = ABSI16(r, 0xF933u, r->x);
            ABS16(r, MODE7_AIRCRAFT_ROLL_ANGLE_ADDR) = r->a;
            soe_nz16(r, r->a);
            soe_carry(r, (before_3 & 0x8000u) != 0);
            soe_call_rts(0x80D934u, r);   /* mode7_flight_heading_yaw_rotation_matrix_calc */
            soe_call_rts(0x80DA9Au, r);   /* camera_rotated_pan_step */
            soe_call_rts(0x80DCE1u, r);   /* calc_camera_scroll_with_screen_offset */
            soe_call_rts(0x80CE35u, r);   /* screen_scroll_and_shake_step */
            mode7_flight_compass_needle_smooth_tracking_step_bind(soe_pass(r));
            soe_call_rts(0x80D22Du, r);   /* hud_window_oam_setup */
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
            soe_call_rts(0x80C763u, r);   /* mode7_flight_cloud_layer_and_wind_stream_tick */
            oam_finalize_and_blank_unused_bind(soe_pass(r));
            soe_call_rtl(0x80858Cu, r);   /* wait_for_nmi */
            vram_oam_buffer_dma_commit_on_nmi_bind(soe_pass(r));
            soe_call_rts(0x80C881u, r);   /* mode7_cockpit_heading_indicator_frame_tick */
            caller_db = r->db;
            r->db = 0x7Eu;
            RAM16(0x0005u + 0x682Du) = 1u;
            r->a = 1u;
            r->y = 0x682Du;
            soe_nz16(r, r->a);
            soe_call_rtl(0x9080D2u, r);   /* entity_anim_frame_advance_step */
            r->db = caller_db;
            soe_nz8(r, caller_db);
            oam_finalize_and_blank_unused_bind(soe_pass(r));
            soe_call_rtl(0x80858Cu, r);   /* wait_for_nmi */
            vram_oam_buffer_dma_commit_on_nmi_bind(soe_pass(r));
            soe_call_rts(0x80C881u, r);   /* mode7_cockpit_heading_indicator_frame_tick */
            caller_db_2 = r->db;
            r->db = 0x7Eu;
            RAM16(0x0005u + 0x682Du) = 1u;
            r->a = 1u;
            r->y = 0x682Du;
            soe_nz16(r, r->a);
            soe_call_rtl(0x9080D2u, r);   /* entity_anim_frame_advance_step */
            r->db = caller_db_2;
            soe_nz8(r, caller_db_2);
            oam_finalize_and_blank_unused_bind(soe_pass(r));
            soe_call_rtl(0x80858Cu, r);   /* wait_for_nmi */
            vram_oam_buffer_dma_commit_on_nmi_bind(soe_pass(r));
            r->a = RAM16(INTRO_CREDITS_LINE_MODE_ADDR);
            soe_nz16(r, r->a);
            if (r->a != 0) {
                SOE_AT(0xCA1E);
                soe_call_rts(0x80C881u, r);   /* mode7_cockpit_heading_indicator_frame_tick */
                oam_finalize_and_blank_unused_bind(soe_pass(r));
                soe_call_rtl(0x80858Cu, r);   /* wait_for_nmi */
                vram_oam_buffer_dma_commit_on_nmi_bind(soe_pass(r));
            }
            SOE_AT(0xCA2D);
            ABS16(r, JOYPAD1_TRIGGERED_ADDR) = 1u;
            r->a = 1u;
            soe_nz16(r, r->a);
            soe_call_rts(0x80C881u, r);   /* mode7_cockpit_heading_indicator_frame_tick */
            ABS16(r, JOYPAD1_TRIGGERED_ADDR) = 0u;
            oam_finalize_and_blank_unused_bind(soe_pass(r));
            soe_call_rtl(0x80858Cu, r);   /* wait_for_nmi */
            vram_oam_buffer_dma_commit_on_nmi_bind(soe_pass(r));
            soe_call_rts(0x80DF3Fu, r);   /* install_raster_irq_handler_at_df51 */
            soe_call_rts(0x80D9F5u, r);   /* mode7_flight_shadow_projection_geometry_calc */
            soe_call_rts(0x80D22Du, r);   /* hud_window_oam_setup */
            oam_finalize_and_blank_unused_bind(soe_pass(r));
            ABS16(r, AUDIO_TARGET_VOLUME_ADDR) = 0x800Fu;
            r->a = 0x800Fu;
            soe_nz16(r, r->a);
            for (;;) {
                SOE_AT_LOOP(0xCA58, r);
                r->p |= SOE_M;
                do {
                    SOE_AT_LOOP(0xCA5A, r);
                    soe_set_a8(r, soe_db_read8(r, HVBJOY));
                    soe_nz8(r, SOE_A8(r));
                } while ((int8_t)SOE_A8(r) >= 0);
                SOE_AT(0xCA5F);
                r->p &= (uint8_t)~SOE_M;
                DP16(r, 0x26u) = 0x2010u;
                DP16(r, 0x28u) = 0x007Eu;
                DP16(r, 0x2Eu) = 0x6400u;
                r->a = 0x007Eu;
                r->x = 0x0080u;
                soe_nz16(r, r->x);
                vram_dma_upload_tile_block_bind(soe_pass(r));
                r->p |= SOE_M;
                soe_set_a8(r, DP8(r, 0x72u));
                soe_db_write8(r, HDMAEN, SOE_A8(r));
                r->p &= (uint8_t)~SOE_M;
                soe_nz8(r, SOE_A8(r));
                vram_oam_buffer_dma_commit_on_nmi_bind(soe_pass(r));
                soe_call_rts(0x80CBD1u, r);   /* mode7_flight_waypoint_path_step */
                soe_call_rts(0x80D934u, r);   /* mode7_flight_heading_yaw_rotation_matrix_calc */
                soe_call_rts(0x80DA9Au, r);   /* camera_rotated_pan_step */
                soe_call_rts(0x80DCE1u, r);   /* calc_camera_scroll_with_screen_offset */
                soe_call_rts(0x80CE35u, r);   /* screen_scroll_and_shake_step */
                soe_call_rts(0x80D22Du, r);   /* hud_window_oam_setup */
                soe_call_rts(0x80D786u, r);   /* dialog_window_slide_transition_step */
                mode7_flight_compass_needle_smooth_tracking_step_bind(soe_pass(r));
                fade_brightness_step_towards_target_bind(soe_pass(r));
                soe_call_rts(0x80C881u, r);   /* mode7_cockpit_heading_indicator_frame_tick */
                soe_call_rtl(0x90D55Fu, r);   /* palette_family_reload_queue_process */
                oam_finalize_and_blank_unused_bind(soe_pass(r));
            }
        } else {
            SOE_AT(0xC6A6);
        }
    }
    SOE_AT(0xC5C6);
    if ((r->a & 0x4000u) == 0) {
        SOE_AT(0xC5CE);
        if ((r->a & 0x0040u) == 0) {
            SOE_AT(0xC5DB);
            r->x = ABS16(r, MODE7_CAMERA_PAN_DEFAULT_SPEED_ADDR);
            ABS16(r, MODE7_CAMERA_PAN_MAX_SPEED_ADDR) = r->x;
            soe_nz16(r, r->x);
        } else {
            SOE_AT(0xC5D3);
            r->x = ABS16(r, MODE7_CAMERA_BOOST_SPEED_ADDR);
            ABS16(r, MODE7_CAMERA_PAN_MAX_SPEED_ADDR) = r->x;
            soe_nz16(r, r->x);
        }
        SOE_AT(0xC5E1);
        soe_bit_imm(r, r->a, 0x1000u);
        if ((r->a & 0x1000u) == 0) {
            SOE_AT(0xC5FF);
            return;
        }
        SOE_AT(0xC5E6);
        r->a = 0x1000u;
        soe_nz16(r, r->a);
        joypad_acknowledge_or_clear_buttons_bind(soe_pass(r));
        r->a = ABS16(r, MODE7_FLIGHT_HUD_VISIBLE_ADDR) ^ 1u;
        ABS16(r, MODE7_FLIGHT_HUD_VISIBLE_ADDR) = r->a;
        soe_nz16(r, r->a);
        if (r->a == 0) {
            SOE_AT(0xC5FB);
            ABS16(r, WINDOW_SLIDE_TRANSITION_STEP_ADDR) = r->a;
            return;
        }
        SOE_AT(0xC5F8);
        r->a = 0x001Cu;
        soe_nz16(r, r->a);
        SOE_AT(0xC5FB);
        ABS16(r, WINDOW_SLIDE_TRANSITION_STEP_ADDR) = r->a;
        return;
    }
    SOE_AT(0xC5CB);
at_C6BF:
    SOE_AT(0xC6BF);
    r->a = ABS16(r, MODE7_FLIGHT_STATE_ADDR);
    soe_cmp16(r, r->a, 0x000Au);
    if ((int16_t)(r->a - 0x000Au) >= 0) {
        SOE_AT(0xC6CC);
        soe_call_rts(0x80DD72u, r);
        SOE_AT(0xC6CF);
        pulled_3 = soe_pull16(0x80C6CFu);
        r->a = pulled_3;
        soe_nz16(r, r->a);
        return;
    }
    SOE_AT(0xC6C7);
    soe_call_rts(0x80DD93u, r);   /* fade_audio_and_video_to_black_sync */
    SOE_AT(0xC6CF);
    pulled_3 = soe_pull16(0x80C6CFu);
    r->a = pulled_3;
    soe_nz16(r, r->a);
}
