/*
 * $91:A5BF alchemy_effect_clear_physics_fields_8_words, RTS, 16-bit A, 16-bit X and Y.
 * Clear 8 consecutive velocity and position words in effect slot.
 *
 * Clears 8 consecutive physics/velocity words `+$16,X..+$24,X` in effect slot, and advances script PC `+$14,Y` by 2
 * bytes.
 *
 * Drafted from the asm by tools/c-to-rom/draft.mts; the description is the knowledge entry's (confirmed).
 */
#include "soe.h"
#include "soe_ram.h"

SOE_BIND(alchemy_effect_clear_physics_fields_8_words, 0x91A5BF, RTS)
{
    SOE_AT(0xA5BF);
    ABSI16(r, 0x0016u, r->y) = 0u;
    ABSI16(r, 0x0018u, r->y) = 0u;
    ABSI16(r, 0x001Au, r->y) = 0u;
    ABSI16(r, 0x001Cu, r->y) = 0u;
    ABSI16(r, 0x001Eu, r->y) = 0u;
    ABSI16(r, 0x0020u, r->y) = 0u;
    ABSI16(r, 0x0022u, r->y) = 0u;
    ABSI16(r, 0x0024u, r->y) = 0u;
    r->a = (uint16_t)(ABSI16(r, 0x0014u, r->y) + 2u);
    ABSI16(r, 0x0014u, r->y) = r->a;
    r->x = r->y;
    soe_nz16(r, r->a);
    soe_carry(r, true);
}
