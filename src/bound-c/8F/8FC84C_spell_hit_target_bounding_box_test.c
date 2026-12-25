/*
 * $8F:C84C spell_hit_target_bounding_box_test (knowledge entry of that name), RTL, 16-bit A, X, Y.
 *
 * Where the entity Y stands on the screen: DP $02 = x, DP $04 = y, its position less the camera's (DP $59, $5B), y raised by
 * its height (record + $1E, 16ths of a pixel). There is no box and no test in it. The height is taken off as
 * ((height ^ $7FFF) >> 4) - $800, which rounds the other way than a plain shift would.
 */

/*
 * Routine Rating & Verification:
 * - Target Routine:   spell_hit_target_bounding_box_test ($8FC84C) [RTL]
 * - Test Method:      G1 differential testing (trampoline + 4th MB bridge in snes9x / cpu65816)
 * - Initial ROM ASM:  18 instructions (32 bytes)
 * - Compiled C ASM:   155 instructions [Calypsi 65816 -O1 --speed]
 * - Code Expansion:   8.6x instructions vs ROM
 * - ASM Closeness:    100% state parity per call (A, X, Y, S, D, DB, P, WRAM, I/O order match ROM)
 * - Rating Hash:      fc4f02fa329da7b6
 * - Rating Status:    VALID (unmodified since rating)
 */
#include "soe.h"
#include "soe_ram.h"

#define DP_SCREEN_X 0x02
#define DP_SCREEN_Y 0x04
#define DP_CAMERA_X 0x59
#define DP_CAMERA_Y 0x5B

SOE_BIND(spell_hit_target_bounding_box_test, 0x8FC84C, RTL)
{
    uint16_t minus_height;

    SOE_AT(0xC84C);
    DP16(r, DP_SCREEN_X) = (uint16_t)(ABSI16(r, ENTITY_RECORD_POS_X_OFF, r->y) - DP16(r, DP_CAMERA_X));
    minus_height = (uint16_t)((uint16_t)((ABSI16(r, ENTITY_RECORD_HEIGHT_OFF, r->y) ^ 0x7FFF) >> 4) - 0x0800u);
    soe_carry(r, true);
    r->a = soe_sbc16(r, (uint16_t)(minus_height + ABSI16(r, ENTITY_RECORD_POS_Y_OFF, r->y)), DP16(r, DP_CAMERA_Y));
    DP16(r, DP_SCREEN_Y) = r->a;
}
