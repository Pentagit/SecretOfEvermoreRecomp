/*
 * $80:D763 hide_window_frame_sprites (knowledge/routines/hide_window_frame_sprites.md), RTS, 16-bit A, X, Y.
 *
 * Takes the frame of the flight's window off the screen: two sprites of the OAM buffer go to y = 224 (below the picture),
 * and four bytes of the high table give the window's sprites their size and ninth x bit.
 */

/*
 * Routine Rating & Verification:
 * - Target Routine:   hide_window_frame_sprites ($80D763) [RTS]
 * - Test Method:      G1 differential testing (trampoline + 4th MB bridge in snes9x / cpu65816)
 * - Initial ROM ASM:  15 instructions (35 bytes)
 * - Compiled C ASM:   49 instructions [Calypsi 65816 -O1 --speed]
 * - Code Expansion:   3.3x instructions vs ROM
 * - ASM Closeness:    100% state parity per call (A, X, Y, S, D, DB, P, WRAM, I/O order match ROM)
 * - Rating Hash:      74383f0de57299c3
 * - Rating Status:    VALID (unmodified since rating)
 */
#include "soe.h"

#define FRAME_SPRITE_A  0xAC92u     /* $7E: OAM buffer, x and y of a sprite */
#define FRAME_SPRITE_B  0xAC96u
#define FRAME_HIGH_BITS 0xADE9u     /* $7E: OAM buffer, high table */
#define OFF_SCREEN      0xE000u     /* y = 224, x = 0 */

SOE_BIND(hide_window_frame_sprites, 0x80D763, RTS)
{
    SOE_AT(0xD763);
    RAM16(FRAME_HIGH_BITS) = 0xFFEAu;
    RAM16(FRAME_HIGH_BITS + 2u) = 0xAAFFu;
    RAM16(FRAME_SPRITE_A) = OFF_SCREEN;
    RAM16(FRAME_SPRITE_B) = OFF_SCREEN;
    r->a = OFF_SCREEN;
    r->y = FRAME_SPRITE_A;
    soe_nz8(r, r->db);                                      /* PLB: the caller's DB */
}
