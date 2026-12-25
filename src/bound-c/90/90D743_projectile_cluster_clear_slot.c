/*
 * $90:D743 projectile_cluster_clear_slot (knowledge entry of that name), RTS, 16-bit A, X, Y.
 *
 * Frees the projectile group Y: its word in $0ECA becomes 0. X = Y, C = 0.
 */

/*
 * Routine Rating & Verification:
 * - Target Routine:   projectile_cluster_clear_slot ($90D743) [RTS]
 * - Test Method:      G1 differential testing (trampoline + 4th MB bridge in snes9x / cpu65816)
 * - Initial ROM ASM:  4 instructions (6 bytes)
 * - Compiled C ASM:   55 instructions [Calypsi 65816 -O1 --speed]
 * - Code Expansion:   13.8x instructions vs ROM
 * - ASM Closeness:    100% state parity per call (A, X, Y, S, D, DB, P, WRAM, I/O order match ROM)
 * - Rating Hash:      8d44f2b151f795ae
 * - Rating Status:    VALID (unmodified since rating)
 */
#include "soe.h"
#include "soe_ram.h"

#define GROUPS (PROJECTILE_ACTIVE_SLOT_0_ADDR + 2u)

SOE_BIND(projectile_cluster_clear_slot, 0x90D743, RTS)
{
    SOE_AT(0xD743);
    r->x = r->y;
    soe_nz16(r, r->x);
    ABSI16(r, GROUPS, r->x) = 0;
    soe_carry(r, false);
}
