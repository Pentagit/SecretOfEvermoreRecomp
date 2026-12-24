/*
 * $91:99C8 alchemy_cutscene_dialogue_activate, RTS, 16-bit A, 16-bit X and Y.
 * Activate cutscene dialogue window processing from alchemy script.
 *
 * Advances effect script PC `+$14,Y` by 2 bytes and opens/activates cutscene dialogue processing via
 * `cutscene_dialogue_activate` (`$8C:C55D`).
 *
 * Drafted from the asm by tools/c-to-rom/draft.mts; the description is the knowledge entry's (confirmed).
 */
#include "soe.h"
#include "soe_ram.h"

SOE_BIND(alchemy_cutscene_dialogue_activate, 0x9199C8, RTS)
{
    uint16_t saved_y;

    SOE_AT(0x99C8);
    r->a = (uint16_t)(ABSI16(r, 0x0014u, r->y) + 2u);
    ABSI16(r, 0x0014u, r->y) = r->a;
    saved_y = r->y;
    soe_nz16(r, r->a);
    soe_call_rtl(0x8CC55Du, r);   /* cutscene_dialogue_activate */
    r->y = saved_y;
    soe_nz16(r, r->y);
    soe_carry(r, true);
}
