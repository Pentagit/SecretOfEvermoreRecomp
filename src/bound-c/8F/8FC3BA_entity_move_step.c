/*
 * $8F:C3BA entity_move_step_north, $8F:C3C9 _east, $8F:C3D8 _south and $8F:C3E7 _west (knowledge entries of those names), RTS,
 * 16-bit A, X, Y: moves the point DP $46 (x), $48 (y) by DP $12 pixels in one direction. Entries of a direction table.
 */

/*
 * Routine Rating & Verification:
 * - Target Routine:   entity_move_step_north ($8FC3BA) [RTS]
 * - Test Method:      G1 differential testing (trampoline + 4th MB bridge in snes9x / cpu65816)
 * - Initial ROM ASM:  5 instructions (8 bytes)
 * - Compiled C ASM:   12 instructions [Calypsi 65816 -O1 --speed]
 * - Code Expansion:   2.4x instructions vs ROM
 * - ASM Closeness:    100% state parity per call (A, X, Y, S, D, DB, P, WRAM, I/O order match ROM)
 * - Rating Hash:      cad95bfaf4fe68b9
 * - Rating Status:    VALID (unmodified since rating)
 */
#include "soe.h"

#define DP_DISTANCE 0x12
#define DP_X        0x46
#define DP_Y        0x48

static void towards_zero(soe_regs r, uint8_t axis)
{
    soe_carry(r, true);
    r->a = soe_sbc16(r, DP16(r, axis), DP16(r, DP_DISTANCE));
    DP16(r, axis) = r->a;
}

static void away_from_zero(soe_regs r, uint8_t axis)
{
    soe_carry(r, false);
    r->a = soe_adc16(r, DP16(r, axis), DP16(r, DP_DISTANCE));
    DP16(r, axis) = r->a;
}

SOE_BIND(entity_move_step_north, 0x8FC3BA, RTS) { SOE_AT(0xC3BA); towards_zero(r, DP_Y); }
SOE_BIND(entity_move_step_east, 0x8FC3C9, RTS)  { SOE_AT(0xC3C9); away_from_zero(r, DP_X); }
SOE_BIND(entity_move_step_south, 0x8FC3D8, RTS) { SOE_AT(0xC3D8); away_from_zero(r, DP_Y); }
SOE_BIND(entity_move_step_west, 0x8FC3E7, RTS)  { SOE_AT(0xC3E7); towards_zero(r, DP_X); }
