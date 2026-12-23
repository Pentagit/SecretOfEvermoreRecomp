/*
 * $90:CE78 palette_cache_bind_slot_6 (knowledge entry of that name), RTL, 16-bit A, X, Y.
 *
 * Makes sprite palette slot 6 hold palette A, loading it unless it is there already ($127E), and returns A = 6, the slot.
 */

/*
 * Routine Rating & Verification:
 * - Target Routine:   palette_cache_bind_slot_6 ($90CE78) [RTL]
 * - Test Method:      G1 differential testing (trampoline + 4th MB bridge in snes9x / cpu65816)
 * - Initial ROM ASM:  12 instructions (26 bytes)
 * - Compiled C ASM:   131 instructions [Calypsi 65816 -O1 --speed]
 * - Code Expansion:   10.9x instructions vs ROM
 * - ASM Closeness:    100% state parity per call (A, X, Y, S, D, DB, P, WRAM, I/O order match ROM)
 * - Rating Hash:      e1a3658fe012e3fa
 * - Rating Status:    VALID (unmodified since rating)
 */
#include "soe.h"
#include "soe_ram.h"

#define SLOT              0x0006u
#define PALETTE_IN_SLOT_6 0x127Eu   /* the palette loaded there */

SOE_BIND(palette_cache_bind_slot_6, 0x90CE78, RTL)
{
    uint8_t caller_db = r->db;

    SOE_AT(0xCE78);
    r->db = 0x7E;                                           /* PHB; PEA $7E7E; PLB; PLB */
    soe_cmp16(r, r->a, RAM16(PALETTE_IN_SLOT_6));
    if (r->p & SOE_Z) {
        SOE_AT(0xCE8D);
    } else {
        SOE_AT(0xCE83);
        r->x = SLOT;
        soe_nz16(r, SLOT);
        RAM16(PALETTE_IN_SLOT_6) = r->a;
        soe_call_rtl(0x90CF3Au, r);                         /* load_sprite_palette */
    }
    r->a = SLOT;
    r->db = caller_db;
    soe_nz8(r, caller_db);                                  /* PLB */
}
