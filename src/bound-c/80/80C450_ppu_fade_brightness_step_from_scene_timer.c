/*
 * $80:C450 ppu_fade_brightness_step_from_scene_timer (knowledge/routines/ppu_fade_brightness_step_from_scene_timer.md),
 * RTL, 16-bit A, X, Y.
 *
 * The flight's picture fades in over the first 31 steps of the progress $0E72 and out over the last 31, two steps a
 * level, else full brightness. A flight in one piece (state below 3) counts to $1FF; from state 3 on each leg $FF.
 * Writes the brightness shadow $0106 as a word and stops a running fade ($0B83 = 0).
 *
 * SOE_FUZZ_WRAM(0x0E70, 1)
 * SOE_FUZZ_WRAM(0x0E72, 2)
 */

/*
 * Routine Rating & Verification:
 * - Target Routine:   ppu_fade_brightness_step_from_scene_timer ($80C450) [RTL]
 * - Test Method:      G1 differential testing (trampoline + 4th MB bridge in snes9x / cpu65816)
 * - Initial ROM ASM:  24 instructions (61 bytes)
 * - Compiled C ASM:   249 instructions [Calypsi 65816 -O1 --speed]
 * - Code Expansion:   10.4x instructions vs ROM
 * - ASM Closeness:    100% state parity per call (A, X, Y, S, D, DB, P, WRAM, I/O order match ROM)
 * - Rating Hash:      c0bea3c7503df949
 * - Rating Status:    VALID (unmodified since rating)
 */
#include "soe.h"
#include "soe_ram.h"

#define BRIGHTNESS_SHADOW_ADDR JOYPAD1_TRIGGERED_ADDR   /* $0106: INIDISP's shadow; the RAM map's name is the pad's */
#define FLIGHT_TWO_LEGS  0x0003u
#define LAST_STEP_WHOLE  0x01FFu
#define LAST_STEP_LEG    0x00FFu
#define FADE_STEPS       0x001Fu
#define FULL_BRIGHTNESS  0x000Fu

/** BMI after a CMP: the sign of the difference, not an unsigned compare. */
static bool below(soe_regs r, uint16_t v, uint16_t limit)
{
    soe_cmp16(r, v, limit);
    return (r->p & SOE_N) != 0;
}

SOE_BIND(ppu_fade_brightness_step_from_scene_timer, 0x80C450, RTL)
{
    uint16_t progress, brightness;
    bool fading = true;

    SOE_AT(0xC450);
    ABS16(r, AUDIO_TARGET_VOLUME_ADDR) = 0;
    if (!below(r, ABS16(r, MODE7_FLIGHT_STATE_ADDR), FLIGHT_TWO_LEGS)) {
        SOE_AT(0xC45B);
        progress = ABS16(r, MODE7_FLIGHT_PITCH_ANGLE_ADDR) & LAST_STEP_LEG;
        if (below(r, progress, FADE_STEPS)) {
            SOE_AT(0xC480);
        } else {
            SOE_AT(0xC466);
            if (below(r, progress, LAST_STEP_LEG + 1u - 0x20u)) { SOE_AT(0xC486); fading = false; }
            else { SOE_AT(0xC46B); progress ^= LAST_STEP_LEG; }
        }
    } else {
        SOE_AT(0xC470);
        progress = ABS16(r, MODE7_FLIGHT_PITCH_ANGLE_ADDR);
        if (below(r, progress, FADE_STEPS)) {
            SOE_AT(0xC480);
        } else {
            SOE_AT(0xC478);
            if (below(r, progress, LAST_STEP_WHOLE + 1u - 0x20u)) { SOE_AT(0xC486); fading = false; }
            else { SOE_AT(0xC47D); progress ^= LAST_STEP_WHOLE; }
        }
    }

    if (fading) {
        soe_carry(r, (progress & 1) != 0);
        brightness = (uint16_t)(progress >> 1) & 0x000F;
    } else {
        brightness = FULL_BRIGHTNESS;                       /* C stays the CMP's */
    }
    ABS16(r, BRIGHTNESS_SHADOW_ADDR) = brightness;
    r->a = brightness;
    soe_nz16(r, brightness);
}
