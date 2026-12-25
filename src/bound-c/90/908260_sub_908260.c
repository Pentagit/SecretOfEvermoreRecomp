/**
 * Routine: $90:8260 (sub_908260)
 * Bank: $90 (ROM Offset: $108260)
 * Calling convention: RTL
 */

#include "soe.h"
#include "soe_dp.h"

void anim_start_record_bind(soe_regs r);

/**
 * If parent entity ($4C) has zero movement state (+0x64 low byte), substitutes
 * fallback animation ID from A for X before tail-jumping into $90:8124.
 */
SOE_ENTRY_DB(sub_908260, 0x908124)

/* The body is a draft (tools/c-to-rom/draft.mts --replace): the hand-written one was off where the recordings do not go
 * (the recomp's bind check: registers, flags or clocks). */
SOE_BIND(sub_908260, 0x908260, RTL)
{
    SOE_AT(0x8260);
    DP16(r, 0x12u) = r->a;
    r->y = DP16(r, 0x4Cu);
    r->a = ABSI16(r, 0x0064u, r->y) & 0x00FFu;
    soe_nz16(r, r->a);
    if (r->a != 0) {
        SOE_AT(0x826E);
        anim_start_record_bind(soe_pass(r));
        return;
    }
    SOE_AT(0x826C);
    r->x = DP16(r, 0x12u);
    soe_nz16(r, r->x);
    SOE_AT(0x826E);
    anim_start_record_bind(soe_pass(r));
}
