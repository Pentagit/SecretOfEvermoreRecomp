/*
 * $91:ACBD entity_status_collect_active_proc_bitmask (knowledge entry of that name), RTS, 16-bit A, X, Y.
 *
 * One of an entity's status slots (6 bytes each, from Y + $46 on; $FFFF = empty): adds the bits its status stands for (table
 * $91:AE35, bit 15 of the status left out) to DP $16 and moves Y to the next slot.
 */

#include "soe.h"

#define DP_BITS       0x16
#define SLOT_STATUS   0x46u
#define SLOT_BYTES    0x0006u
#define EMPTY         0xFFFFu
#define STATUS_BITS   0x91AE35u

/* The body is a draft (tools/c-to-rom/draft.mts --replace): the hand-written one was off where the recordings do not go
 * (the recomp's bind check: registers, flags or clocks). */
SOE_BIND(entity_status_collect_active_proc_bitmask, 0x91ACBD, RTS)
{
    SOE_AT(0xACBD);
    r->a = ABSI16(r, 0x0046u, r->y);
    if (r->a == 0xFFFFu) {
        SOE_AT(0xACD1);
        soe_carry(r, false);
        r->a = soe_adc16(r, r->y, 6u);
        r->y = r->a;
        soe_nz16(r, r->y);
        return;
    }
    SOE_AT(0xACC5);
    r->x = r->a & 0x7FFFu;
    SOE_LOAD(0xACC8, r->x);
    DP16(r, 0x16u) = ROM16(0x91AE35u + r->x) | DP16(r, 0x16u);
    SOE_AT(0xACD1);
    soe_carry(r, false);
    r->a = soe_adc16(r, r->y, 6u);
    r->y = r->a;
    soe_nz16(r, r->y);
}
