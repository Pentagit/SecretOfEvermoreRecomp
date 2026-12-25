/*
 * Routine: sub_8CA58A ($8C:A58A)
 * Window/stream subsystem: adds accumulator to word at $0000,Y with carry.
 */

#include "soe.h"
#include "soe_ram.h"

/* The body is a draft (tools/c-to-rom/draft.mts --replace): the hand-written one was off where the recordings do not go
 * (the recomp's bind check: registers, flags or clocks). */
SOE_BIND(sub_8CA58A, 0x8CA58A, RTL)
{
    SOE_AT(0xA58A);
    r->a = soe_adc16(r, r->a, ABSI16(r, DIRECT_PAGE_BLOCK_ADDR, r->y));
    ABSI16(r, DIRECT_PAGE_BLOCK_ADDR, r->y) = r->a;
}
