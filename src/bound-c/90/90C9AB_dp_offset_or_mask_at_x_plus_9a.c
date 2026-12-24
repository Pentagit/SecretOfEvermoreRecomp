/*
 * $90:C9AB dp_offset_or_mask_at_x_plus_9a, RTL, 16-bit A, 16-bit X and Y.
 * Direct page bitmask OR applicator at X + $9A.
 *
 * Performs an atomic bitwise OR of accumulator `A` into direct page memory location `X + $9A`.
 *
 * Drafted from the asm by tools/c-to-rom/draft.mts; the description is the knowledge entry's (confirmed).
 */
#include "soe.h"
#include "soe_ram.h"

SOE_BIND(dp_offset_or_mask_at_x_plus_9a, 0x90C9AB, RTL)
{
    SOE_AT(0xC9AB);
    r->a |= ABSI16(r, 0x009Au, r->x);
    ABSI16(r, 0x009Au, r->x) = r->a;
    soe_nz16(r, r->a);
}
