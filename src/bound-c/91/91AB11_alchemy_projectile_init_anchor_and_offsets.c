/*
 * $91:AB11 alchemy_projectile_init_anchor_and_offsets, RTS, 16-bit A, 16-bit X and Y.
 * Initialize projectile coordinates and anchor offsets from source entity.
 *
 * Initializes projectile anchor offsets relative to source entity `+$28,Y`. Copies entity position `+$1A,X` and `+$1C,X`
 * into `+$16,Y` and `+$18,Y`, sets initial elevation `+$1A,Y = 0`, parameters `+$1C,Y = $28`, `+$1E,Y = $51`, `+$22,Y =
 * 2`, and advances script PC `+$14,Y` by 2 bytes.
 *
 * Drafted from the asm by tools/c-to-rom/draft.mts; the description is the knowledge entry's (confirmed).
 */
#include "soe.h"
#include "soe_ram.h"

SOE_BIND(alchemy_projectile_init_anchor_and_offsets, 0x91AB11, RTS)
{
    SOE_AT(0xAB11);
    r->x = ABSI16(r, 0x0028u, r->y);
    ABSI16(r, 0x0016u, r->y) = ABSI16(r, 0x001Au, r->x);
    ABSI16(r, 0x0018u, r->y) = ABSI16(r, 0x001Cu, r->x);
    ABSI16(r, 0x001Au, r->y) = r->d;
    ABSI16(r, 0x001Cu, r->y) = 0x0028u;
    ABSI16(r, 0x001Eu, r->y) = 0x0051u;
    ABSI16(r, 0x0022u, r->y) = 2u;
    r->a = (uint16_t)(ABSI16(r, 0x0014u, r->y) + 2u);
    ABSI16(r, 0x0014u, r->y) = r->a;
    soe_nz16(r, r->a);
    soe_carry(r, true);
}
