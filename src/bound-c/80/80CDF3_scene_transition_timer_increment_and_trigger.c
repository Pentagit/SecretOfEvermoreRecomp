/*
 * $80:CDF3 scene_transition_timer_increment_and_trigger, RTS, 16-bit A, 16-bit X and Y.
 * Scene transition timer incrementer and ceiling trigger.
 *
 * Increments scene transition counter `$14BA` toward ceiling `$7F`. When the threshold is reached, sets pause flag
 * `$0E7C = 1`, clamps `$14BA = $6F`, and transfers control directly to transition handler `$80:CE18`.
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

void enable_nmi_auto_joypad_bind(soe_regs r);   /* $80:8507 */
void hide_window_frame_sprites_bind(soe_regs r);   /* $80:D763 */
void mode7_aircraft_banking_roll_matrix_calc_bind(soe_regs r);   /* $80:D8AA */
void mode7_flight_compass_needle_smooth_tracking_step_bind(soe_regs r);   /* $80:DEC4 */
void oam_finalize_and_blank_unused_bind(soe_regs r);   /* $80:8FEE */
void vram_oam_buffer_dma_commit_on_nmi_bind(soe_regs r);   /* $80:8F85 */
void fade_brightness_step_towards_target_bind(soe_regs r);   /* $80:DE96 */

SOE_ENTRY_DB(scene_transition_timer_increment_and_trigger, 0x808507, 0x808E9A, 0x80D7B0, 0x80D8AA, 0x80DBB3, 0x80CE35, 0x80DEC4, 0x80858C, 0x808F85, 0x80C4A3)

SOE_BIND(scene_transition_timer_increment_and_trigger, 0x80CDF3, RTS)
{
    uint16_t pulled;
    uint16_t pulled_2;
    uint16_t pulled_3;

    SOE_AT(0xCDF3);
    r->a = ABS16(r, MODE7_SCENE_TRANSITION_STEP_ADDR);
    ABS16(r, MODE7_SCENE_TRANSITION_STEP_ADDR)++;
    soe_cmp16(r, r->a, 0x007Fu);
    if ((int16_t)(r->a - 0x007Fu) < 0) {
        SOE_AT(0xCE0E);
        return;
    }
    SOE_AT(0xCDFE);
    ABS16(r, SCENE_TRANSITION_PAUSE_FLAG_ADDR) = 1u;
    ABS16(r, MODE7_SCENE_TRANSITION_STEP_ADDR) = 0x006Fu;
    pulled = soe_pull16(0x80CE0Au);
    pulled_2 = soe_pull16(0x80CE0Bu);
    r->a = pulled_2;
    soe_nz16(r, r->a);
    SOE_AT(0xCE18);
    soe_call_rts(0x80DDF8u, r);   /* fade_screen_to_black_sync */
    enable_nmi_auto_joypad_bind(soe_pass(r));
    pulled_3 = soe_pull16(0x80CE1Fu);
    r->a = pulled_3;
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
