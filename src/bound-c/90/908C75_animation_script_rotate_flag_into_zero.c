/*
 * $90:8C75 animation_script_rotate_flag_into_zero (knowledge entry of that name), RTS, 8-bit A, 16-bit X, Y.
 *
 * An animation opcode: sets bit 1 of the byte at record + $26. Nothing is rotated.
 */

/*
 * Routine Rating & Verification:
 * - Target Routine:   animation_script_rotate_flag_into_zero ($908C75) [RTS]
 * - Test Method:      G1 differential testing (trampoline + 4th MB bridge in snes9x / cpu65816)
 * - Initial ROM ASM:  4 instructions (9 bytes)
 * - Compiled C ASM:   102 instructions [Calypsi 65816 -O1 --speed]
 * - Code Expansion:   25.5x instructions vs ROM
 * - ASM Closeness:    100% state parity per call (A, X, Y, S, D, DB, P, WRAM, I/O order match ROM)
 * - Rating Hash:      1bcf76dcfd125c91
 * - Rating Status:    VALID (unmodified since rating)
 */
#include "soe.h"

#define RECORD_BYTE_26 0x26u

SOE_BIND(animation_script_rotate_flag_into_zero, 0x908C75, RTS)
{
    SOE_AT(0x8C75);
    soe_set_a8(r, ABSI8(r, RECORD_BYTE_26, r->y) | 0x02);
    ABSI8(r, RECORD_BYTE_26, r->y) = SOE_A8(r);
    soe_nz8(r, SOE_A8(r));
}
