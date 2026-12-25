/*
 * $80:BE09 ppu_reset_bg3_scroll_and_shadows (knowledge entry of that name), RTS, 16-bit A, X, Y.
 *
 * Before a Mode 7 flight: BG3's scroll to 0, in the PPU (each register takes its two bytes in turn) and in the shadows, the
 * horizon picture's scroll to 0 and the sky's row to 15, which is level (0 and 30 tilt it most).
 */

/*
 * Routine Rating & Verification:
 * - Target Routine:   ppu_reset_bg3_scroll_and_shadows ($80BE09) [RTS]
 * - Test Method:      G1 differential testing (trampoline + 4th MB bridge in snes9x / cpu65816)
 * - Initial ROM ASM:  15 instructions (39 bytes)
 * - Compiled C ASM:   104 instructions [Calypsi 65816 -O1 --speed]
 * - Code Expansion:   6.9x instructions vs ROM
 * - ASM Closeness:    100% state parity per call (A, X, Y, S, D, DB, P, WRAM, I/O order match ROM)
 * - Rating Hash:      55a4ef3cbcf6e961
 * - Rating Status:    VALID (unmodified since rating)
 */
#include "soe.h"
#include "soe_ram.h"

#define REG_BG3HOFS 0x002111u
#define REG_BG3VOFS 0x002112u
#define LEVEL_ROW   0x000Fu

SOE_BIND(ppu_reset_bg3_scroll_and_shadows, 0x80BE09, RTS)
{
    SOE_AT(0xBE09);
    soe_io_write8(REG_BG3VOFS, 0);
    soe_io_write8(REG_BG3VOFS, 0);
    soe_io_write8(REG_BG3HOFS, 0);
    soe_io_write8(REG_BG3HOFS, 0);
    ABS16(r, PPU_SHADOW_BG3VOFS_ADDR) = 0;
    ABS16(r, PPU_SHADOW_BG3HOFS_ADDR) = 0;
    ABS16(r, MODE7_PARAM_M7A_OR_SCROLL_X_ADDR) = 0;
    ABS16(r, MODE7_PARAM_M7B_OR_SCROLL_Y_ADDR) = 0;
    ABS16(r, MODE7_AIRCRAFT_YAW_HEADING_ADDR) = LEVEL_ROW;
    r->a = LEVEL_ROW;
    r->p &= (uint8_t)~(SOE_M | SOE_X);
    soe_nz16(r, LEVEL_ROW);
}
