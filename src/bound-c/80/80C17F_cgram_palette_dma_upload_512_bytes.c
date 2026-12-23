/*
 * $80:C17F cgram_palette_dma_upload_512_bytes (knowledge entry of that name), RTS, 16-bit A, X, Y.
 *
 * Sends a whole palette, 256 colours, from the pointer DP $26 to the start of the PPU's colour memory.
 */

/*
 * Routine Rating & Verification:
 * - Target Routine:   cgram_palette_dma_upload_512_bytes ($80C17F) [RTS]
 * - Test Method:      G1 differential testing (trampoline + 4th MB bridge in snes9x / cpu65816)
 * - Initial ROM ASM:  8 instructions (19 bytes)
 * - Compiled C ASM:   39 instructions [Calypsi 65816 -O1 --speed]
 * - Code Expansion:   4.9x instructions vs ROM
 * - ASM Closeness:    100% state parity per call (A, X, Y, S, D, DB, P, WRAM, I/O order match ROM)
 * - Rating Hash:      6285c24889f63961
 * - Rating Status:    VALID (unmodified since rating)
 */
#include "soe.h"

#define DP_FIRST_COLOUR 0x2E
#define PALETTE_BYTES   0x0200u

void cgram_palette_dma_enqueue_or_immediate_bind(soe_regs r);   /* $80:85FA: X bytes to colour DP $2E, now or at the NMI */

SOE_BIND(cgram_palette_dma_upload_512_bytes, 0x80C17F, RTS)
{
    SOE_AT(0xC17F);
    DP16(r, DP_FIRST_COLOUR) = 0;
    r->x = PALETTE_BYTES;
    r->p &= (uint8_t)~(SOE_M | SOE_X);
    soe_nz16(r, PALETTE_BYTES);
    cgram_palette_dma_enqueue_or_immediate_bind(r);
}
