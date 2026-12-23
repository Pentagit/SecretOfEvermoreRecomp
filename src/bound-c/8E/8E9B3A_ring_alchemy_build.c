/*
 * $8E:9B3A ring_alchemy_build (knowledge entry of that name), RTL, 16-bit A, X, Y.
 *
 * Builds the alchemy ring from the nine equipped formulas ($0AD2, a byte each, bit 7 = empty), last to first: the icon of
 * each ($C4:5BAF) goes into the list at $07F0 (DP $12 = the offset from $07EC), $07EC counts them. The cursor $07EE goes
 * back to 0 when it stands past the new end.
 */

/*
 * Routine Rating & Verification:
 * - Target Routine:   ring_alchemy_build ($8E9B3A) [RTL]
 * - Test Method:      G1 differential testing (trampoline + 4th MB bridge in snes9x / cpu65816)
 * - Initial ROM ASM:  24 instructions (53 bytes)
 * - Compiled C ASM:   271 instructions [Calypsi 65816 -O1 --speed]
 * - Code Expansion:   11.3x instructions vs ROM
 * - ASM Closeness:    100% state parity per call (A, X, Y, S, D, DB, P, WRAM, I/O order match ROM)
 * - Rating Hash:      c7f8245f696cb073
 * - Rating Status:    VALID (unmodified since rating)
 */
#include "soe.h"
#include "soe_ram.h"

#define DP_LIST_END  0x12
#define FIRST_ICON   0x0004u        /* behind the count and the cursor */
#define LAST_FORMULA 0x0008u
#define ICONS        0xC45BAFu

SOE_BIND(ring_alchemy_build, 0x8E9B3A, RTL)
{
    uint8_t formula;

    SOE_AT(0x9B3A);
    r->y = LAST_FORMULA;
    DP16(r, DP_LIST_END) = FIRST_ICON;
    ABS16(r, RING_BOY_ALCHEMY_COUNT_ADDR) = 0;
    do {
        SOE_AT(0x9B45);
        formula = ABSI8(r, RING_EQUIPPED_ALCH_0_ADDR, r->y);
        if (formula & 0x80) {
            SOE_AT(0x9B60);
        } else {
            SOE_AT(0x9B4F);
            r->x = (uint16_t)((r->d & 0xFF00) | formula);   /* TDC; 8-bit LDA; TAX */
            r->a = ROM16(ICONS + r->x);
            r->x = DP16(r, DP_LIST_END);
            ABSI16(r, RING_BOY_ALCHEMY_COUNT_ADDR, r->x) = r->a;
            r->x = (uint16_t)(r->x + 2u);
            DP16(r, DP_LIST_END) = r->x;
            ABS16(r, RING_BOY_ALCHEMY_COUNT_ADDR)++;
        }
        r->y--;
    } while (!(r->y & 0x8000));
    SOE_AT(0x9B63);
    r->a = ABS16(r, RING_BOY_ALCHEMY_CURSOR_ADDR);
    soe_cmp16(r, r->a, ABS16(r, RING_BOY_ALCHEMY_COUNT_ADDR));
    if (r->p & SOE_N) { SOE_AT(0x9B6E); return; }
    SOE_AT(0x9B6B);
    ABS16(r, RING_BOY_ALCHEMY_CURSOR_ADDR) = 0;
}
