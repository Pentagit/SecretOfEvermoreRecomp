/*
 * $80:DB04 apply_rotated_camera_translation_step (knowledge entry of that name), RTS, 16-bit A, X, Y, and
 * $80:DA9A camera_rotated_pan_step, RTS, the flight's movement of one frame: direction, movement, position.
 *
 * $DB04 moves the vehicle by the movement $14A8, $14AA and keeps the fraction. Flying backwards ($14B6 negative) it moves
 * by the negated movement, and the fraction is taken from the movement as it was.
 *
 * SOE_FUZZ_WRAM(0x14A4, 12)
 * SOE_FUZZ_WRAM(0x14B6, 2)
 */

/*
 * Routine Rating & Verification:
 * - Target Routine:   apply_rotated_camera_translation_step ($80DB04) [RTS]
 * - Test Method:      G1 differential testing (trampoline + 4th MB bridge in snes9x / cpu65816)
 * - Initial ROM ASM:  22 instructions (50 bytes)
 * - Compiled C ASM:   185 instructions [Calypsi 65816 -O1 --speed]
 * - Code Expansion:   8.4x instructions vs ROM
 * - ASM Closeness:    100% state parity per call (A, X, Y, S, D, DB, P, WRAM, I/O order match ROM)
 * - Rating Hash:      20eda7657a89f32a
 * - Rating Status:    VALID (unmodified since rating)
 */
#include "soe.h"
#include "soe_ram.h"

void calc_screen_rotation_sin_cos_bind(soe_regs r);             /* $80:DAA6: the direction */
void calc_rotated_velocity_vector_bind(soe_regs r);             /* $80:DACC: the movement */
void mode7_flight_speed_inertia_friction_step_bind(soe_regs r); /* $80:DB36: moves the vehicle by whole pixels */
void sign_extend_camera_delta_vector_bind(soe_regs r);          /* $80:DB8D: keeps the fraction */

SOE_BIND(apply_rotated_camera_translation_step, 0x80DB04, RTS)
{
    uint16_t movement_x, movement_y;

    SOE_AT(0xDB04);
    if (!(ABS16(r, MODE7_CAMERA_FORWARD_VELOCITY_ADDR) & 0x8000)) {
        mode7_flight_speed_inertia_friction_step_bind(r);
        sign_extend_camera_delta_vector_bind(r);
        return;
    }
    SOE_AT(0xDB11);
    movement_x = ABS16(r, MODE7_AIRCRAFT_VEL_X_ADDR);
    SOE_PUSH(0xDB14, movement_x);
    ABS16(r, MODE7_AIRCRAFT_VEL_X_ADDR) = (uint16_t)((movement_x - 1u) ^ 0xFFFFu);
    movement_y = ABS16(r, MODE7_AIRCRAFT_VEL_Y_ADDR);
    SOE_PUSH(0xDB1F, movement_y);
    ABS16(r, MODE7_AIRCRAFT_VEL_Y_ADDR) = (uint16_t)((movement_y - 1u) ^ 0xFFFFu);
    mode7_flight_speed_inertia_friction_step_bind(r);
    ABS16(r, MODE7_AIRCRAFT_VEL_Y_ADDR) = movement_y;
    ABS16(r, MODE7_AIRCRAFT_VEL_X_ADDR) = movement_x;
    sign_extend_camera_delta_vector_bind(r);
}

SOE_BIND(camera_rotated_pan_step, 0x80DA9A, RTS)
{
    SOE_AT(0xDA9A);
    r->p = (uint8_t)(r->p & ~(SOE_M | SOE_X));              /* REP #$30 */
    calc_screen_rotation_sin_cos_bind(r);
    calc_rotated_velocity_vector_bind(r);
    apply_rotated_camera_translation_step_bind(r);
}
