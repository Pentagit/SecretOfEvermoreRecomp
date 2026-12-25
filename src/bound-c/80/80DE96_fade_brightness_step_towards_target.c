/*
 * $80:DE96 fade_brightness_step_towards_target (knowledge/routines/fade_brightness_step_towards_target.md), RTS, 16-bit A,
 * X, Y.
 *
 * One step of a fade: while bit 15 of $0B83 is set, the picture's brightness (the low byte of the shadow $0106) moves by
 * one towards $0B83's low byte; on reaching it, or when it is already there, $0B83 is cleared and the fade is over.
 *
 * SOE_FUZZ_WRAM(0x0B83, 2)
 * SOE_FUZZ_WRAM(0x0106, 1)
 */

/*
 * Routine Rating & Verification:
 * - Target Routine:   fade_brightness_step_towards_target ($80DE96) [RTS]
 * - Test Method:      G1 differential testing (trampoline + 4th MB bridge in snes9x / cpu65816)
 * - Initial ROM ASM:  21 instructions (46 bytes)
 * - Compiled C ASM:   161 instructions [Calypsi 65816 -O1 --speed]
 * - Code Expansion:   7.7x instructions vs ROM
 * - ASM Closeness:    100% state parity per call (A, X, Y, S, D, DB, P, WRAM, I/O order match ROM)
 * - Rating Hash:      f532237cbf8006d1
 * - Rating Status:    VALID (unmodified since rating)
 */
#include "soe.h"
#include "soe_ram.h"

#define BRIGHTNESS_SHADOW_ADDR JOYPAD1_TRIGGERED_ADDR   /* $0106: INIDISP's shadow; the RAM map's name is the pad's */
#define FADE_RUNNING           0x8000u

SOE_BIND(fade_brightness_step_towards_target, 0x80DE96, RTS)
{
    uint8_t target;

    SOE_AT(0xDE96);
    r->a = ABS16(r, AUDIO_TARGET_VOLUME_ADDR);
    soe_nz16(r, r->a);
    if (!(r->a & FADE_RUNNING)) return;

    SOE_AT(0xDE9C);
    target = SOE_A8(r);
    soe_cmp8(r, target, ABS8(r, BRIGHTNESS_SHADOW_ADDR));
    if (!(r->p & SOE_Z)) {
        if (r->p & SOE_N) {
            SOE_AT(0xDEA8);
            ABS8(r, BRIGHTNESS_SHADOW_ADDR)--;
        } else {
            SOE_AT(0xDEB3);
            ABS8(r, BRIGHTNESS_SHADOW_ADDR)++;
        }
        soe_cmp8(r, target, ABS8(r, BRIGHTNESS_SHADOW_ADDR));
        if (!(r->p & SOE_Z)) return;
    }
    SOE_AT(0xDEBE);
    ABS16(r, AUDIO_TARGET_VOLUME_ADDR) = 0;
}
