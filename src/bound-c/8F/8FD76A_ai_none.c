/*
 * $8F:D76A ai_none, RTL, 16-bit A, 16-bit X and Y.
 * Behaviour $02 NONE — does nothing (back to the idle animation).
 *
 * No decision at all. These characters move and act only through room scripts and their animation scripts.
 *
 * Drafted from the asm by tools/c-to-rom/draft.mts; the description is the knowledge entry's (confirmed).
 */
#include "soe.h"
#include "soe_ram.h"

void entity_start_default_action_anim_bind(soe_regs r);   /* $90:828E */

SOE_ENTRY_DB(ai_none, 0x90828E)

SOE_BIND(ai_none, 0x8FD76A, RTL)
{
    SOE_AT(0xD76A);
    entity_start_default_action_anim_bind(soe_pass(r));
}
