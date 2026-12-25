/*
 * $8F:D328 sub_8FD328, RTL, 16-bit A, 16-bit X and Y.
 * CDL subroutine.
 *
 * CDL-identified subroutine entry point in ROM at $8F:D328.
 *
 * Drafted from the asm by tools/c-to-rom/draft.mts; the description is the knowledge entry's (confirmed).
 */
#include "soe.h"
#include "soe_ram.h"

void entity_start_default_action_anim_bind(soe_regs r);   /* $90:828E */

SOE_ENTRY_DB(sub_8FD328, 0x90828E)

SOE_BIND(sub_8FD328, 0x8FD328, RTL)
{
    SOE_AT(0xD328);
    entity_start_default_action_anim_bind(soe_pass(r));
}
