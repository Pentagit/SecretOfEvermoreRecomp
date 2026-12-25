/*
 * $91:A5E2 alchemy_effect_clear_vectors_and_set_stat, RTS, 16-bit A, 16-bit X and Y.
 * Clear 6 velocity words and configure target elevation and stat attribute.
 *
 * Clears 6 velocity/coordinate fields in slot record `+$16,X..+$20,X`, clears elevation attribute `+$1E,X` on target
 * entity `+$2E,Y`, records stat `$0ADB` into `+$22,Y`, and advances script PC `+$14,Y` by 2 bytes.
 *
 * Drafted from the asm by tools/c-to-rom/draft.mts; the description is the knowledge entry's (confirmed).
 */
#include "soe.h"
#include "soe_ram.h"

SOE_BIND(alchemy_effect_clear_vectors_and_set_stat, 0x91A5E2, RTS)
{
    SOE_AT(0xA5E2);
    ABSI16(r, 0x0016u, r->y) = 0u;
    ABSI16(r, 0x0018u, r->y) = 0u;
    ABSI16(r, 0x001Au, r->y) = 0u;
    ABSI16(r, 0x001Cu, r->y) = 0u;
    ABSI16(r, 0x001Eu, r->y) = 0u;
    ABSI16(r, 0x0020u, r->y) = 0u;
    r->x = ABSI16(r, 0x002Eu, r->y);
    ABSI16(r, 0x001Eu, r->x) = r->d;
    ABSI16(r, 0x0022u, r->y) = ABS16(r, CURRENT_ROOM_ID_ADDR);
    r->a = (uint16_t)(ABSI16(r, 0x0014u, r->y) + 2u);
    ABSI16(r, 0x0014u, r->y) = r->a;
    soe_nz16(r, r->a);
    soe_carry(r, true);
}
