/*
 * $80:C192 camera_update_mode_dispatch, RTS, 16-bit A, 16-bit X and Y.
 * Camera transition state mode dispatcher.
 *
 * Inspects camera transition state `$0E70`. Jumps to boundary/Mode 7 handler `$80:C95B` if state is 5 or >= 10,
 * otherwise proceeds to standard camera scroll tracker `$80:C1A2`.
 *
 * Drafted from the asm by tools/c-to-rom/draft.mts; the description is the knowledge entry's (confirmed).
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

void hide_window_frame_sprites_bind(soe_regs r);   /* $80:D763 */
void mode7_aircraft_banking_roll_matrix_calc_bind(soe_regs r);   /* $80:D8AA */
void mode7_flight_compass_needle_smooth_tracking_step_bind(soe_regs r);   /* $80:DEC4 */
void oam_finalize_and_blank_unused_bind(soe_regs r);   /* $80:8FEE */
void vram_oam_buffer_dma_commit_on_nmi_bind(soe_regs r);   /* $80:8F85 */
void fade_brightness_step_towards_target_bind(soe_regs r);   /* $80:DE96 */
void vram_dma_upload_tile_block_bind(soe_regs r);   /* $80:8650 */

SOE_ENTRY_DB(camera_update_mode_dispatch, 0x808E9A, 0x80D7B0, 0x80D8AA, 0x80DBB3, 0x80CE35, 0x80DEC4, 0x80858C, 0x808F85, 0x80C4A3, 0x80D91B, 0x80D934, 0x80D9F5, 0x80CBD1)

SOE_BIND(camera_update_mode_dispatch, 0x80C192, RTS)
{
    uint16_t before;
    uint8_t caller_db;
    uint8_t caller_db_2;

    SOE_AT(0xC192);
    r->a = ABS16(r, MODE7_FLIGHT_STATE_ADDR);
    soe_cmp16(r, r->a, 5u);
    if (r->a != 5u) {
        SOE_AT(0xC19A);
        soe_cmp16(r, r->a, 0x000Au);
        if ((int16_t)(r->a - 0x000Au) < 0) {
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
    }
    SOE_AT(0xC19F);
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
    before = r->a;
    r->x = (uint16_t)(before << 1);
    r->a = ABSI16(r, 0xF933u, r->x);
    ABS16(r, MODE7_AIRCRAFT_ROLL_ANGLE_ADDR) = r->a;
    soe_nz16(r, r->a);
    soe_carry(r, (before & 0x8000u) != 0);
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
}
