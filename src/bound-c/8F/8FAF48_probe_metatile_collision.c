/*
 * $8F:AF48 — probe_metatile_collision (RTL)
 */

/*
 * Routine Rating & Verification:
 * - Target Routine:   probe_metatile_collision ($8FAF48) [RTL]
 * - Test Method:      G1 differential testing (trampoline + 4th MB bridge in snes9x / cpu65816)
 * - Initial ROM ASM:  41 instructions (102 bytes)
 * - Compiled C ASM:   340 instructions [Calypsi 65816 -O1 --speed]
 * - Code Expansion:   8.3x instructions vs ROM
 * - ASM Closeness:    100% state parity per call (A, X, Y, S, D, DB, P, WRAM, I/O order match ROM)
 * - Rating Hash:      267c5e0ce8b4527e
 * - Rating Status:    VALID (unmodified since rating)
 */
#include "soe.h"

SOE_BIND(probe_metatile_collision, 0x8FAF48, RTL);
void probe_metatile_collision_bind(soe_regs r)
{
    SOE_AT(0xAF48);
    DP16(r, 0x44) = RAM16(r->y + 0x0018u);
    uint16_t flags = RAM16(r->y + 0x0010u);
    r->a = flags;

    if ((flags & 0x0800u) != 0) {
        SOE_AT(0xAF67);
        r->x = DP16(r, 0x46);
        r->y = DP16(r, 0x48);
        soe_call_rtl(0x909815u, r);
        soe_call_rtl(0x8FA914u, r);
        r->y = DP16(r, 0x4C);
        soe_nz16(r, r->y);
        r->p |= SOE_C;
        return;
    }

    if ((flags & 0x0480u) == 0) {
        SOE_AT(0xAF8E);
        r->x = DP16(r, 0x46);
        r->y = DP16(r, 0x48);
        soe_call_rtl(0x909815u, r);
        soe_call_rtl(0x8FA946u, r);
        if ((r->p & SOE_C) != 0) {
            soe_call_rtl(0x909561u, r);
            if ((r->p & SOE_C) != 0) {
                soe_call_rtl(0x8FB46Du, r);
                if ((r->p & SOE_C) == 0) {
                    SOE_AT(0xAFAB);
                }
            } else {
                SOE_AT(0xAFAB);
            }
        } else {
            SOE_AT(0xAFAB);
        }
        r->y = DP16(r, 0x4C);
        soe_nz16(r, r->y);
        return;
    }

    if ((flags & 0x0400u) == 0) {
        SOE_AT(0xAF77);
        r->x = DP16(r, 0x46);
        r->y = DP16(r, 0x48);
        soe_call_rtl(0x909815u, r);
        soe_call_rtl(0x8FA946u, r);
        if ((r->p & SOE_C) != 0) {
            soe_call_rtl(0x909561u, r);
            if ((r->p & SOE_C) == 0) {
                SOE_AT(0xAFAB);
            }
        } else {
            SOE_AT(0xAFAB);
        }
        r->y = DP16(r, 0x4C);
        soe_nz16(r, r->y);
        return;
    }

    soe_call_rtl(0x909545u, r);
    if ((r->p & SOE_C) != 0) {
        r->x = DP16(r, 0x46);
        r->y = DP16(r, 0x48);
        soe_call_rtl(0x909815u, r);
        soe_call_rtl(0x8FA914u, r);
        r->y = DP16(r, 0x4C);
        soe_nz16(r, r->y);
        r->p |= SOE_C;
        return;
    }

    SOE_AT(0xAFAB);
    r->y = DP16(r, 0x4C);
    soe_nz16(r, r->y);
}
