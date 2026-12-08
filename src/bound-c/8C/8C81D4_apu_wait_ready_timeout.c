/*
 * $8C:81D4 apu_wait_ready_timeout (knowledge/routines/apu_wait_ready_timeout.md), RTS.
 *
 * SPC700 ready state polling loop with 65,536-cycle timeout recovery.
 * Polls APU port $2142 against sequence byte DP $9F.
 * Saves and clears APU communication lock $0E65 during polling, then restores it.
 * Re-synchronizes DP $9F on timeout.
 */

/*
 * Routine Rating & Verification:
 * - Target Routine:   apu_wait_ready_timeout ($8C81D4) [RTS]
 * - Test Method:      G1 differential testing (trampoline + 4th MB bridge in snes9x / cpu65816)
 * - Initial ROM ASM:  22 instructions (41 bytes)
 * - Compiled C ASM:   193 instructions [Calypsi 65816 -O1 --speed]
 * - Code Expansion:   8.8x instructions vs ROM
 * - ASM Closeness:    100% state parity per call (A, X, Y, S, D, DB, P, WRAM, I/O order match ROM)
 * - Rating Hash:      aac3f429045ff685
 * - Rating Status:    VALID (unmodified since rating)
 */
#include "soe.h"

SOE_BIND(apu_wait_ready_timeout, 0x8C81D4, RTS)
{
    SOE_AT(0x81D4);
    r->p = (uint8_t)((r->p | SOE_M) & ~SOE_X);              /* REP #$10; SEP #$20 */
    uint16_t lock = ABS16(r, 0x0E65u);
    ABS8(r, 0x0E65u) = 0x00u;

    SOE_PUSH(0x81DE, lock);                                  /* PHX */
    r->x = 0x0000u;
    uint8_t seq = DP8(r, 0x9Fu);
    soe_set_a8(r, seq);
    soe_nz8(r, seq);

    /* Up to 65536 polls of $2142 for the SPC700's echo of the sequence byte: a silent APU keeps the CPU here for
     * about 14 frames, so the recomp may hand the loop to the ROM at its head (X counts down from 0). */
    bool matched = false;
    do {
        SOE_AT_LOOP(0x81E4, r);
        uint8_t port2 = soe_io_read8(0x2142u);
        soe_cmp8(r, seq, port2);                             /* CMP $2142: the carry the routine returns with */
        if (r->p & SOE_Z) {
            SOE_AT(0x81F6);
            matched = true;
            break;
        }
        r->x = (uint16_t)(r->x - 1u);                        /* DEX */
        soe_nz16(r, r->x);
    } while (r->x != 0u);

    if (!matched) {
        SOE_AT(0x81F1);
        seq = soe_io_read8(0x2142u);
        DP8(r, 0x9Fu) = seq;
        soe_set_a8(r, seq);
    }

    r->x = lock;
    soe_nz16(r, r->x);
    ABS16(r, 0x0E65u) = lock;

    r->p &= ~(SOE_M | SOE_X);
}
