/*
 * $8F:D331 sub_8FD331, RTL, 16-bit A, 16-bit X and Y.
 * CDL subroutine.
 *
 * CDL-identified subroutine entry point in ROM at $8F:D331.
 *
 * Drafted from the asm by tools/c-to-rom/draft.mts; the description is the knowledge entry's (confirmed).
 */
#include "soe.h"
#include "soe_ram.h"

void entity_set_flag_0040_bind(soe_regs r);   /* $90:811B */
void entity_start_default_action_anim_bind(soe_regs r);   /* $90:828E */

SOE_ENTRY_DB(sub_8FD331, 0x90811B, 0x90828E)

SOE_BIND(sub_8FD331, 0x8FD331, RTL)
{
    SOE_AT(0xD331);
    ABSI16(r, 0x0078u, r->y) = 7u;
    r->a = LONG16(0x8E003Au + r->x);
    soe_nz16(r, r->a);
    if (r->a == 0) {
        SOE_AT(0xD328);
        entity_start_default_action_anim_bind(soe_pass(r));
        return;
    }
    SOE_AT(0xD33D);
    r->x = r->a;
    soe_nz16(r, r->x);
    entity_set_flag_0040_bind(soe_pass(r));
}
