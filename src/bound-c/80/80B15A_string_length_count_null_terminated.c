/*
 * $80:B15A string_length_count_null_terminated (knowledge entry of that name), RTL, 16-bit A, X, Y.
 *
 * strlen: X = the length of the 0-terminated text at DP $22 (address) and $24 (bank), Y = the address of its 0. A's low
 * byte is that 0, its high byte stays.
 */

/*
 * Routine Rating & Verification:
 * - Target Routine:   string_length_count_null_terminated ($80B15A) [RTL]
 * - Test Method:      G1 differential testing (trampoline + 4th MB bridge in snes9x / cpu65816)
 * - Initial ROM ASM:  15 instructions (25 bytes)
 * - Compiled C ASM:   143 instructions [Calypsi 65816 -O1 --speed]
 * - Code Expansion:   9.5x instructions vs ROM
 * - ASM Closeness:    100% state parity per call (A, X, Y, S, D, DB, P, WRAM, I/O order match ROM)
 * - Rating Hash:      2173ca61fd78d9e8
 * - Rating Status:    VALID (unmodified since rating)
 */
#include "soe.h"

#define DP_TEXT      0x22
#define DP_TEXT_BANK 0x24

/* The text's bank becomes DB: WRAM, or ROM space. */
SOE_DB_GATE(string_length_count_null_terminated)
{
    const uint8_t bank = DP8(r, DP_TEXT_BANK);
    return (bank & 0xFE) == 0x7E || bank >= 0xC0 || DP16(r, DP_TEXT) >= 0x8000u;
}

SOE_BIND(string_length_count_null_terminated, 0x80B15A, RTL)
{
    uint8_t caller_db = r->db;

    SOE_AT(0xB15A);
    r->p |= SOE_M;
    r->db = DP8(r, DP_TEXT_BANK);                           /* PHB; LDA $24; PHA; PLB */
    SOE_PUSH(0xB15F, r->db);
    r->x = 0;
    r->y = DP16(r, DP_TEXT);
    soe_nz16(r, r->y);
    for (;;) {
        SOE_AT_LOOP(0xB16A, r);
        soe_set_a8(r, ABSI8(r, 0x0000, r->y));
        if (SOE_A8(r) == 0) break;
        SOE_AT(0xB168);
        r->y++;
        r->x++;
        soe_nz16(r, r->x);
    }
    SOE_AT(0xB16F);
    r->db = caller_db;
    soe_nz8(r, caller_db);                                  /* PLB */
    r->p &= (uint8_t)~SOE_M;
}
