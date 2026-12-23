/*
 * $80:C40A apu_fade_volume_step_from_scene_timer (knowledge/routines/apu_fade_volume_step_from_scene_timer.md), RTL,
 * 16-bit A, X, Y.
 *
 * The flight music fades in over the first 15 steps of the progress $0E72 and out over the last 15, else full volume.
 * A flight in one piece (state below 3) counts to $1FF; from state 3 on each leg counts $FF.
 * The volume (0..15) goes to both nibbles, left and right, of Y for the sound command $28 ($8C:81FD).
 * DP $02 = the nibble while it fades.
 */

/*
 * Routine Rating & Verification:
 * - Target Routine:   apu_fade_volume_step_from_scene_timer ($80C40A) [RTL]
 * - Test Method:      G1 differential testing (trampoline + 4th MB bridge in snes9x / cpu65816)
 * - Initial ROM ASM:  30 instructions (70 bytes)
 * - Compiled C ASM:   224 instructions [Calypsi 65816 -O1 --speed]
 * - Code Expansion:   7.5x instructions vs ROM
 * - ASM Closeness:    100% state parity per call (A, X, Y, S, D, DB, P, WRAM, I/O order match ROM)
 * - Rating Hash:      abd8adc1ae9dd3a5
 * - Rating Status:    VALID (unmodified since rating)
 */
#include "soe.h"
#include "soe_ram.h"

#define DP_VOLUME        0x02
#define FLIGHT_TWO_LEGS  0x0003u    /* states from here on fly leg by leg */
#define LAST_STEP_WHOLE  0x01FFu
#define LAST_STEP_LEG    0x00FFu
#define FADE_STEPS       0x000Fu
#define FULL_VOLUME      0x00FFu
#define SOUND_VOLUME     0x0028u    /* the command: Y = left and right */

/** BMI after a CMP: the sign of the difference, not an unsigned compare. */
static bool below(soe_regs r, uint16_t v, uint16_t limit)
{
    soe_cmp16(r, v, limit);
    return (r->p & SOE_N) != 0;
}

SOE_BIND(apu_fade_volume_step_from_scene_timer, 0x80C40A, RTL)
{
    uint16_t progress, volume;
    bool fading;

    SOE_AT(0xC40A);
    if (!below(r, ABS16(r, MODE7_FLIGHT_STATE_ADDR), FLIGHT_TWO_LEGS)) {
        SOE_AT(0xC412);
        progress = ABS16(r, MODE7_FLIGHT_PITCH_ANGLE_ADDR) & LAST_STEP_LEG;
        fading = true;
        if (below(r, progress, FADE_STEPS)) {
            SOE_AT(0xC437);
        } else {
            SOE_AT(0xC41D);
            if (below(r, progress, LAST_STEP_LEG + 1u - 0x10u)) { SOE_AT(0xC444); fading = false; }
            else { SOE_AT(0xC422); progress ^= LAST_STEP_LEG; }
        }
    } else {
        SOE_AT(0xC427);
        progress = ABS16(r, MODE7_FLIGHT_PITCH_ANGLE_ADDR);
        fading = true;
        if (below(r, progress, FADE_STEPS)) {
            SOE_AT(0xC437);
        } else {
            SOE_AT(0xC42F);
            if (below(r, progress, LAST_STEP_WHOLE + 1u - 0x10u)) { SOE_AT(0xC444); fading = false; }
            else { SOE_AT(0xC434); progress ^= LAST_STEP_WHOLE; }
        }
    }

    if (fading) {
        volume = progress & 0x000F;
        DP16(r, DP_VOLUME) = volume;
        volume = (uint16_t)(volume << 4) | volume;
        soe_carry(r, false);                                /* the last ASL */
    } else {
        volume = FULL_VOLUME;                               /* C stays the CMP's */
    }
    r->y = volume;
    r->a = SOUND_VOLUME;
    soe_nz16(r, r->a);
    soe_call_rtl(0x8C81FDu, r);                             /* apu_command_handshake: sends A and Y to the sound CPU */
}
