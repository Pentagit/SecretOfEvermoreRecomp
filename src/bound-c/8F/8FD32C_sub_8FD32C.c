/*
 * $8F:D32C sub_8FD32C, RTL, 16-bit A, 16-bit X and Y.
 * CDL subroutine.
 *
 * CDL-identified subroutine entry point in ROM at $8F:D32C.
 *
 * Drafted from the asm by tools/c-to-rom/draft.mts; the description is the knowledge entry's (confirmed).
 */
#include "soe.h"
#include "soe_ram.h"

void anim_start_record_bind(soe_regs r);   /* $90:8124 */

SOE_ENTRY_DB(sub_8FD32C, 0x908124)

SOE_BIND(sub_8FD32C, 0x8FD32C, RTL)
{
    SOE_AT(0xD32C);
    r->x = r->a;
    soe_nz16(r, r->x);
    anim_start_record_bind(soe_pass(r));
}
