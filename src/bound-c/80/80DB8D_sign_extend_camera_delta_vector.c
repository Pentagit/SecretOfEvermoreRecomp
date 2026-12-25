/*
 * $80:DB8D sign_extend_camera_delta_vector (knowledge/routines/sign_extend_camera_delta_vector.md), RTS, 16-bit A, X, Y.
 *
 * After $80:DB36 has moved the vehicle by whole pixels: keeps the fraction of the movement $14A8, $14AA for the next
 * frame. The low byte stays, the high byte becomes $00 or, for a negative movement, $FF.
 *
 * SOE_FUZZ_WRAM(0x14A8, 4)
 */

/*
 * Routine Rating & Verification:
 * - Target Routine:   sign_extend_camera_delta_vector ($80DB8D) [RTS]
 * - Test Method:      G1 differential testing (trampoline + 4th MB bridge in snes9x / cpu65816)
 * - Initial ROM ASM:  15 instructions (38 bytes)
 * - Compiled C ASM:   95 instructions [Calypsi 65816 -O1 --speed]
 * - Code Expansion:   6.3x instructions vs ROM
 * - ASM Closeness:    100% state parity per call (A, X, Y, S, D, DB, P, WRAM, I/O order match ROM)
 * - Rating Hash:      08640e26d4dc54b6
 * - Rating Status:    VALID (unmodified since rating)
 */
#include "soe.h"
#include "soe_ram.h"

SOE_BIND(sign_extend_camera_delta_vector, 0x80DB8D, RTS)
{
    uint16_t movement;

    SOE_AT(0xDB8D);
    movement = ABS16(r, MODE7_AIRCRAFT_VEL_X_ADDR);
    if (movement & 0x8000) { SOE_AT(0xDB9A); movement |= 0xFF00; }
    else { SOE_AT(0xDB92); movement &= 0x00FF; }
    ABS16(r, MODE7_AIRCRAFT_VEL_X_ADDR) = movement;

    movement = ABS16(r, MODE7_AIRCRAFT_VEL_Y_ADDR);
    if (movement & 0x8000) { SOE_AT(0xDBAC); movement |= 0xFF00; }
    else { SOE_AT(0xDBA5); movement &= 0x00FF; }
    ABS16(r, MODE7_AIRCRAFT_VEL_Y_ADDR) = movement;
    r->a = movement;
    soe_nz16(r, movement);
}
