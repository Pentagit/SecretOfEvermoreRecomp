/*
 * $80:BC7A mode7_flight_scene_bootstrap_and_audio_init, RTS, 16-bit A, 16-bit X and Y.
 * Mode 7 flight scene bootstrap, music track and matrix setup.
 *
 * Completes Mode 7 overworld scene activation by blanking the display during asset swap, playing the vehicle flight
 * music track, and setting active flight status flags in persistent RAM.
 *
 * Drafted from the asm by tools/c-to-rom/draft.mts; the description is the knowledge entry's (likely).
 */
#include "soe.h"
#include "soe_ram.h"

#define BGMODE      0x2105u
#define INIDISP     0x2100u
#define M7SEL       0x211Au

void ppu_reset_bg3_scroll_and_shadows_bind(soe_regs r);   /* $80:BE09 */
void scene_transition_enqueue_vram_tile_block_bind(soe_regs r);   /* $80:E0D9 */
void play_sound_bind(soe_regs r);   /* $8C:82DC */

SOE_ENTRY_DB(mode7_flight_scene_bootstrap_and_audio_init, 0x80BE09, 0x8C81FD)

SOE_BIND(mode7_flight_scene_bootstrap_and_audio_init, 0x80BC7A, RTS)
{
    uint8_t caller_db;

    SOE_AT(0xBC7A);
    r->p |= SOE_M;
    ABS8(r, JOYPAD1_TRIGGERED_ADDR) = 0x80u;
    soe_db_write8(r, INIDISP, 0x80u);
    soe_db_write8(r, BGMODE, 7u);
    soe_db_write8(r, M7SEL, 0u);
    soe_set_a8(r, 7u);
    r->p &= (uint8_t)~SOE_M;
    ABS16(r, MODE7_SHADOW_MATRIX_M7A_ADDR) = 0x0100u;
    ABS16(r, MODE7_SHADOW_MATRIX_M7B_ADDR) = 0u;
    ABS16(r, MODE7_SHADOW_MATRIX_M7C_ADDR) = 0u;
    ABS16(r, MODE7_SHADOW_MATRIX_M7D_ADDR) = 0x0100u;
    ABS16(r, MODE7_CAMERA_WORLD_X_ADDR) = 0u;
    ABS16(r, MODE7_CAMERA_WORLD_Y_ADDR) = 0u;
    ABS16(r, MODE7_CAMERA_PAN_ACCEL_ADDR) = 0x0018u;
    ABS16(r, MODE7_CAMERA_PAN_DEFAULT_SPEED_ADDR) = 0x0100u;
    ABS16(r, MODE7_CAMERA_BOOST_SPEED_ADDR) = 0x0240u;
    ABS16(r, MODE7_CAMERA_VELOCITY_MAX_ADDR) = 0x07FFu;
    ABS16(r, MODE7_CAMERA_VELOCITY_MIN_ADDR) = 0xFC01u;
    ABS16(r, MODE7_CAMERA_ACCEL_RATE_ADDR) = 0x0030u;
    DP16(r, 0xB3u) = 0u;
    ABS16(r, MODE7_SCENE_TRANSITION_STEP_ADDR) = 0x007Fu;
    ABS16(r, MODE7_CAMERA_HEADING_ANGLE_ADDR) = 0u;
    ABS16(r, MODE7_CAMERA_PAN_VELOCITY_ADDR) = 0u;
    ABS16(r, MODE7_CAMERA_FORWARD_VELOCITY_ADDR) = 0u;
    DP16(r, 0xBBu) = 0u;
    ABS16(r, MODE7_DEPARTURE_MAP_OFFSET_X_ADDR) = 0u;
    ABS16(r, MODE7_DEPARTURE_MAP_OFFSET_Y_ADDR) = 0x00C5u;
    ABS16(r, MODE7_ARRIVAL_MAP_OFFSET_X_ADDR) = 0x785Du;
    ABS16(r, MODE7_ARRIVAL_MAP_OFFSET_Y_ADDR) = 0x00C4u;
    ABS16(r, MODE7_CAMERA_WAYPOINT_X_ADDR) = 0x7A5Du;
    ABS16(r, MODE7_CAMERA_WAYPOINT_Y_ADDR) = 0x00C4u;
    ABS16(r, MODE7_CAMERA_WAYPOINT_ALT_ADDR) = 0x37DAu;
    ABS16(r, MODE7_CAMERA_WAYPOINT_HEADING_ADDR) = 0x00C5u;
    r->a = 0x00C5u;
    r->x = 0u;
    soe_nz16(r, r->a);
    ppu_reset_bg3_scroll_and_shadows_bind(soe_pass(r));
    DP16(r, 0x26u) = 0xE127u;
    DP16(r, 0x28u) = 0x0080u;
    r->a = 0x0080u;
    soe_nz16(r, r->a);
    scene_transition_enqueue_vram_tile_block_bind(soe_pass(r));
    r->a = ABS16(r, MODE7_FLIGHT_STATE_ADDR);
    if (r->a != 0) {
        SOE_AT(0xBD30);
        soe_cmp16(r, r->a, 1u);
        if (r->a != 1u) {
            SOE_AT(0xBD82);
            soe_cmp16(r, r->a, 0x000Au);
            if ((int16_t)(r->a - 0x000Au) < 0) {
                SOE_AT(0xBD9B);
                soe_cmp16(r, r->a, 5u);
                if (r->a != 5u) {
                    SOE_AT(0xBDAF);
                    soe_cmp16(r, r->a, 2u);
                    if ((int16_t)(r->a - 2u) < 0) {
                        SOE_AT(0xBDFE);
                        ABS16(r, SCENE_TRANSITION_PAUSE_FLAG_ADDR) = 0u;
                        RAM16(MODE7_FLIGHT_STATUS_FLAG_ADDR) = 0xFFFFu;
                        r->a = 0xFFFFu;
                        soe_nz16(r, r->a);
                        return;
                    }
                    SOE_AT(0xBDB4);
                    soe_cmp16(r, r->a, 3u);
                    if ((int16_t)(r->a - 3u) >= 0) {
                        SOE_AT(0xBDBE);
                        soe_cmp16(r, r->a, 5u);
                        if ((int16_t)(r->a - 5u) >= 0) {
                            SOE_AT(0xBDCB);
                            ABS16(r, MODE7_FLIGHT_PITCH_ANGLE_ADDR) = 0u;
                        } else {
                            SOE_AT(0xBDC3);
                            ABS16(r, MODE7_FLIGHT_PITCH_ANGLE_ADDR) = 0x0100u;
                        }
                    } else {
                        SOE_AT(0xBDB9);
                        ABS16(r, MODE7_FLIGHT_PITCH_ANGLE_ADDR) = 0u;
                    }
                    SOE_AT(0xBDCE);
                    ABS16(r, MODE7_CAMERA_HEADING_ANGLE_ADDR) = ABS16(r, MODE7_INITIAL_HEADING_ANGLE_ADDR);
                    r->a = 0x0028u;
                    r->y = 0u;
                    soe_nz16(r, r->a);
                    soe_call_rtl(0x8C81FDu, r);   /* apu_command_handshake */
                    r->a = 0x0026u;
                    soe_nz16(r, r->a);
                    soe_call_rtl(0x8C828Fu, r);   /* play_music_track */
                    r->a = 0x0028u;
                    r->y = 0u;
                    soe_nz16(r, r->a);
                    soe_call_rtl(0x8C81FDu, r);   /* apu_command_handshake */
                    r->a = ABS16(r, MODE7_FLIGHT_STATE_ADDR);
                    soe_cmp16(r, r->a, 2u);
                    if (r->a != 2u) {
                        SOE_AT(0xBDFE);
                        ABS16(r, SCENE_TRANSITION_PAUSE_FLAG_ADDR) = 0u;
                        RAM16(MODE7_FLIGHT_STATUS_FLAG_ADDR) = 0xFFFFu;
                        r->a = 0xFFFFu;
                        soe_nz16(r, r->a);
                        return;
                    }
                    SOE_AT(0xBDF7);
                    r->a = 0x0042u;
                    soe_nz16(r, r->a);
                    play_sound_bind(soe_pass(r));
                    SOE_AT(0xBDFE);
                    ABS16(r, SCENE_TRANSITION_PAUSE_FLAG_ADDR) = 0u;
                    RAM16(MODE7_FLIGHT_STATUS_FLAG_ADDR) = 0xFFFFu;
                    r->a = 0xFFFFu;
                    soe_nz16(r, r->a);
                    return;
                }
                SOE_AT(0xBDA0);
                r->a = 0x000Cu;
                soe_nz16(r, r->a);
                soe_call_rtl(0x8C828Fu, r);   /* play_music_track */
                ABS16(r, MODE7_FLIGHT_PITCH_ANGLE_ADDR) = 0u;
                ABS16(r, MODE7_SCENE_TRANSITION_STEP_ADDR) = 0u;
                SOE_AT(0xBDFE);
                ABS16(r, SCENE_TRANSITION_PAUSE_FLAG_ADDR) = 0u;
                RAM16(MODE7_FLIGHT_STATUS_FLAG_ADDR) = 0xFFFFu;
                r->a = 0xFFFFu;
                soe_nz16(r, r->a);
                return;
            }
            SOE_AT(0xBD87);
            ABS16(r, MODE7_FLIGHT_PITCH_ANGLE_ADDR) = 1u;
            ABS16(r, MODE7_DEPARTURE_MAP_Y_ADDR) = 0xFFFEu;
            ABS16(r, WINDOW_SLIDE_TRANSITION_STEP_ADDR) = 0u;
            ABS16(r, MODE7_SCENE_TRANSITION_STEP_ADDR) = 0u;
            SOE_AT(0xBDFE);
            ABS16(r, SCENE_TRANSITION_PAUSE_FLAG_ADDR) = 0u;
            RAM16(MODE7_FLIGHT_STATUS_FLAG_ADDR) = 0xFFFFu;
            r->a = 0xFFFFu;
            soe_nz16(r, r->a);
            return;
        }
        SOE_AT(0xBD35);
        caller_db = r->db;
        r->db = 0x80u;
        r->p |= SOE_M;
        r->x = 0xE05Cu;
        soe_nz16(r, r->x);
        for (;;) {
            SOE_AT_LOOP(0xBD3D, r);
            r->x += 5u;
            soe_set_a8(r, LONG8(0x800004u + r->x));
            if ((int8_t)SOE_A8(r) < 0) {
                goto at_BD76;
            }
            SOE_AT(0xBD47);
            soe_cmp8(r, SOE_A8(r), RAM8(MODE7_FLIGHT_STATUS_FLAG_ADDR));
            if (SOE_A8(r) == RAM8(MODE7_FLIGHT_STATUS_FLAG_ADDR)) {
                break;
            }
        }
        SOE_AT(0xBD4D);
        r->a = r->d;
        soe_set_a8(r, (uint8_t)(LONG8(0x800000u + r->x) + LONG8(0x800002u + r->x)));
        r->p &= (uint8_t)~SOE_M;
        r->a = (uint16_t)(((r->a << 2) - 0x0080u) << 1);
        RAM16(MODE7_CAMERA_WORLD_X_ADDR) = r->a;
        r->p |= SOE_M;
        soe_set_a8(r, (uint8_t)(LONG8(0x800001u + r->x) + LONG8(0x800003u + r->x)));
        r->p &= (uint8_t)~SOE_M;
        soe_carry(r, true);
        r->a = soe_sbc16(r, (uint16_t)(r->a << 2), 0x00E0u);
        RAM16(MODE7_CAMERA_WORLD_Y_ADDR) = (uint16_t)(r->a << 1);
        soe_carry(r, (r->a & 0x8000u) != 0);
    at_BD76:
        SOE_AT(0xBD76);
        r->db = caller_db;
        r->a = 0x000Cu;
        soe_nz16(r, r->a);
        soe_call_rtl(0x8C828Fu, r);   /* play_music_track */
        SOE_AT(0xBDFE);
        ABS16(r, SCENE_TRANSITION_PAUSE_FLAG_ADDR) = 0u;
        RAM16(MODE7_FLIGHT_STATUS_FLAG_ADDR) = 0xFFFFu;
        r->a = 0xFFFFu;
        soe_nz16(r, r->a);
        return;
    }
    SOE_AT(0xBD2D);
    SOE_AT(0xBDFE);
    ABS16(r, SCENE_TRANSITION_PAUSE_FLAG_ADDR) = 0u;
    RAM16(MODE7_FLIGHT_STATUS_FLAG_ADDR) = 0xFFFFu;
    r->a = 0xFFFFu;
    soe_nz16(r, r->a);
}
