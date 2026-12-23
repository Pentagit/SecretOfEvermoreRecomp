/*
 * $90:A41C raster_irq_timer_poll_countdown
 * (knowledge/routines/raster_irq_timer_poll_countdown.md), RTL, 16-bit A, X, Y.
 *
 * Checks whether the room has active objects (ROOM_OBJECTS_COUNT > 0) and active terrain
 * mutations (TERRAIN_MUT_ACTIVE != 0); if both hold, falls through into object_tick_one_state_per_hold ($90:A429).
 */
#include "soe.h"
#include "soe_ram.h"

SOE_BIND(raster_irq_timer_poll_countdown, 0x90A41C, RTL)
{
    SOE_AT(0xA41C);
    uint16_t x = (uint16_t)(ABS16(r, ROOM_OBJECTS_COUNT_ADDR) - 1u);
    r->x = x;
    soe_nz16(r, x);
    if ((x & 0x8000u) != 0u) {
        return;
    }

    SOE_AT(0xA423);
    uint16_t active = ABS16(r, TERRAIN_MUT_ACTIVE_ADDR);
    r->a = active;
    soe_nz16(r, active);
    if (active != 0u) {
        SOE_AT(0xA429);
        soe_call_rtl(0x90A429u, r);
        return;
    }
}
