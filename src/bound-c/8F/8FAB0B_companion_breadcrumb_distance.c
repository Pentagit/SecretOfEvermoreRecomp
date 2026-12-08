/*
 * Routines: sub_8FAB0B, sub_8FAB1E ($8F:AB0B, $8F:AB1E)
 * Companion breadcrumb history distance accumulator and threshold check.
 */

/*
 * Routine Rating & Verification:
 * - Target Routine:   sub_8FAB1E ($8FAB1E) [RTL]
 * - Test Method:      G1 differential testing (trampoline + 4th MB bridge in snes9x / cpu65816)
 * - Initial ROM ASM:  46 instructions (80 bytes)
 * - Compiled C ASM:   3 instructions [Calypsi 65816 -O1 --speed]
 * - Code Expansion:   0.1x instructions vs ROM
 * - ASM Closeness:    100% state parity per call (A, X, Y, S, D, DB, P, WRAM, I/O order match ROM)
 * - Rating Hash:      d7d93419d32b1f4f
 * - Rating Status:    VALID (unmodified since rating)
 */
#include "soe.h"

static void companion_distance_walk(soe_regs r, uint8_t a_init) {
    SOE_AT(0xAB1E);
    uint8_t d12 = a_init;
    uint8_t d14 = a_init;
    DP8(r, 0x12u) = d12;
    DP8(r, 0x14u) = d14;

    uint16_t y = DP16(r, 0x4Eu);
    r->y = y;
    uint16_t x = (uint16_t)(ABSI16(r, 0x3BFFu, y) - 5u);
    uint16_t bound = DP16(r, 0x4Eu);

    while ((int16_t)(x - bound) >= 0) {
        SOE_AT(0xAB32);
        uint8_t diff_y = (uint8_t)(ABSI8(r, 0x3BC9u, x) - ABSI8(r, 0x3BCCu, x));
        if ((diff_y & 0x80u) == 0u) {
            SOE_AT(0xAB3B);            /* the BMI falls through: each path has its own mark, or the walk takes the BMI */
            diff_y = (uint8_t)((uint8_t)(~diff_y) + 1u);
        }
        SOE_AT(0xAB3E);
        diff_y = (uint8_t)(diff_y << 1);
        DP8(r, 0x13u) = diff_y;

        x = (uint16_t)(x - 1u);
        uint8_t diff_x = (uint8_t)(ABSI8(r, 0x3BC9u, x) - ABSI8(r, 0x3BCCu, x));
        if ((diff_x & 0x80u) == 0u) {
            SOE_AT(0xAB4B);
            diff_x = (uint8_t)((uint8_t)(~diff_x) + 1u);
        }
        SOE_AT(0xAB4E);

        uint8_t cmp_res = (uint8_t)(diff_x - diff_y);
        uint8_t term = diff_x;
        if ((cmp_res & 0x80u) == 0u) {
            SOE_AT(0xAB52);            /* LDA $13 */
            term = diff_y;
        }
        SOE_AT(0xAB54);

        r->p &= (uint8_t)~SOE_C;
        uint8_t sum = soe_adc8(r, d12, term);
        if ((r->p & SOE_N) != 0u) {
            // done_neg: 8FAB69 LDA $14; REP #$31; RTL
            SOE_AT(0xAB69);
            r->x = x;
            r->a = (uint16_t)((r->a & 0xFF00u) | d14);
            r->p &= (uint8_t)~(SOE_M | SOE_X | SOE_C);
            if (d14 & 0x80u) r->p |= SOE_N; else r->p &= (uint8_t)~SOE_N;
            if (d14 == 0u) r->p |= SOE_Z; else r->p &= (uint8_t)~SOE_Z;
            return;
        }
        d12 = sum;
        DP8(r, 0x12u) = d12;
        x = (uint16_t)(x - 2u);
    }

    // done_bmi: 8FAB61 LDA $14; SEC; SBC $12; REP #$30; RTL
    SOE_AT(0xAB61);
    r->x = x;
    r->p |= SOE_C;
    uint8_t diff = soe_sbc8(r, d14, d12);
    r->a = (uint16_t)((r->a & 0xFF00u) | diff);
    r->p &= (uint8_t)~(SOE_M | SOE_X);
}

SOE_BIND(sub_8FAB0B, 0x8FAB0B, RTL) {
    SOE_AT(0xAB0B);
    DP16(r, 0x12u) = r->a;
    uint16_t y = DP16(r, 0x4Eu);
    r->y = y;
    if ((ABSI16(r, 0x3C12u, y) & 0x0020u) == 0u) {
        r->a = 0u;
        r->p |= SOE_C;
        soe_nz16(r, 0u);
        return;
    }
    SOE_AT(0xAB1A);
    companion_distance_walk(r, (uint8_t)DP16(r, 0x12u));
}

SOE_BIND(sub_8FAB1E, 0x8FAB1E, RTL) {
    companion_distance_walk(r, SOE_A8(r));
}

