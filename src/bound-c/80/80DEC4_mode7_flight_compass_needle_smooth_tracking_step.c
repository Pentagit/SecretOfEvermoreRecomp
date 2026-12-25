/*
 * $80:DEC4 mode7_flight_compass_needle_smooth_tracking_step (knowledge entry of that name), RTS, 16-bit A, X, Y.
 *
 * Everything in the flight's picture that depends on the height $14BA (0..127) and the heading DP $BB, looked up in
 * tables of bank $80. There is no compass in it:
 *   - DP $BD = the heading a quarter turn back, for the Mode 7 matrix ($80:D934);
 *   - $14BC and $14B4, the vehicle's place and tilt on the screen, follow the tables' values by one a frame;
 *   - $14B8 = the scanline the ground starts at, $14C8 = the sky's offset, DP $B9 = the ground's distance step a scanline;
 *   - $14C2 = the horizon picture's x scroll: a turn is 1,024 pixels, less the window's slide $0E7A;
 *   - $14C0 and $14BE: two more words by height (the RAM map calls them the vehicle's sprite frame and x).
 *
 * SOE_FUZZ_WRAM(0x14B4, 1)
 * SOE_FUZZ_WRAM(0x14BC, 1)
 * SOE_FUZZ_WRAM(0x14BA, 1)
 * SOE_FUZZ_WRAM(0x0E7A, 1)
 */

/*
 * Routine Rating & Verification:
 * - Target Routine:   mode7_flight_compass_needle_smooth_tracking_step ($80DEC4) [RTS]
 * - Test Method:      G1 differential testing (trampoline + 4th MB bridge in snes9x / cpu65816)
 * - Initial ROM ASM:  55 instructions (123 bytes)
 * - Compiled C ASM:   470 instructions [Calypsi 65816 -O1 --speed]
 * - Code Expansion:   8.5x instructions vs ROM
 * - ASM Closeness:    100% state parity per call (A, X, Y, S, D, DB, P, WRAM, I/O order match ROM)
 * - Rating Hash:      5b625321ea221c29
 * - Rating Status:    VALID (unmodified since rating)
 */
#include "soe.h"
#include "soe_ram.h"

#define DP_DISTANCE_STEP 0xB9
#define DP_HEADING       0xBB
#define DP_ANGLE         0xBD
#define QUARTER_TURN     0x0040u

/* DB:, DB = $80: words by height / 4, bytes and words by height / 2, words by height */
#define SPRITE_Y_BY_HEIGHT      0xE1CFu
#define ROLL_BY_HEIGHT          0xF933u
#define GROUND_LINE_BY_HEIGHT   0xE18Fu
#define SKY_OFFSET_BY_HEIGHT    0xF693u
#define DISTANCE_STEP_BY_HEIGHT 0xE211u
#define SPRITE_FRAME_BY_HEIGHT  0xF6D3u
#define SPRITE_X_BY_HEIGHT      0xF753u

/* The flight runs with DB = $80, where the tables are ROM. */
#define HEIGHT_MAX              0x007Fu
SOE_DB_GATE(mode7_flight_compass_needle_smooth_tracking_step)
{
    return !(r->db & 0x40) && ABS16(r, MODE7_SCENE_TRANSITION_STEP_ADDR) <= HEIGHT_MAX;
}

SOE_BIND(mode7_flight_compass_needle_smooth_tracking_step, 0x80DEC4, RTS)
{
    uint16_t height, index, wanted, shown;

    SOE_AT(0xDEC4);
    DP16(r, DP_ANGLE) = (uint16_t)(DP16(r, DP_HEADING) - QUARTER_TURN) & 0x00FF;
    height = ABS16(r, MODE7_SCENE_TRANSITION_STEP_ADDR);
    index = (uint16_t)((height >> 2) << 1);

    wanted = ABSI16(r, SPRITE_Y_BY_HEIGHT, index);
    shown = ABS16(r, MODE7_AIRCRAFT_SPRITE_Y_ADDR);
    if (wanted == shown) {
        SOE_AT(0xDEE8);
    } else if (wanted > shown) {
        SOE_AT(0xDEE5);
        ABS16(r, MODE7_AIRCRAFT_SPRITE_Y_ADDR) = (uint16_t)(shown + 1u);
    } else {
        SOE_AT(0xDEE0);
        ABS16(r, MODE7_AIRCRAFT_SPRITE_Y_ADDR) = (uint16_t)(shown - 1u);
    }

    wanted = ABSI16(r, ROLL_BY_HEIGHT, index);
    shown = ABS16(r, MODE7_AIRCRAFT_ROLL_ANGLE_ADDR);
    if (wanted == shown) {
        SOE_AT(0xDEFA);
    } else if (wanted > shown) {
        SOE_AT(0xDEF7);
        ABS16(r, MODE7_AIRCRAFT_ROLL_ANGLE_ADDR) = (uint16_t)(shown + 1u);
    } else {
        SOE_AT(0xDEF2);
        ABS16(r, MODE7_AIRCRAFT_ROLL_ANGLE_ADDR) = (uint16_t)(shown - 1u);
    }

    index = (uint16_t)(height >> 1);
    ABS8(r, MODE7_CAMERA_PITCH_ALTITUDE_ADDR) = ABSI8(r, GROUND_LINE_BY_HEIGHT, index);
    ABS8(r, MODE7_CAMERA_FOCAL_DISTANCE_ADDR) = ABSI8(r, SKY_OFFSET_BY_HEIGHT, index);

    index = height & 0xFFFE;
    DP16(r, DP_DISTANCE_STEP) = ABSI16(r, DISTANCE_STEP_BY_HEIGHT, index);
    soe_carry(r, true);
    ABS16(r, MODE7_PARAM_M7A_OR_SCROLL_X_ADDR) =
        soe_sbc16(r, (uint16_t)(((0u - DP16(r, DP_HEADING)) & 0x00FF) << 2), ABS16(r, WINDOW_SLIDE_TRANSITION_STEP_ADDR));   /* V is the caller's */
    ABS16(r, MODE7_AIRCRAFT_SPRITE_FRAME_ADDR) = ABSI16(r, SPRITE_FRAME_BY_HEIGHT, index);

    soe_carry(r, (height & 0x8000) != 0);
    r->x = (uint16_t)(height << 1);
    r->a = ABSI16(r, SPRITE_X_BY_HEIGHT, r->x);
    ABS16(r, MODE7_AIRCRAFT_SPRITE_X_ADDR) = r->a;
    soe_nz16(r, r->a);
}
