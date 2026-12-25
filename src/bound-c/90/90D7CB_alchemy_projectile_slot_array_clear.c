/*
 * $90:D7CB alchemy_projectile_slot_array_clear (knowledge/routines/alchemy_projectile_slot_array_clear.md), RTL, 16-bit A, X, Y.
 *
 * Clears projectile manager active word $0F34 and the 4 projectile slot head words at $0ECA,X (X=$51, $36, $1B, $00).
 * Leaves A = X = $FFE5, N=1, Z=0, C=0.
 */

#include "soe.h"
#include "soe_ram.h"

/* The body is a draft (tools/c-to-rom/draft.mts --replace): the hand-written one was off where the recordings do not go
 * (the recomp's bind check: registers, flags or clocks). */
SOE_BIND(alchemy_projectile_slot_array_clear, 0x90D7CB, RTL)
{
    SOE_AT(0xD7CB);
    ABS16(r, PROJECTILE_ACTIVE_SLOT_INDEX_ADDR) = 0u;
    r->x = 0x0051u;
    soe_nz16(r, r->x);
    do {
        SOE_AT_LOOP(0xD7D1, r);
        ABSI16(r, PROJECTILE_ACTIVE_SLOT_0_ADDR + 2u, r->x) = 0u;
        soe_carry(r, true);
        r->a = soe_sbc16(r, r->x, 0x001Bu);
        r->x = r->a;
        soe_nz16(r, r->x);
    } while ((int16_t)r->x >= 0);
    SOE_AT(0xD7DC);
}
