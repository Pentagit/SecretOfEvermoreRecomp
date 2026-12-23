/*
 * $90:94AB camera_center_and_clamp (knowledge entry of that name), 16-bit A, X, Y; it ends in $90:94CD, which clamps and returns.
 *
 * The point the camera looks at, for a new room: X, Y = the scripted camera's place plus half a screen (128, 112) while one is
 * set ($242B not negative), else the place of the character the player controls.
 */

/*
 * Routine Rating & Verification:
 * - Target Routine:   camera_center_and_clamp ($9094AB) [RTL]
 * - Test Method:      G1 differential testing (trampoline + 4th MB bridge in snes9x / cpu65816)
 * - Initial ROM ASM:  68 instructions (154 bytes)
 * - Compiled C ASM:   160 instructions [Calypsi 65816 -O1 --speed]
 * - Code Expansion:   2.4x instructions vs ROM
 * - ASM Closeness:    100% state parity per call (A, X, Y, S, D, DB, P, WRAM, I/O order match ROM)
 * - Rating Hash:      f182f5c2396f2442
 * - Rating Status:    VALID (unmodified since rating)
 */
#include "soe.h"
#include "soe_ram.h"

#define HALF_SCREEN_X 0x0080u
#define HALF_SCREEN_Y 0x0070u

SOE_BIND(camera_center_and_clamp, 0x9094AB, RTL)
{
    uint16_t scripted_x;

    SOE_AT(0x94AB);
    scripted_x = ABS16(r, CAMERA_SCRIPTED_TARGET_X_ADDR);
    if (scripted_x & 0x8000) {
        SOE_AT(0x94C0);
        r->y = ABS16(r, CAMERA_TARGET_ACTOR_PTR_ADDR);
        r->x = ABSI16(r, ENTITY_RECORD_POS_X_OFF, r->y);
        r->a = ABSI16(r, ENTITY_RECORD_POS_Y_OFF, r->y);
    } else {
        SOE_AT(0x94B0);
        r->x = (uint16_t)(scripted_x + HALF_SCREEN_X);
        soe_carry(r, false);
        r->a = soe_adc16(r, ABS16(r, CAMERA_SCRIPTED_TARGET_Y_ADDR), HALF_SCREEN_Y);
    }
    r->y = r->a;
    soe_nz16(r, r->y);
    soe_call_rtl(0x9094CDu, r);                             /* camera_viewport_bounds_clamp_and_seam_check */
}
