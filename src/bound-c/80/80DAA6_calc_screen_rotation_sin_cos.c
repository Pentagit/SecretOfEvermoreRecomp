/*
 * $80:DAA6 calc_screen_rotation_sin_cos (knowledge/routines/calc_screen_rotation_sin_cos.md), RTS, 16-bit A, X, Y.
 *
 * The direction the vehicle flies, as a vector of length 256: $14A6 = sine and $14A4 = cosine of minus its heading (DP $BB,
 * 256 steps a turn), from the signed table at $80:88A3. Both are 0 while it stands still ($14B6 = 0).
 *
 * SOE_FUZZ_WRAM(0x14B6, 2)
 */

/*
 * Routine Rating & Verification:
 * - Target Routine:   calc_screen_rotation_sin_cos ($80DAA6) [RTS]
 * - Test Method:      G1 differential testing (trampoline + 4th MB bridge in snes9x / cpu65816)
 * - Initial ROM ASM:  16 instructions (38 bytes)
 * - Compiled C ASM:   162 instructions [Calypsi 65816 -O1 --speed]
 * - Code Expansion:   10.1x instructions vs ROM
 * - ASM Closeness:    100% state parity per call (A, X, Y, S, D, DB, P, WRAM, I/O order match ROM)
 * - Rating Hash:      da2b7e5bf048e1e3
 * - Rating Status:    VALID (unmodified since rating)
 */
#include "soe.h"
#include "soe_ram.h"

#define DP_HEADING   0xBB
#define SINE_TABLE   0x8088A3u      /* 320 signed words, 256 a turn */
#define COSINE_TABLE 0x808923u      /* the same table a quarter turn on */

SOE_BIND(calc_screen_rotation_sin_cos, 0x80DAA6, RTS)
{
    uint16_t angle, index, cosine;

    SOE_AT(0xDAA6);
    angle = (uint16_t)((DP16(r, DP_HEADING) - 1u) ^ 0xFFFFu);
    r->a = angle;
    r->x = ABS16(r, MODE7_CAMERA_FORWARD_VELOCITY_ADDR);
    soe_nz16(r, r->x);
    if (r->x == 0) {
        SOE_AT(0xDAC5);
        ABS16(r, MODE7_AIRCRAFT_POS_X_ADDR) = 0;
        ABS16(r, MODE7_AIRCRAFT_POS_Y_ADDR) = 0;
        return;
    }
    SOE_AT(0xDAB1);
    index = (uint16_t)((angle & 0x00FF) << 1);
    ABS16(r, MODE7_AIRCRAFT_POS_Y_ADDR) = ROM16(SINE_TABLE + index);
    cosine = ROM16(COSINE_TABLE + index);
    ABS16(r, MODE7_AIRCRAFT_POS_X_ADDR) = cosine;
    r->a = cosine;
    r->x = index;
    soe_carry(r, false);                                    /* the ASL of an angle below 256 */
    soe_nz16(r, cosine);
}
