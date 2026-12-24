/*
 * $91:9D91 alchemy_effect_clear_flag_f000_targets, RTS, 16-bit A, 16-bit X and Y.
 * Clear high status flag nibble $F000 across all linked target entities.
 *
 * Traverses target entity list at `+$2E,Y`. Clears high flag nibble `$F000` in status word `+$14,X` on every target
 * entity (`AND #$0FFF`), and advances script PC `+$14,Y` by 2 bytes.
 *
 * Drafted from the asm by tools/c-to-rom/draft.mts; the description is the knowledge entry's (confirmed).
 */
#include "soe.h"
#include "soe_ram.h"

SOE_BIND(alchemy_effect_clear_flag_f000_targets, 0x919D91, RTS)
{
    uint16_t saved_y;

    SOE_AT(0x9D91);
    saved_y = r->y;
    for (;;) {
        SOE_AT_LOOP(0x9D92, r);
        r->x = ABSI16(r, 0x002Eu, r->y);
        if (r->x == 0) {
            break;
        }
        SOE_AT(0x9D97);
        r->a = ABSI16(r, 0x0014u, r->x) & 0x0FFFu;
        ABSI16(r, 0x0014u, r->x) = r->a;
        r->y += 2u;
        soe_nz16(r, r->y);
    }
    SOE_AT(0x9DA4);
    r->a = (uint16_t)(ABSI16(r, 0x0014u, saved_y) + 2u);
    ABSI16(r, 0x0014u, saved_y) = r->a;
    r->y = saved_y;
    soe_nz16(r, r->a);
    soe_carry(r, true);
}
