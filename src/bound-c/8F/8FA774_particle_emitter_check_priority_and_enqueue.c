/*
 * $8F:A774 particle_emitter_check_priority_and_enqueue (knowledge/routines/particle_emitter_check_priority_and_enqueue.md),
 * RTL, 16-bit A, X, Y.
 *
 * Updates a companion follow record's target waypoint anchor (+$3C01,x) when bit 15 of +$3C10,x is set
 * or the new value Y is <= the stored anchor, then tail-jumps into companion_breadcrumb_advance_step ($8F:9967).
 * If Y > anchor and bit 15 is clear, returns early with CMP flags preserved.
 */
#include "soe.h"
#include "soe_dp.h"
#include "soe_ram.h"

void companion_breadcrumb_advance_step_bind(soe_regs r);

#define COMP_FLAG_FORCE_ANCHOR 0x8000u

SOE_BIND(particle_emitter_check_priority_and_enqueue, 0x8FA774, RTL)
{
    SOE_AT(0xA774);
    uint16_t x = DP16(r, DP_CHILD_RECORD);
    r->x = x;
    uint16_t a = r->y;
    r->a = a;
    soe_nz16(r, a);

    uint16_t step_flags = ABSI16(r, COMPANION_STEP_COUNT_ADDR, x);
    r->p = (uint8_t)((r->p & ~(SOE_N | SOE_V | SOE_Z))
        | (step_flags & 0x8000u ? SOE_N : 0)
        | (step_flags & 0x4000u ? SOE_V : 0)
        | ((a & step_flags) == 0 ? SOE_Z : 0));

    if ((step_flags & COMP_FLAG_FORCE_ANCHOR) != 0u) {
        SOE_AT(0xA784);
        ABSI16(r, COMPANION_ANCHOR_ADDR, x) = a;
        companion_breadcrumb_advance_step_bind(r);
        return;
    }

    SOE_AT(0xA77C);
    uint16_t anchor = ABSI16(r, COMPANION_ANCHOR_ADDR, x);
    soe_cmp16(r, a, anchor);
    if (a < anchor) {
        SOE_AT(0xA784);
        ABSI16(r, COMPANION_ANCHOR_ADDR, x) = a;
        companion_breadcrumb_advance_step_bind(r);
        return;
    }
    if (a == anchor) {
        SOE_AT(0xA787);
        companion_breadcrumb_advance_step_bind(r);
        return;
    }
}
