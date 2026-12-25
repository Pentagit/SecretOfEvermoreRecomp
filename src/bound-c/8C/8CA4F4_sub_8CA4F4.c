/*
 * Routine: sub_8CA4F4 ($8C:A4F4)
 * Dialogue/Window subsystem: clears bit $0040 in word at $0012,Y.
 */

#include "soe.h"

/* The body is a draft (tools/c-to-rom/draft.mts --replace): the hand-written one was off where the recordings do not go
 * (the recomp's bind check: registers, flags or clocks). */
SOE_BIND(sub_8CA4F4, 0x8CA4F4, RTL)
{
    SOE_AT(0xA4F4);
    r->a = ABSI16(r, 0x0012u, r->y) & 0xFFBFu;
    ABSI16(r, 0x0012u, r->y) = r->a;
    soe_nz16(r, r->a);
}
