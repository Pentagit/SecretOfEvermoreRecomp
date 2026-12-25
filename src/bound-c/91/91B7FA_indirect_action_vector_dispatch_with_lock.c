/*
 * $91:B7FA indirect_action_vector_dispatch_with_lock, RTS, 16-bit A, 16-bit X and Y.
 * Indirect action vector dispatcher with execution lock.
 *
 * Dispatches an indirect action vector from jump table `$AE33,X` in Bank `$91`. Stores parameter indices in direct page
 * `$60` and `$62`, asserts execution lock flag `$15D2 = $FFFF`, executes vector `($AE33,X)`, and clears lock `$15D2`
 * upon return.
 *
 * Drafted from the asm by tools/c-to-rom/draft.mts; the description is the knowledge entry's (confirmed).
 */
#include "soe.h"
#include "soe_ram.h"

SOE_BIND(indirect_action_vector_dispatch_with_lock, 0x91B7FA, RTS)
{
    uint16_t saved_y;
    uint16_t saved_x;

    SOE_AT(0xB7FA);
    DP16(r, 0x60u) = r->a;
    DP16(r, 0x62u) = (uint16_t)(r->a + 2u);
    r->x = DP16(r, 0x02u);
    SOE_LOAD(0xB800, r->x);
    saved_y = r->y;
    saved_x = r->x;
    SOE_PUSH(0xB803, saved_x);
    ABS16(r, AUDIO_MUTING_FLAG_ADDR) = 0xFFFFu;
    r->a = 0xFFFFu;
    soe_nz16(r, r->a);
    soe_call_rts(0x910000u | LONG16(0x910000u | (0xAE33u + r->x)), r);
    ABS16(r, AUDIO_MUTING_FLAG_ADDR) = 0u;
    DP16(r, 0x02u) = saved_x;
    r->x = saved_x;
    r->y = saved_y;
    soe_nz16(r, r->y);
}
