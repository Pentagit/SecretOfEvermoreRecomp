/*
 * $91:ACBD entity_status_collect_active_proc_bitmask (knowledge entry of that name), RTS, 16-bit A, X, Y.
 *
 * One of an entity's status slots (6 bytes each, from Y + $46 on; $FFFF = empty): adds the bits its status stands for (table
 * $91:AE35, bit 15 of the status left out) to DP $16 and moves Y to the next slot.
 */

/*
 * Routine Rating & Verification:
 * - Target Routine:   entity_status_collect_active_proc_bitmask ($91ACBD) [RTS]
 * - Test Method:      G1 differential testing (trampoline + 4th MB bridge in snes9x / cpu65816)
 * - Initial ROM ASM:  13 instructions (27 bytes)
 * - Compiled C ASM:   96 instructions [Calypsi 65816 -O1 --speed]
 * - Code Expansion:   7.4x instructions vs ROM
 * - ASM Closeness:    100% state parity per call (A, X, Y, S, D, DB, P, WRAM, I/O order match ROM)
 * - Rating Hash:      32e15db539aeda7a
 * - Rating Status:    VALID (unmodified since rating)
 */
#include "soe.h"

#define DP_BITS       0x16
#define SLOT_STATUS   0x46u
#define SLOT_BYTES    0x0006u
#define EMPTY         0xFFFFu
#define STATUS_BITS   0x91AE35u

SOE_BIND(entity_status_collect_active_proc_bitmask, 0x91ACBD, RTS)
{
    uint16_t status;

    SOE_AT(0xACBD);
    status = ABSI16(r, SLOT_STATUS, r->y);
    if (status != EMPTY) {
        SOE_AT(0xACC5);
        r->x = status & 0x7FFF;
        DP16(r, DP_BITS) |= ROM16(STATUS_BITS + r->x);
    } else {
        SOE_AT(0xACD1);
    }
    soe_carry(r, false);
    r->a = soe_adc16(r, r->y, SLOT_BYTES);
    r->y = r->a;
    soe_nz16(r, r->y);
}
