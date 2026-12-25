/*
 * $91:C636 alchemy_effect_copy_target_palette_to_slot, RTS, 16-bit A, 16-bit X and Y.
 * Copy palette index from target entity into effect slot field.
 *
 * Copies palette index `+$0C,X` from target entity `+$2E,Y` into effect slot palette field `+$0C,Y`, and advances script
 * PC `+$14,Y` by 2 bytes.
 *
 * Drafted from the asm by tools/c-to-rom/draft.mts; the description is the knowledge entry's (confirmed).
 */
#include "soe.h"
#include "soe_ram.h"

SOE_BIND(alchemy_effect_copy_target_palette_to_slot, 0x91C636, RTS)
{
    SOE_AT(0xC636);
    r->x = ABSI16(r, 0x002Eu, r->y);
    ABSI16(r, 0x000Cu, r->y) = ABSI16(r, 0x000Cu, r->x);
    r->a = ABSI16(r, 0x0014u, r->y);
    r->x = r->a;
    r->a += 2u;
    ABSI16(r, 0x0014u, r->y) = r->a;
    soe_nz16(r, r->a);
    soe_carry(r, true);
}
