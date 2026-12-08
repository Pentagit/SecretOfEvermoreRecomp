/*
 * $8E:AD67 sub_8EAD67 (knowledge/routines/sub_8EAD67.md), RTL.
 *
 * Ring menu exit restoration and window closure routine:
 * - Clears submenu state $034B.
 * - Restores stack pointer from $0B1F and pulls previous Y.
 * - Tests and clears bit 15 of $05A9; if set, saves Y to $7E:0090,X (X = $05A7).
 * - Sets DP $02 = $0010, DP $04 = $00E0 and calls $90:D020 and $90:CC69.
 * - Clears camera follow latch $143A.
 * - Closes window $034D via $8C:ADE5.
 * - Tests and clears bit 0 of $05AB; if set, closes window $03DD via $8C:ADE5.
 * - Clears bit 14 of $0F84.
 * - Clears $0BFB, $0BFD, $95, and $05AB.
 *
 * G1-UNTESTABLE: no entry state (the no-input reference never closes a ring menu)
 * Proven in the recomp instead: 19 C runs on a recorded alchemy replay stay identical to MesenCE
 * (SecretOfEvermoreRecomp docs/progress-internal.md, 2026-12-08).
 */

/*
 * Routine Rating & Verification:
 * - Target Routine:   sub_8EAD67 ($8EAD67) [RTL]
 * - Test Method:      none: G1 cannot run it (no entry state (the no-input reference never closes a ring menu))
 * - Initial ROM ASM:  31 instructions (85 bytes)
 * - Compiled C ASM:   183 instructions [Calypsi 65816 -O1 --speed]
 * - Code Expansion:   5.9x instructions vs ROM
 * - ASM Closeness:    unverified (prove it in a replay)
 * - Rating Hash:      4301ff8c26cb8b85
 * - Rating Status:    VALID (unmodified since rating)
 */
#include "soe.h"
#include "soe_ram.h"

SOE_BIND(sub_8EAD67, 0x8EAD67, RTL)
{
    SOE_AT(0xAD67);
    RAM16(0x034B) = 0;

    /* LDA $0B1F; TCS; PLY: back onto the stack saved when the ring menu opened, Y pulled from it; the RTL below
     * returns to the menu's caller */
    r->a = RAM16(0x0B1F);
    soe_tcs(0x8EAD6D, r);
    r->y = RAM16((uint16_t)(r->a + 1));

    r->a = 0x8000u;
    if (RAM16(0x05A9) & 0x8000u) {
        RAM16(0x05A9) &= ~0x8000u;
        r->x = RAM16(0x05A7);
        r->a = r->y;
        LONG16(0x7E0090UL + r->x) = r->a;
    } else {
        SOE_AT(0xAD7F);
    }

    DP16(r, 0x02) = 0x0010u;
    r->a = 0x00E0u;
    DP16(r, 0x04) = r->a;
    soe_call_rtl(0x90D020, r);
    soe_call_rtl(0x90CC69, r);

    RAM16(0x143A) = 0;

    r->y = 0x034Du;
    soe_call_rtl(0x8CADE5, r);

    r->a = 0x0001u;
    if (RAM16(0x05AB) & 0x0001u) {
        RAM16(0x05AB) &= ~0x0001u;
        r->y = 0x03DDu;
        soe_call_rtl(0x8CADE5, r);
    } else {
        SOE_AT(0xADAA);
    }

    /* LDA #$4000; TRB $0F84: A stays $4000, Z from the bit before it was cleared */
    const bool was_set = (RAM16(0x0F84) & 0x4000u) != 0;
    RAM16(0x0F84) &= ~0x4000u;
    RAM16(0x0BFB) = 0;
    RAM16(0x0BFD) = 0;
    DP16(r, 0x95) = 0;
    RAM16(0x05AB) = 0;

    r->a = 0x4000u;
    soe_nz16(r, r->a);
    if (!was_set) r->p |= SOE_Z;
}
