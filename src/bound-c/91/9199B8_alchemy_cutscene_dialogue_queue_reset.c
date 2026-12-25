/*
 * $91:99B8 alchemy_cutscene_dialogue_queue_reset, RTS, 16-bit A, 16-bit X and Y.
 * Reset cutscene dialogue message queue from alchemy script.
 *
 * Advances effect script PC `+$14,Y` by 2 bytes and resets the cutscene dialogue queue via
 * `cutscene_dialogue_queue_reset` (`$8C:C4F6`).
 *
 * Drafted from the asm by tools/c-to-rom/draft.mts; the description is the knowledge entry's (confirmed).
 */
#include "soe.h"
#include "soe_ram.h"

SOE_BIND(alchemy_cutscene_dialogue_queue_reset, 0x9199B8, RTS)
{
    uint16_t saved_y;

    SOE_AT(0x99B8);
    r->a = (uint16_t)(ABSI16(r, 0x0014u, r->y) + 2u);
    ABSI16(r, 0x0014u, r->y) = r->a;
    saved_y = r->y;
    soe_nz16(r, r->a);
    soe_call_rtl(0x8CC4F6u, r);   /* cutscene_dialogue_queue_reset */
    r->y = saved_y;
    soe_nz16(r, r->y);
    soe_carry(r, true);
}
