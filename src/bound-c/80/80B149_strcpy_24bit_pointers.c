/*
 * $80:B149 strcpy_24bit_pointers (knowledge/routines/strcpy_24bit_pointers.md), RTL.
 *
 * Copies a null-terminated byte string from [$26] to [$22], advancing Y until the 0x00 terminator.
 */

/*
 * Routine Rating & Verification:
 * - Target Routine:   sub_80B151 ($80B151) [RTL]
 * - Test Method:      G1 differential testing (trampoline + 4th MB bridge in snes9x / cpu65816)
 * - Initial ROM ASM:  6 instructions (10 bytes)
 * - Compiled C ASM:   145 instructions [Calypsi 65816 -O1 --speed]
 * - Code Expansion:   24.2x instructions vs ROM
 * - ASM Closeness:    100% state parity per call (A, X, Y, S, D, DB, P, WRAM, I/O order match ROM)
 * - Rating Hash:      d339c8227867e16e
 * - Rating Status:    VALID (unmodified since rating)
 */
#include "soe.h"

SOE_BIND(strcpy_24bit_pointers, 0x80B149, RTL)
{
    uint32_t src = SOE_DPPTR(r, 0x26);
    uint32_t dst = SOE_DPPTR(r, 0x22);
    uint16_t y = 0;
    uint8_t ch;

    SOE_AT(0xB149);
    for (;;) {
        ch = LONG8(src + y);
        LONG8(dst + y) = ch;
        if (ch == 0) {
            break;
        }
        SOE_AT(0xB150);
        y = (uint16_t)(y + 1u);
    }

    r->y = y;
    soe_set_a8(r, 0);
    soe_nz8(r, 0);
    r->p &= (uint8_t)~SOE_M;
}

SOE_BIND(sub_80B151, 0x80B151, RTL)
{
    /* Entered at the copy's LDA (the ROM's BNE goes to the INY before it): copy until a zero byte. */
    const uint32_t src = SOE_DPPTR(r, 0x26);
    const uint32_t dst = SOE_DPPTR(r, 0x22);

    SOE_AT(0xB151);
    for (;;) {
        const uint8_t ch = LONG8(src + r->y);                    /* LDA [$26],y */
        soe_set_a8(r, ch);
        soe_nz8(r, ch);
        LONG8(dst + r->y) = ch;                                  /* STA [$22],y */
        if (ch == 0) break;                                      /* BNE $B150 */
        SOE_AT_LOOP(0xB150, r);                                  /* a long string: the ROM may take the rest */
        r->y = (uint16_t)(r->y + 1u);                            /* INY */
        soe_nz16(r, r->y);
    }
    r->p &= (uint8_t)~SOE_M;                                     /* REP #$20 */
}

