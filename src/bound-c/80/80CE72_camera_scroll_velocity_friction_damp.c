/*
 * $80:CE72 camera_scroll_velocity_friction_damp (knowledge/routines/camera_scroll_velocity_friction_damp.md), RTS,
 * 16-bit A, X, Y.
 *
 * The vehicle's turn slows down when the pad is let go: the turning speed $14B2 moves towards 0 by twice the turning
 * acceleration $1476 a frame and stops at 0. The second SBC (ADC) takes the first one's carry in, so the step is one
 * less when it borrows (carries).
 *
 * SOE_FUZZ_WRAM(0x14B2, 2)
 * SOE_FUZZ_WRAM(0x1476, 2)
 */

/*
 * Routine Rating & Verification:
 * - Target Routine:   camera_scroll_velocity_friction_damp ($80CE72) [RTS]
 * - Test Method:      G1 differential testing (trampoline + 4th MB bridge in snes9x / cpu65816)
 * - Initial ROM ASM:  16 instructions (37 bytes)
 * - Compiled C ASM:   161 instructions [Calypsi 65816 -O1 --speed]
 * - Code Expansion:   10.1x instructions vs ROM
 * - ASM Closeness:    100% state parity per call (A, X, Y, S, D, DB, P, WRAM, I/O order match ROM)
 * - Rating Hash:      89bdc93b2bceb2ff
 * - Rating Status:    VALID (unmodified since rating)
 */
#include "soe.h"
#include "soe_ram.h"

SOE_BIND(camera_scroll_velocity_friction_damp, 0x80CE72, RTS)
{
    uint16_t speed, drag;

    SOE_AT(0xCE72);
    speed = ABS16(r, MODE7_CAMERA_PAN_VELOCITY_ADDR);
    r->a = speed;
    soe_nz16(r, speed);
    if (speed == 0) { SOE_AT(0xCE96); return; }

    drag = ABS16(r, MODE7_CAMERA_PAN_ACCEL_ADDR);
    if (!(speed & 0x8000)) {
        SOE_AT(0xCE79);
        soe_carry(r, true);
        speed = soe_sbc16(r, speed, drag);
        speed = soe_sbc16(r, speed, drag);
        if (speed & 0x8000) { SOE_AT(0xCE82); speed = 0; soe_nz16(r, 0); }
        else SOE_AT(0xCE85);
    } else {
        SOE_AT(0xCE87);
        soe_carry(r, false);
        speed = soe_adc16(r, speed, drag);
        speed = soe_adc16(r, speed, drag);
        if (!(speed & 0x8000)) { SOE_AT(0xCE90); speed = 0; soe_nz16(r, 0); }
        else SOE_AT(0xCE93);
    }
    ABS16(r, MODE7_CAMERA_PAN_VELOCITY_ADDR) = speed;
    r->a = speed;
}
