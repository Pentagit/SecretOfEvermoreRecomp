/*
 * $8F:C379 entity_move_sub_velocity_f46 and $8F:C387 entity_move_add_velocity_f46 (knowledge entries of those names), RTS,
 * 16-bit A, X, Y: the tile above and the tile below. A = a tile's byte offset in the room's map; one row is $0F46 bytes.
 * Entries of a direction table, called with the offset in A.
 */

/*
 * Routine Rating & Verification:
 * - Target Routine:   entity_move_sub_velocity_f46 ($8FC379) [RTS]
 * - Test Method:      G1 differential testing (trampoline + 4th MB bridge in snes9x / cpu65816)
 * - Initial ROM ASM:  3 instructions (5 bytes)
 * - Compiled C ASM:   89 instructions [Calypsi 65816 -O1 --speed]
 * - Code Expansion:   29.7x instructions vs ROM
 * - ASM Closeness:    100% state parity per call (A, X, Y, S, D, DB, P, WRAM, I/O order match ROM)
 * - Rating Hash:      f79bd273cee6052d
 * - Rating Status:    VALID (unmodified since rating)
 */
#include "soe.h"
#include "soe_ram.h"

#define ROW_BYTES_ADDR ROOM_TILE_WIDTH_ADDR

SOE_BIND(entity_move_sub_velocity_f46, 0x8FC379, RTS)
{
    SOE_AT(0xC379);
    soe_carry(r, true);
    r->a = soe_sbc16(r, r->a, ABS16(r, ROW_BYTES_ADDR));
}

SOE_BIND(entity_move_add_velocity_f46, 0x8FC387, RTS)
{
    SOE_AT(0xC387);
    soe_carry(r, false);
    r->a = soe_adc16(r, r->a, ABS16(r, ROW_BYTES_ADDR));
}
