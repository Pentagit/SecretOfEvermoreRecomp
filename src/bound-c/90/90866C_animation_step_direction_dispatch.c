/**
 * Routine: $90:866C (animation_step_direction_dispatch)
 * Bank: $90 (ROM Offset: $10866C)
 * Calling convention: RTS
 */

#include "soe.h"
#include "soe_ram.h"


SOE_ENTRY_DB(animation_step_direction_dispatch, 0x8FAD51)

/* The body is a draft (tools/c-to-rom/draft.mts --replace): the hand-written one was off where the recordings do not go
 * (the recomp's bind check: registers, flags or clocks). */
SOE_BIND(animation_step_direction_dispatch, 0x90866C, RTS)
{
    bool kept;
    bool kept_2;

    SOE_AT(0x866C);
    soe_set_a8(r, LONG8(SOE_DPPTR(r, 0x5Du)));
    if ((int8_t)SOE_A8(r) < 0) {
        SOE_AT(0x868B);
        soe_carry(r, true);
        soe_set_a8(r, soe_adc8(r, SOE_A8(r) ^ 0xFFu, ABS8(r, STEP_DITHER_COUNTER_ADDR)));
        kept = ((SOE_A8(r) >> 1) & 1u) != 0;
        soe_set_a8(r, SOE_A8(r) >> 2);
        DP16(r, 0x02u) = r->a;
        r->a = ABSI16(r, 0x0022u, r->y) ^ 8u;
        DP16(r, 0x04u) = r->a;
        soe_nz16(r, r->a);
        soe_carry(r, kept);
        r->p &= (uint8_t)~SOE_M;
        soe_call_rtl(0x8FAD51u, r);   /* entity_mover_step_direction_table */
        DP16(r, 0x5Du)++;
        soe_nz16(r, DP16(r, 0x5Du));
        soe_carry(r, false);
        r->p |= SOE_M;
        return;
    }
    SOE_AT(0x8670);
    soe_carry(r, false);
    soe_set_a8(r, soe_adc8(r, SOE_A8(r), ABS8(r, STEP_DITHER_COUNTER_ADDR)));
    kept_2 = ((SOE_A8(r) >> 1) & 1u) != 0;
    soe_set_a8(r, SOE_A8(r) >> 2);
    DP16(r, 0x02u) = r->a;
    r->a = ABSI16(r, 0x0022u, r->y);
    DP16(r, 0x04u) = r->a;
    soe_nz16(r, r->a);
    soe_carry(r, kept_2);
    r->p &= (uint8_t)~SOE_M;
    soe_call_rtl(0x8FAD51u, r);   /* entity_mover_step_direction_table */
    DP16(r, 0x5Du)++;
    r->y = DP16(r, 0x4Cu);
    soe_nz16(r, r->y);
    soe_carry(r, false);
    r->p |= SOE_M;
}
