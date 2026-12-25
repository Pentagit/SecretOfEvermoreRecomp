/*
 * $80:C3E2 calc_quadratic_attenuation_from_timer (knowledge/routines/calc_quadratic_attenuation_from_timer.md), RTL,
 * 16-bit A, X, Y.
 *
 * How high the vehicle flies, from the flight's progress $0E72: a parabola, 0 in the middle of the flight and 127 * 127
 * / 128 at both ends, in $14BA (the tables of the horizon, the scale and the vehicle's sprite are indexed by it).
 * d = |progress / 2 - 128| - 1 (0 stays 0); $14BA = bits 7..13 of d * d.
 * DP $02 = d. The multiplier gets d in both bytes with one 16-bit store.
 *
 * SOE_FUZZ_WRAM(0x0E72, 2)
 */

/*
 * Routine Rating & Verification:
 * - Target Routine:   calc_quadratic_attenuation_from_timer ($80C3E2) [RTL]
 * - Test Method:      G1 differential testing (trampoline + 4th MB bridge in snes9x / cpu65816)
 * - Initial ROM ASM:  21 instructions (40 bytes)
 * - Compiled C ASM:   142 instructions [Calypsi 65816 -O1 --speed]
 * - Code Expansion:   6.8x instructions vs ROM
 * - ASM Closeness:    100% state parity per call (A, X, Y, S, D, DB, P, WRAM, I/O order match ROM)
 * - Rating Hash:      91251ee3df9e1e5f
 * - Rating Status:    VALID (unmodified since rating)
 */
#include "soe.h"
#include "soe_ram.h"

#define DP_DISTANCE  0x02
#define MIDDLE       0x0080u        /* of progress / 2 */
#define REG_WRMPYA16 0x004202u
#define REG_RDMPYL   0x004216u

SOE_BIND(calc_quadratic_attenuation_from_timer, 0x80C3E2, RTL)
{
    uint16_t distance, square, height;

    SOE_AT(0xC3E2);
    soe_carry(r, true);
    distance = soe_sbc16(r, (uint16_t)(ABS16(r, MODE7_FLIGHT_PITCH_ANGLE_ADDR) >> 1), MIDDLE);   /* V is the caller's */
    if (distance & 0x8000) {
        SOE_AT(0xC3EC);
        distance = (uint16_t)((distance - 1u) ^ 0xFFFFu);
    } else {
        SOE_AT(0xC3F0);
    }
    if (distance != 0) {
        SOE_AT(0xC3F2);
        distance--;
    } else {
        SOE_AT(0xC3F3);
    }
    DP16(r, DP_DISTANCE) = distance;
    soe_io_write16(REG_WRMPYA16, (uint16_t)((uint16_t)(distance << 8 | distance >> 8) | distance));

    square = soe_io_read16(REG_RDMPYL);
    soe_carry(r, (square & 0x8000) != 0);
    square = (uint16_t)(square << 1);
    height = (uint16_t)(square >> 8) & 0x007F;
    ABS16(r, MODE7_SCENE_TRANSITION_STEP_ADDR) = height;
    r->a = height;
    soe_nz16(r, height);
}
