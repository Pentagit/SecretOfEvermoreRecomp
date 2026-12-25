/*
 * $80:DB36 mode7_flight_speed_inertia_friction_step (knowledge entry of that name), RTS, 16-bit A, X, Y.
 *
 * Moves the vehicle over the map: adds the whole pixels of this frame's movement (the high bytes of $14A8, $14AA, signed)
 * to its position $14AC, $14AE. The world is 2,048 pixels wide and high and wraps. There is no friction in it, whatever
 * the name says; that is $80:CE72 and $80:CE97.
 * DP $16 = the last amount subtracted.
 *
 * SOE_FUZZ_WRAM(0x14A8, 8)
 */

/*
 * Routine Rating & Verification:
 * - Target Routine:   mode7_flight_speed_inertia_friction_step ($80DB36) [RTS]
 * - Test Method:      G1 differential testing (trampoline + 4th MB bridge in snes9x / cpu65816)
 * - Initial ROM ASM:  39 instructions (87 bytes)
 * - Compiled C ASM:   273 instructions [Calypsi 65816 -O1 --speed]
 * - Code Expansion:   7.0x instructions vs ROM
 * - ASM Closeness:    100% state parity per call (A, X, Y, S, D, DB, P, WRAM, I/O order match ROM)
 * - Rating Hash:      e4240d58e73ba958
 * - Rating Status:    VALID (unmodified since rating)
 */
#include "soe.h"
#include "soe_ram.h"

#define DP_PIXELS        0x16
#define WORLD_PIXEL_MASK 0x07FFu

SOE_BIND(mode7_flight_speed_inertia_friction_step, 0x80DB36, RTS)
{
    uint16_t movement, position;

    SOE_AT(0xDB36);
    movement = ABS16(r, MODE7_AIRCRAFT_VEL_X_ADDR);
    if (movement & 0x8000) {
        SOE_AT(0xDB3B);
        DP16(r, DP_PIXELS) = (uint16_t)((uint16_t)((movement - 1u) ^ 0xFFFFu) >> 8);
        soe_carry(r, true);
        position = soe_sbc16(r, ABS16(r, MODE7_CAMERA_WORLD_X_ADDR), DP16(r, DP_PIXELS));
    } else {
        SOE_AT(0xDB53);
        soe_carry(r, false);
        position = soe_adc16(r, (uint16_t)(movement >> 8), ABS16(r, MODE7_CAMERA_WORLD_X_ADDR));
    }
    ABS16(r, MODE7_CAMERA_WORLD_X_ADDR) = position & WORLD_PIXEL_MASK;

    movement = ABS16(r, MODE7_AIRCRAFT_VEL_Y_ADDR);
    if (movement & 0x8000) {
        SOE_AT(0xDB66);
        DP16(r, DP_PIXELS) = (uint16_t)((uint16_t)((movement - 1u) ^ 0xFFFFu) >> 8);
        soe_carry(r, true);
        position = soe_sbc16(r, ABS16(r, MODE7_CAMERA_WORLD_Y_ADDR), DP16(r, DP_PIXELS));
    } else {
        SOE_AT(0xDB7E);
        soe_carry(r, false);
        position = soe_adc16(r, (uint16_t)(movement >> 8), ABS16(r, MODE7_CAMERA_WORLD_Y_ADDR));
    }
    position &= WORLD_PIXEL_MASK;
    ABS16(r, MODE7_CAMERA_WORLD_Y_ADDR) = position;
    r->a = position;
    soe_nz16(r, position);
}
