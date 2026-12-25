/*
 * Routines: $8F:9E30, $8F:9E3B (companion waypoint/breadcrumb coordinate checks)
 */

#include "soe.h"

SOE_BIND(sub_8F9E3B, 0x8F9E3B, RTS) {
    SOE_AT(0x9E3B);
    soe_bit_imm(r, r->a, 0xFFF0u);
    if ((r->a & 0xFFF0u) == 0u) {
        ABSI16(r, 0x0064u, r->y) = r->a;
    } else {
        SOE_AT(0x9E43);
    }
}

SOE_ENTRY_DB(sub_8F9E30, 0x8F9E3B)

/* The body is a draft (tools/c-to-rom/draft.mts --replace): the hand-written one was off where the recordings do not go
 * (the recomp's bind check: registers, flags or clocks). */
SOE_BIND(sub_8F9E30, 0x8F9E30, RTS)
{
    SOE_AT(0x9E30);
    ABSI16(r, 0x0022u, r->y) = r->a;
    r->a = DP16(r, 0x12u);
    soe_cmp16(r, r->a, DP16(r, 0x14u));
    if ((int16_t)(r->a - DP16(r, 0x14u)) < 0) {
        sub_8F9E3B_bind(soe_pass(r));
        return;
    }
    SOE_AT(0x9E39);
    r->a = DP16(r, 0x14u);
    soe_nz16(r, r->a);
    sub_8F9E3B_bind(soe_pass(r));
}
