/*
 * $90:8BB5 animation_script_unconditional_branch, RTS, 8-bit A, 16-bit X and Y.
 * Execute unconditional 16-bit script address branch.
 *
 * Unconditional 16-bit script branch. Reads 16-bit target address from `[<$5D]` directly into script PC `<$5D>`.
 *
 * Drafted from the asm by tools/c-to-rom/draft.mts; the description is the knowledge entry's (confirmed).
 */
#include "soe.h"
#include "soe_ram.h"

SOE_BIND(animation_script_unconditional_branch, 0x908BB5, RTS)
{
    SOE_AT(0x8BB5);
    r->a = LONG16(SOE_DPPTR(r, 0x5Du));
    SOE_AT(0x8BB9);
    DP16(r, 0x5Du) = r->a;
    soe_nz16(r, r->a);
}
