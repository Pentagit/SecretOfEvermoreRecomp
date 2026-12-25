/**
 * Routine: $8C:DA60 (script_op_6e_walk_to_tile_direct)
 * Bank: $8C (ROM Offset: $0CDA60)
 * Calling convention: RTS
 */

#include "soe.h"

void sub_8CDA69_bind(soe_regs r);   /* $8C:DA69 */


SOE_ENTRY_DB(script_op_6e_walk_to_tile_direct, 0x8CDA69)

/* The body is a draft (tools/c-to-rom/draft.mts --replace): the hand-written one was off where the recordings do not go
 * (the recomp's bind check: registers, flags or clocks). */
SOE_BIND(script_op_6e_walk_to_tile_direct, 0x8CDA60, RTS)
{
    SOE_AT(0xDA60);
    DP16(r, 0x12u) = 1u;
    r->a = 1u;
    soe_nz16(r, r->a);
    sub_8CDA69_bind(soe_pass(r));
}
