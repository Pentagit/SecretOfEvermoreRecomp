/*
 * $8C:DC87 script_op_58_music_fade_in (knowledge entry of that name), RTS, 16-bit A, X, Y.
 *
 * Starts a music fade-in: step $10 in DP $9B, and the first step at once. C = 1: the script goes on.
 * One PEA gives both banks: $80 for the call, $7E afterwards, whatever the caller's was.
 */

/*
 * Routine Rating & Verification:
 * - Target Routine:   script_op_58_music_fade_in ($8CDC87) [RTS]
 * - Test Method:      G1 differential testing (trampoline + 4th MB bridge in snes9x / cpu65816)
 * - Initial ROM ASM:  10 instructions (19 bytes)
 * - Compiled C ASM:   61 instructions [Calypsi 65816 -O1 --speed]
 * - Code Expansion:   6.1x instructions vs ROM
 * - ASM Closeness:    100% state parity per call (A, X, Y, S, D, DB, P, WRAM, I/O order match ROM)
 * - Rating Hash:      2ad802836fd23e22
 * - Rating Status:    VALID (unmodified since rating)
 */
#include "soe.h"

#define DP_FADE_STEP 0x9B
#define FADE_IN      0x10

SOE_BIND(script_op_58_music_fade_in, 0x8CDC87, RTS)
{
    SOE_AT(0xDC87);
    soe_set_a8(r, FADE_IN);
    DP8(r, DP_FADE_STEP) = FADE_IN;
    r->db = 0x80;                                           /* PEA $7E80; PLB */
    soe_nz8(r, r->db);
    soe_call_rtl(0x8C8619u, r);                             /* audio_music_fade_step */
    r->db = 0x7E;                                           /* PLB */
    soe_nz8(r, r->db);
    soe_carry(r, true);
}
