/*
 * $80:DACC calc_rotated_velocity_vector (knowledge/routines/calc_rotated_velocity_vector.md), RTS, 16-bit A, X, Y.
 *
 * The vehicle's movement of this frame on both map axes, in 8.8 pixels: the direction ($14A4 cosine, $14A6 sine) times the
 * whole part of its speed's amount |$14B6|, added to what the last frame left over in $14A8 and $14AA (a fraction once
 * $80:DB8D has kept the low byte). The product is a loop of additions. Standing still clears both.
 *
 * SOE_FUZZ_WRAM(0x14A4, 8)
 * SOE_FUZZ_WRAM(0x14B6, 2)
 */

/*
 * Routine Rating & Verification:
 * - Target Routine:   calc_rotated_velocity_vector ($80DACC) [RTS]
 * - Test Method:      G1 differential testing (trampoline + 4th MB bridge in snes9x / cpu65816)
 * - Initial ROM ASM:  28 instructions (56 bytes)
 * - Compiled C ASM:   269 instructions [Calypsi 65816 -O1 --speed]
 * - Code Expansion:   9.6x instructions vs ROM
 * - ASM Closeness:    100% state parity per call (A, X, Y, S, D, DB, P, WRAM, I/O order match ROM)
 * - Rating Hash:      97b7b15687b399a5
 * - Rating Status:    VALID (unmodified since rating)
 */
#include "soe.h"
#include "soe_ram.h"

SOE_BIND(calc_rotated_velocity_vector, 0x80DACC, RTS)
{
    uint16_t speed, steps;

    SOE_AT(0xDACC);
    speed = ABS16(r, MODE7_CAMERA_FORWARD_VELOCITY_ADDR);
    if (speed == 0) {
        SOE_AT(0xDAFD);
        ABS16(r, MODE7_AIRCRAFT_VEL_X_ADDR) = 0;
        ABS16(r, MODE7_AIRCRAFT_VEL_Y_ADDR) = 0;
        r->a = 0;
        soe_nz16(r, 0);
        return;
    }
    if (speed & 0x8000) {
        SOE_AT(0xDAD3);
        speed = (uint16_t)((speed - 1u) ^ 0xFFFFu);
    } else {
        SOE_AT(0xDAD7);
    }
    steps = (uint16_t)(speed >> 8);
    SOE_PUSH(0xDADB, steps);

    r->x = steps;
    r->a = ABS16(r, MODE7_AIRCRAFT_VEL_X_ADDR);
    soe_nz16(r, r->a);
    for (;;) {
        SOE_AT_LOOP(0xDAE0, r);
        r->x--;
        soe_nz16(r, r->x);
        if (r->x & 0x8000) break;
        soe_carry(r, false);
        r->a = soe_adc16(r, r->a, ABS16(r, MODE7_AIRCRAFT_POS_X_ADDR));
    }
    SOE_AT(0xDAE9);
    ABS16(r, MODE7_AIRCRAFT_VEL_X_ADDR) = r->a;

    r->x = steps;                                           /* PLX */
    r->a = ABS16(r, MODE7_AIRCRAFT_VEL_Y_ADDR);
    soe_nz16(r, r->a);
    for (;;) {
        SOE_AT_LOOP(0xDAF0, r);
        r->x--;
        soe_nz16(r, r->x);
        if (r->x & 0x8000) break;
        soe_carry(r, false);
        r->a = soe_adc16(r, r->a, ABS16(r, MODE7_AIRCRAFT_POS_Y_ADDR));
    }
    SOE_AT(0xDAF9);
    ABS16(r, MODE7_AIRCRAFT_VEL_Y_ADDR) = r->a;
}
