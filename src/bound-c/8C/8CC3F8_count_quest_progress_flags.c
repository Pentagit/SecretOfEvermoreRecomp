/*
 * $8C:C3F8 count_quest_progress_flags (knowledge entry of that name), RTL, 16-bit A, X, Y.
 *
 * Counts how many of 20 story flags are set: A = DP $12 = the count. Two tables in the ROM hold each flag's word address in
 * WRAM ($8C:BBB0) and its bit ($8C:BBD8). DP $14 = the last address.
 */

/*
 * Routine Rating & Verification:
 * - Target Routine:   count_quest_progress_flags ($8CC3F8) [RTL]
 * - Test Method:      G1 differential testing (trampoline + 4th MB bridge in snes9x / cpu65816)
 * - Initial ROM ASM:  18 instructions (35 bytes)
 * - Compiled C ASM:   107 instructions [Calypsi 65816 -O1 --speed]
 * - Code Expansion:   5.9x instructions vs ROM
 * - ASM Closeness:    100% state parity per call (A, X, Y, S, D, DB, P, WRAM, I/O order match ROM)
 * - Rating Hash:      e660b19cbf8ad624
 * - Rating Status:    VALID (unmodified since rating)
 */
#include "soe.h"

#define DP_COUNT      0x12
#define DP_FLAG_WORD  0x14
#define FLAG_ADDRESSES 0x8CBBB0u
#define FLAG_BITS     0x8CBBD8u
#define LAST_FLAG     0x0026u

/* It runs under its own DB $7E, and the table's addresses are WRAM. */
SOE_DB_GATE(count_quest_progress_flags) { (void)r; return true; }

SOE_BIND(count_quest_progress_flags, 0x8CC3F8, RTL)
{
    SOE_AT(0xC3F8);
    DP16(r, DP_COUNT) = 0;
    r->x = LAST_FLAG;
    do {
        SOE_AT(0xC403);
        DP16(r, DP_FLAG_WORD) = ROM16(FLAG_ADDRESSES + r->x);
        if (RAM16(DP16(r, DP_FLAG_WORD)) & ROM16(FLAG_BITS + r->x)) {
            SOE_AT(0xC411);
            DP16(r, DP_COUNT)++;
        } else {
            SOE_AT(0xC413);
        }
        r->x = (uint16_t)(r->x - 2u);
    } while (!(r->x & 0x8000));
    SOE_AT(0xC417);
    r->a = DP16(r, DP_COUNT);
    soe_nz16(r, r->a);
}
