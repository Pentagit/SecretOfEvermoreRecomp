/*
 * Routine: sub_8DB481 ($8D:B481)
 * Math/Decoder subsystem: decodes polynomial bit stream from $0000,X for Y iterations.
 */

/*
 * Routine Rating & Verification:
 * - Target Routine:   sub_8DB481 ($8DB481) [RTL]
 * - Test Method:      G1 differential testing (trampoline + 4th MB bridge in snes9x / cpu65816)
 * - Initial ROM ASM:  10 instructions (17 bytes)
 * - Compiled C ASM:   131 instructions [Calypsi 65816 -O1 --speed]
 * - Code Expansion:   13.1x instructions vs ROM
 * - ASM Closeness:    100% state parity per call (A, X, Y, S, D, DB, P, WRAM, I/O order match ROM)
 * - Rating Hash:      cac7e881d525c59e
 * - Rating Status:    VALID (unmodified since rating)
 */
#include "soe.h"

/* ADC $0000,x over X .. X + Y - 1 under the caller's DB: the low WRAM mirror (a system bank, below $2000) or the save RAM
 * ($20-$3F/$A0-$BF:$6000-$7FFF, where the save slots are read under DB $30). */
static inline bool checksum_span_safe(soe_regs r) {
    const uint32_t end = (uint32_t)r->x + r->y;
    if (r->y == 0u || (r->db & 0x40u)) return false;
    if (end <= 0x2000u) return true;
    return (r->db & 0x60u) == 0x20u && r->x >= 0x6000u && end <= 0x8000u;
}

SOE_DB_GATE(sub_8DB481) { return checksum_span_safe(r); }

SOE_BIND(sub_8DB481, 0x8DB481, RTL)
{
    for (;;) {
        SOE_AT_LOOP(0xB481, r);                                  /* a save slot is 815 bytes: the ROM may take the rest */
        r->y = (uint16_t)(r->y - 1u);                            /* DEY */
        soe_nz16(r, r->y);
        if (r->y == 0u) break;                                   /* BEQ $B48F */
        r->x = (uint16_t)(r->x + 1u);                            /* INX */
        soe_nz16(r, r->x);
        r->p &= (uint8_t)~SOE_M;                                 /* REP #$20; ASL A; SEP #$20 */
        soe_carry(r, (r->a & 0x8000u) != 0u);
        r->a = (uint16_t)(r->a << 1);
        soe_nz16(r, r->a);
        r->p |= SOE_M;
        soe_set_a8(r, soe_adc8(r, (uint8_t)r->a, ABSI8(r, 0x0000, r->x)));
    }
    SOE_AT(0xB48F);
    r->p &= (uint8_t)~SOE_M;                                     /* REP #$20 */
}
