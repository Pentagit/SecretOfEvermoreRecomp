/*
 * $91:9FF9 ambient_weather_duration_timer_tick, RTS, 16-bit A, 16-bit X and Y.
 * Ambient weather effect duration timer tick and particle render.
 *
 * Decrements ambient weather timer `+$16,Y`. If reaching zero, clears timer and advances script pointer `+$14,Y` by 2
 * via `func_808E52`. If still positive, decrements timer and calls weather particle renderer `func_91BE05`.
 *
 * Drafted from the asm by tools/c-to-rom/draft.mts; the description is the knowledge entry's (confirmed).
 */
#include "soe.h"
#include "soe_ram.h"

SOE_BIND(ambient_weather_duration_timer_tick, 0x919FF9, RTS)
{
    uint16_t saved_y;
    uint16_t saved_y_2;

    SOE_AT(0x9FF9);
    saved_y = r->y;
    r->a = ABSI16(r, 0x0016u, r->y);
    soe_nz16(r, r->a);
    if (r->a != 0) {
        SOE_AT(0xA010);
        r->a--;
        ABSI16(r, 0x0016u, r->y) = r->a;
        soe_nz16(r, r->a);
        soe_call_rtl(0x91BE05u, r);   /* ambient_weather_particles_frame_tick */
        r->y = saved_y;
        soe_nz16(r, r->y);
        soe_carry(r, false);
        return;
    }
    SOE_AT(0x9FFF);
    saved_y_2 = r->y;
    SOE_PUSH(0x9FFF, saved_y_2);
    soe_call_rtl(0x808E52u, r);   /* obj_tile_lru_cache_reclaim_orphaned_slots */
    r->a = (uint16_t)(ABSI16(r, 0x0014u, saved_y_2) + 2u);
    ABSI16(r, 0x0014u, saved_y_2) = r->a;
    r->y = saved_y;
    soe_nz16(r, r->y);
    soe_carry(r, false);
}
