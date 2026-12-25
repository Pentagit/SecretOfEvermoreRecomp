/*
 * $91:BBB7 status_effects_timer_decrement_and_cleanse_loop, RTS, 16-bit A, 16-bit X and Y.
 * Iterates active entity status condition timers, decrementing durations and cleansing expired ailments.
 *
 * Low confidence — Iterates active entity status condition timers, decrementing durations and cleansing expired
 * ailments.
 *
 * Drafted from the asm by tools/c-to-rom/draft.mts; the description is the knowledge entry's (guess).
 */
#include "soe.h"
#include "soe_ram.h"

SOE_ENTRY_DB(status_effects_timer_decrement_and_cleanse_loop, 0x91BC28)

SOE_BIND(status_effects_timer_decrement_and_cleanse_loop, 0x91BBB7, RTS)
{
    uint16_t saved_y;
    uint16_t saved_y_2;
    uint16_t saved_y_3;
    uint16_t saved_y_4;

    SOE_AT(0xBBB7);
    r->a = ABSI16(r, 0x0046u, r->y);
    if (r->a != 0xFFFFu) {
        SOE_AT(0xBBBF);
        saved_y = r->y;
        SOE_PUSH(0xBBBF, saved_y);
        DP16(r, 0x06u) = r->a;
        soe_carry(r, false);
        r->a = soe_adc16(r, r->y, 0x0048u);
        DP16(r, 0x60u) = r->a;
        DP16(r, 0x62u) = (uint16_t)(r->a + 2u);
        r->a = DP16(r, 0x06u);
        soe_nz16(r, r->a);
        soe_call_rts(0x91BC28u, r);   /* status_effects_tick_all */
        r->y = saved_y;
    }
    SOE_AT(0xBBD3);
    r->a = ABSI16(r, 0x004Cu, r->y);
    if (r->a != 0xFFFFu) {
        SOE_AT(0xBBDB);
        saved_y_2 = r->y;
        SOE_PUSH(0xBBDB, saved_y_2);
        DP16(r, 0x06u) = r->a;
        soe_carry(r, false);
        r->a = soe_adc16(r, r->y, 0x004Eu);
        DP16(r, 0x60u) = r->a;
        DP16(r, 0x62u) = (uint16_t)(r->a + 2u);
        r->a = DP16(r, 0x06u);
        soe_nz16(r, r->a);
        soe_call_rts(0x91BC28u, r);   /* status_effects_tick_all */
        r->y = saved_y_2;
    }
    SOE_AT(0xBBEF);
    r->a = ABSI16(r, 0x0052u, r->y);
    if (r->a != 0xFFFFu) {
        SOE_AT(0xBBF7);
        saved_y_3 = r->y;
        SOE_PUSH(0xBBF7, saved_y_3);
        DP16(r, 0x06u) = r->a;
        soe_carry(r, false);
        r->a = soe_adc16(r, r->y, 0x0054u);
        DP16(r, 0x60u) = r->a;
        DP16(r, 0x62u) = (uint16_t)(r->a + 2u);
        r->a = DP16(r, 0x06u);
        soe_nz16(r, r->a);
        soe_call_rts(0x91BC28u, r);   /* status_effects_tick_all */
        r->y = saved_y_3;
    }
    SOE_AT(0xBC0B);
    r->a = ABSI16(r, 0x0058u, r->y);
    soe_cmp16(r, r->a, 0xFFFFu);
    if (r->a == 0xFFFFu) {
        SOE_AT(0xBC27);
        return;
    }
    SOE_AT(0xBC13);
    saved_y_4 = r->y;
    SOE_PUSH(0xBC13, saved_y_4);
    DP16(r, 0x06u) = r->a;
    soe_carry(r, false);
    r->a = soe_adc16(r, r->y, 0x005Au);
    DP16(r, 0x60u) = r->a;
    DP16(r, 0x62u) = (uint16_t)(r->a + 2u);
    r->a = DP16(r, 0x06u);
    soe_nz16(r, r->a);
    soe_call_rts(0x91BC28u, r);   /* status_effects_tick_all */
    r->y = saved_y_4;
    soe_nz16(r, r->y);
    SOE_AT(0xBC27);
}
