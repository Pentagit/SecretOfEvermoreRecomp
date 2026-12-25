/*
 * $8C:C41B sum_collected_chest_flags_tally (knowledge entry of that name), RTL, 16-bit A, X, Y.
 *
 * A = DP $12 = the sum of the 13 words from $7E:2517 on. The name says chests are counted; the code adds the words up as they
 * are.
 */

/*
 * Routine Rating & Verification:
 * - Target Routine:   sum_collected_chest_flags_tally ($8CC41B) [RTL]
 * - Test Method:      G1 differential testing (trampoline + 4th MB bridge in snes9x / cpu65816)
 * - Initial ROM ASM:  16 instructions (27 bytes)
 * - Compiled C ASM:   96 instructions [Calypsi 65816 -O1 --speed]
 * - Code Expansion:   6.0x instructions vs ROM
 * - ASM Closeness:    100% state parity per call (A, X, Y, S, D, DB, P, WRAM, I/O order match ROM)
 * - Rating Hash:      9f896a8dbc9621b6
 * - Rating Status:    VALID (unmodified since rating)
 */
#include "soe.h"

#define DP_SUM      0x12
#define WORDS       0x2517u
#define LAST_WORD   0x0018u

SOE_DB_GATE(sum_collected_chest_flags_tally) { (void)r; return true; }   /* it sets DB = $7E itself */

SOE_BIND(sum_collected_chest_flags_tally, 0x8CC41B, RTL)
{
    SOE_AT(0xC41B);
    DP16(r, DP_SUM) = 0;
    r->x = LAST_WORD;
    do {
        SOE_AT(0xC426);
        soe_carry(r, false);
        DP16(r, DP_SUM) = soe_adc16(r, RAM16(WORDS + r->x), DP16(r, DP_SUM));
        r->x = (uint16_t)(r->x - 2u);
    } while (!(r->x & 0x8000));
    SOE_AT(0xC432);
    r->a = DP16(r, DP_SUM);
    soe_nz16(r, r->a);
}
