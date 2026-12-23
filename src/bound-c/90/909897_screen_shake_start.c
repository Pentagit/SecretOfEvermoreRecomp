/*
 * $90:9897 screen_shake_start (knowledge entry of that name), RTL, 16-bit A, X, Y.
 *
 * Starts a screen shake of 4 pixels each way: switches it on (DP $C3 counts the starters) and sets both magnitudes.
 */

/*
 * Routine Rating & Verification:
 * - Target Routine:   screen_shake_start ($909897) [RTL]
 * - Test Method:      G1 differential testing (trampoline + 4th MB bridge in snes9x / cpu65816)
 * - Initial ROM ASM:  5 instructions (14 bytes)
 * - Compiled C ASM:   20 instructions [Calypsi 65816 -O1 --speed]
 * - Code Expansion:   4.0x instructions vs ROM
 * - ASM Closeness:    100% state parity per call (A, X, Y, S, D, DB, P, WRAM, I/O order match ROM)
 * - Rating Hash:      69725e213395264f
 * - Rating Status:    VALID (unmodified since rating)
 */
#include "soe.h"
#include "soe_ram.h"

#define DP_SHAKING 0xC3
#define MAGNITUDE  0x0004u

SOE_BIND(screen_shake_start, 0x909897, RTL)
{
    SOE_AT(0x9897);
    DP16(r, DP_SHAKING)++;
    RAM16(SHAKE_MAGNITUDE_X_ADDR) = MAGNITUDE;
    RAM16(SHAKE_MAGNITUDE_Y_ADDR) = MAGNITUDE;
    r->a = MAGNITUDE;
    soe_nz16(r, MAGNITUDE);
}
