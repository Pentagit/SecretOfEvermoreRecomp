/**
 * Routine: $90:D6EB (projectile_cluster_inc_decay_timer_if_even)
 * Bank: $90 (ROM Offset: $10D6EB)
 * Calling convention: RTS
 */

#include "soe.h"
#include "soe_ram.h"

void sub_90D6FB_bind(soe_regs r);   /* $90:D6FB */


SOE_ENTRY_DB(projectile_cluster_inc_decay_timer_if_even, 0x90D6FB)

/* The body is a draft (tools/c-to-rom/draft.mts --replace): the hand-written one was off where the recordings do not go
 * (the recomp's bind check: registers, flags or clocks). */
SOE_BIND(projectile_cluster_inc_decay_timer_if_even, 0x90D6EB, RTS)
{
    uint8_t before;

    SOE_AT(0xD6EB);
    soe_set_a8(r, ABS8(r, FIELD_FRAME_COUNTER_ADDR));
    before = SOE_A8(r);
    r->x &= 0x00FFu;
    r->y &= 0x00FFu;
    soe_set_a8(r, before >> 1);
    soe_nz8(r, SOE_A8(r));
    soe_carry(r, (before & 1u) != 0);
    if ((before & 1u) != 0) {
        r->p |= SOE_M | SOE_X;
        sub_90D6FB_bind(soe_pass(r));
        return;
    }
    SOE_AT(0xD6F3);
    ABSI8(r, PROJECTILE_ACTIVE_SLOT_0_ADDR + 7u, r->y)++;
    r->x = r->y;
    soe_nz8(r, ABSI8(r, PROJECTILE_ACTIVE_SLOT_0_ADDR + 7u, r->y));
    r->p |= SOE_M | SOE_X;
    sub_90D6FB_bind(soe_pass(r));
}
