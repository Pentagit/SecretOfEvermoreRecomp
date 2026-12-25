/*
 * $80:C681 scene_transition_timer_decrement_or_loop, RTS, 16-bit A, 16-bit X and Y.
 * Scene transition timer decrementer and pause evaluator.
 *
 * Decrements scene transition counter `$14BA`. When counter reaches midpoint threshold `$6F`, checks pause flag `$0E7C`:
 * if active, resets `$14BA = $7F` and alters control flow by jumping directly to transition handler `$80:C6A9`.
 *
 * Drafted from the asm by tools/c-to-rom/draft.mts; the description is the knowledge entry's (confirmed).
 */
#include "soe.h"
#include "soe_ram.h"

#define HDMAEN      0x420Cu
#define HVBJOY      0x4212u
#define INIDISP     0x2100u

void hide_window_frame_sprites_bind(soe_regs r);   /* $80:D763 */
void mode7_flight_compass_needle_smooth_tracking_step_bind(soe_regs r);   /* $80:DEC4 */
void oam_finalize_and_blank_unused_bind(soe_regs r);   /* $80:8FEE */
void vram_oam_buffer_dma_commit_on_nmi_bind(soe_regs r);   /* $80:8F85 */
void vram_dma_upload_tile_block_bind(soe_regs r);   /* $80:8650 */
void fade_brightness_step_towards_target_bind(soe_regs r);   /* $80:DE96 */

SOE_ENTRY_DB(scene_transition_timer_decrement_or_loop, 0x80DD72, 0x808E9A, 0x80D7B0, 0x80D91B, 0x80D934, 0x80CE35, 0x80DEC4, 0x80858C, 0x808F85, 0x80D9F5, 0x80CBD1)

SOE_BIND(scene_transition_timer_decrement_or_loop, 0x80C681, RTS)
{
    uint16_t pulled;
    uint16_t pulled_2;
    uint16_t pulled_3;
    uint16_t pulled_4;
    uint16_t before;
    uint8_t caller_db;
    uint8_t caller_db_2;

    SOE_AT(0xC681);
    r->a = ABS16(r, MODE7_SCENE_TRANSITION_STEP_ADDR);
    soe_nz16(r, r->a);
    if (r->a == 0) {
        SOE_AT(0xC69D);
        return;
    }
    SOE_AT(0xC686);
    ABS16(r, MODE7_SCENE_TRANSITION_STEP_ADDR)--;
    soe_cmp16(r, r->a, 0x006Fu);
    if (r->a != 0x006Fu) {
        SOE_AT(0xC69D);
        return;
    }
    SOE_AT(0xC68E);
    r->a = ABS16(r, SCENE_TRANSITION_PAUSE_FLAG_ADDR);
    soe_nz16(r, r->a);
    if (r->a == 0) {
        SOE_AT(0xC69D);
        return;
    }
    SOE_AT(0xC693);
    ABS16(r, MODE7_SCENE_TRANSITION_STEP_ADDR) = 0x007Fu;
    pulled = soe_pull16(0x80C699u);
    pulled_2 = soe_pull16(0x80C69Au);
    SOE_AT(0xC6A9);
    ABS16(r, SCENE_TRANSITION_PAUSE_FLAG_ADDR) = 0u;
    r->a = ABS16(r, MODE7_FLIGHT_STATE_ADDR);
    soe_nz16(r, r->a);
    if (r->a != 0) {
        SOE_AT(0xC6B8);
        soe_call_rts(0x80DDC3u, r);   /* screen_brightness_stepped_fade_down */
        pulled_4 = soe_pull16(0x80C6BBu);
        r->a = pulled_4;
        soe_nz16(r, r->a);
    } else {
        SOE_AT(0xC6B1);
        soe_call_rts(0x80DD72u, r);
        pulled_3 = soe_pull16(0x80C6B4u);
        r->a = pulled_3;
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
