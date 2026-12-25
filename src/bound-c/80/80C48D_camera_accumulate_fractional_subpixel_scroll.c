/*
 * $80:C48D camera_accumulate_fractional_subpixel_scroll (knowledge entry of that name), RTL, 16-bit A, X, Y.
 *
 * Turns the vehicle by minus A (8.8 fixed point, 256 steps a turn): $14B0 is the heading with its fraction, DP $BB the
 * heading rounded to a whole step, which the Mode 7 matrix and the movement read.
 *
 * SOE_FUZZ_WRAM(0x14B0, 2)
 */

/*
 * Routine Rating & Verification:
 * - Target Routine:   camera_accumulate_fractional_subpixel_scroll ($80C48D) [RTL]
 * - Test Method:      G1 differential testing (trampoline + 4th MB bridge in snes9x / cpu65816)
 * - Initial ROM ASM:  11 instructions (22 bytes)
 * - Compiled C ASM:   108 instructions [Calypsi 65816 -O1 --speed]
 * - Code Expansion:   9.8x instructions vs ROM
 * - ASM Closeness:    100% state parity per call (A, X, Y, S, D, DB, P, WRAM, I/O order match ROM)
 * - Rating Hash:      ea9f0f3fe582b5bd
 * - Rating Status:    VALID (unmodified since rating)
 */
#include "soe.h"
#include "soe_ram.h"

#define DP_HEADING 0xBB
#define HALF_STEP  0x0080u

SOE_BIND(camera_accumulate_fractional_subpixel_scroll, 0x80C48D, RTL)
{
    uint16_t heading;

    SOE_AT(0xC48D);
    heading = (uint16_t)(ABS16(r, MODE7_CAMERA_HEADING_ANGLE_ADDR) + (uint16_t)((r->a - 1u) ^ 0xFFFFu));
    ABS16(r, MODE7_CAMERA_HEADING_ANGLE_ADDR) = heading;
    soe_carry(r, false);
    heading = (uint16_t)(soe_adc16(r, heading, HALF_STEP) >> 8);
    DP16(r, DP_HEADING) = heading;
    r->a = heading;
    soe_nz8(r, (uint8_t)heading);                           /* XBA: N and Z of the low byte */
}
