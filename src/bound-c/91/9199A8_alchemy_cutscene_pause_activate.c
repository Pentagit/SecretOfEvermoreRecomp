/*
 * $91:99A8 alchemy_cutscene_pause_activate, RTS, 16-bit A, 16-bit X and Y.
 * Activate cutscene pause state from alchemy effect script.
 *
 * Advances effect script PC `+$14,Y` by 2 bytes and activates cutscene pause mode via `cutscene_pause_activate`
 * (`$8C:C543`).
 *
 * Drafted from the asm by tools/c-to-rom/draft.mts; the description is the knowledge entry's (confirmed).
 */
#include "soe.h"
#include "soe_ram.h"

void cutscene_pause_activate_bind(soe_regs r);   /* $8C:C543 */

SOE_BIND(alchemy_cutscene_pause_activate, 0x9199A8, RTS)
{
    uint16_t saved_y;

    SOE_AT(0x99A8);
    r->a = (uint16_t)(ABSI16(r, 0x0014u, r->y) + 2u);
    ABSI16(r, 0x0014u, r->y) = r->a;
    saved_y = r->y;
    soe_nz16(r, r->a);
    cutscene_pause_activate_bind(soe_pass(r));
    r->y = saved_y;
    soe_nz16(r, r->y);
    soe_carry(r, true);
}
