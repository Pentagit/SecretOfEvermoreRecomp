/*
 * $91:98E2 alchemy_particle_slot_clear_anchor_link, RTL, 16-bit A, 16-bit X and Y.
 * Clear attached entity anchor link and particle animation state.
 *
 * Clears anchor entity flag `+$18,X = 0` for attached entity `+$4C,Y` and clears particle animation state `+$26,Y = 0`.
 *
 * Drafted from the asm by tools/c-to-rom/draft.mts; the description is the knowledge entry's (confirmed).
 */
#include "soe.h"
#include "soe_ram.h"

SOE_BIND(alchemy_particle_slot_clear_anchor_link, 0x9198E2, RTL)
{
    SOE_AT(0x98E2);
    r->x = ABSI16(r, 0x004Cu, r->y);
    ABSI16(r, 0x0018u, r->x) = 0u;
    ABSI16(r, 0x0026u, r->y) = r->d;
    r->a = r->d;
    soe_nz16(r, r->a);
}
