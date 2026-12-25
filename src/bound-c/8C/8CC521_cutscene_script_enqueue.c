/*
 * $8C:C521 cutscene_script_enqueue (knowledge entry of that name), RTL, 16-bit A, X, Y.
 *
 * Puts the 24-bit pointer DP $22 at the end of the ring of nine dialogue scripts ($0DFB, 3 bytes each) and moves the end
 * ($0B31, a byte offset) on; from the last place it goes back to 0.
 */

/*
 * Routine Rating & Verification:
 * - Target Routine:   cutscene_script_enqueue ($8CC521) [RTL]
 * - Test Method:      G1 differential testing (trampoline + 4th MB bridge in snes9x / cpu65816)
 * - Initial ROM ASM:  18 instructions (34 bytes)
 * - Compiled C ASM:   191 instructions [Calypsi 65816 -O1 --speed]
 * - Code Expansion:   10.6x instructions vs ROM
 * - ASM Closeness:    100% state parity per call (A, X, Y, S, D, DB, P, WRAM, I/O order match ROM)
 * - Rating Hash:      44ce84c79e124742
 * - Rating Status:    VALID (unmodified since rating)
 */
#include "soe.h"
#include "soe_ram.h"

#define DP_SCRIPT    0x22           /* 24-bit */
#define LAST_PLACE   0x0018u
#define ENTRY_BYTES  0x0003u

SOE_BIND(cutscene_script_enqueue, 0x8CC521, RTL)
{
    uint8_t caller_db = r->db;

    SOE_AT(0xC521);
    r->db = 0x8C;                                           /* PHB; PHK; PLB: the low WRAM is the same there */
    r->x = ABS16(r, DIALOGUE_LINE_IDX_ADDR);
    if (r->x == LAST_PLACE) {
        SOE_AT(0xC52D);
        soe_carry(r, true);                                 /* CMP */
        r->a = r->d;                                        /* TDC: 0 */
    } else {
        SOE_AT(0xC530);
        soe_carry(r, false);
        r->a = soe_adc16(r, r->x, ENTRY_BYTES);
    }
    ABS16(r, DIALOGUE_LINE_IDX_ADDR) = r->a;
    ABSI16(r, DIALOGUE_QUEUE_ADDR, r->x) = DP16(r, DP_SCRIPT);
    r->a = DP16(r, DP_SCRIPT + 1);
    ABSI16(r, DIALOGUE_QUEUE_ADDR + 1u, r->x) = r->a;
    r->db = caller_db;
    soe_nz8(r, caller_db);                                  /* PLB */
}
