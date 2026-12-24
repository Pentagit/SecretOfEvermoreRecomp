/*
 * $90:8115 animation_record_copy_script_pointer, RTL, 16-bit A, 16-bit X and Y.
 * Copy animation script pointer from definition record to active slot.
 *
 * Copies 16-bit animation script pointer from `+$03,Y` into current script register `+$00,Y`.
 *
 * Drafted from the asm by tools/c-to-rom/draft.mts; the description is the knowledge entry's (confirmed).
 */
#include "soe.h"
#include "soe_ram.h"

SOE_BIND(animation_record_copy_script_pointer, 0x908115, RTL)
{
    SOE_AT(0x8115);
    r->x = ABSI16(r, 0x0003u, r->y);
    DP16(r, 0x00u + r->y) = r->x;
    soe_nz16(r, r->x);
}
