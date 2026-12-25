/*
 * $90:A41C raster_irq_timer_poll_countdown
 * (knowledge/routines/raster_irq_timer_poll_countdown.md), RTL, 16-bit A, X, Y.
 *
 * Checks whether the room has active objects (ROOM_OBJECTS_COUNT > 0) and active terrain
 * mutations (TERRAIN_MUT_ACTIVE != 0); if both hold, falls through into object_tick_one_state_per_hold ($90:A429).
 */
#include "soe.h"
#include "soe_ram.h"

void minimap_cell_stride_and_palette_calc_bind(soe_regs r);   /* $90:A5D0 */

SOE_ENTRY_DB(raster_irq_timer_poll_countdown, 0x90A5D0)

/* The body is a draft (tools/c-to-rom/draft.mts --replace): the hand-written one was off where the recordings do not go
 * (the recomp's bind check: registers, flags or clocks). */
SOE_BIND(raster_irq_timer_poll_countdown, 0x90A41C, RTL)
{
    SOE_AT(0xA41C);
    r->x = (uint16_t)(ABS16(r, ROOM_OBJECTS_COUNT_ADDR) - 1u);
    soe_nz16(r, r->x);
    if ((int16_t)r->x >= 0) {
        goto at_A423;
    }
    SOE_AT(0xA422);
    return;
at_A423:
    SOE_AT(0xA423);
    r->a = ABS16(r, TERRAIN_MUT_ACTIVE_ADDR);
    soe_nz16(r, r->a);
    if (r->a != 0) {
        goto at_A429;
    }
    SOE_AT(0xA428);
    return;
at_A429:
    SOE_AT(0xA429);
    r->p |= SOE_M;
    r->y = DP16(r, 0xB0u);
    soe_nz16(r, r->y);
    if (r->y != 0) {
        goto at_A493;
    }
    SOE_AT(0xA42F);
    ABS8(r, TERRAIN_MUT_ACTIVE_ADDR) = 0u;
at_A432:
    SOE_AT_LOOP(0xA432, r);
    soe_set_a8(r, ABSI8(r, TERRAIN_COUNTDOWNS_ADDR, r->x));
    soe_nz8(r, SOE_A8(r));
    if ((int8_t)SOE_A8(r) < 0) {
        goto at_A437;
    }
    SOE_AT(0xA43D);
    if (r->p & SOE_Z) {
        goto at_A448;
    }
    SOE_AT(0xA43F);
    ABS8(r, TERRAIN_MUT_ACTIVE_ADDR)++;
    soe_set_a8(r, (uint8_t)(SOE_A8(r) - 1u));
    ABSI8(r, TERRAIN_COUNTDOWNS_ADDR, r->x) = SOE_A8(r);
    if (SOE_A8(r) == 0) {
        goto at_A448;
    }
at_A437:
    SOE_AT(0xA437);
    r->x--;
    soe_nz16(r, r->x);
    if ((int16_t)r->x >= 0) {
        goto at_A432;
    }
    SOE_AT(0xA43A);
    r->p &= (uint8_t)~SOE_M;
    return;
at_A448:
    SOE_AT(0xA448);
    ABS8(r, TERRAIN_MUT_ACTIVE_ADDR)++;
    soe_set_a8(r, ABSI8(r, TERRAIN_THRESHOLDS_ADDR, r->x));
    soe_cmp8(r, SOE_A8(r), ABSI8(r, TERRAIN_FRAME_INDICES_ADDR, r->x));
    if ((int8_t)(SOE_A8(r) - ABSI8(r, TERRAIN_FRAME_INDICES_ADDR, r->x)) >= 0) {
        goto at_A47B;
    }
    SOE_AT(0xA453);
    r->p &= (uint8_t)~SOE_M;
    minimap_cell_stride_and_palette_calc_bind(soe_pass(r));
    r->p |= SOE_M;
    soe_set_a8(r, (uint8_t)(ABSI8(r, TERRAIN_THRESHOLDS_ADDR, r->x) + 1u));
    ABSI8(r, TERRAIN_THRESHOLDS_ADDR, r->x) = SOE_A8(r);
    soe_cmp8(r, SOE_A8(r), ABSI8(r, TERRAIN_FRAME_INDICES_ADDR, r->x));
    if (SOE_A8(r) == ABSI8(r, TERRAIN_FRAME_INDICES_ADDR, r->x)) {
        goto at_A473;
    }
    SOE_AT(0xA466);
    r->y += 5u;
    soe_set_a8(r, LONG8(SOE_DPPTR(r, 0xAAu) + r->y));
    ABSI8(r, TERRAIN_COUNTDOWNS_ADDR, r->x) = SOE_A8(r);
    goto at_A498;
at_A47B:
    SOE_AT(0xA47B);
    soe_set_a8(r, (uint8_t)(SOE_A8(r) - 1u));
    ABSI8(r, TERRAIN_THRESHOLDS_ADDR, r->x) = SOE_A8(r);
    r->p &= (uint8_t)~SOE_M;
    soe_nz8(r, SOE_A8(r));
    minimap_cell_stride_and_palette_calc_bind(soe_pass(r));
    r->p |= SOE_M;
    soe_set_a8(r, ABSI8(r, TERRAIN_THRESHOLDS_ADDR, r->x));
    soe_cmp8(r, SOE_A8(r), ABSI8(r, TERRAIN_FRAME_INDICES_ADDR, r->x));
    if (SOE_A8(r) == ABSI8(r, TERRAIN_FRAME_INDICES_ADDR, r->x)) {
        goto at_A473;
    }
    SOE_AT(0xA48E);
    soe_set_a8(r, LONG8(SOE_DPPTR(r, 0xAAu) + r->y));
    ABSI8(r, TERRAIN_COUNTDOWNS_ADDR, r->x) = SOE_A8(r);
    soe_nz8(r, SOE_A8(r));
    goto at_A493;
at_A473:
    SOE_AT(0xA473);
    ABSI8(r, TERRAIN_COUNTDOWNS_ADDR, r->x) = 0xFFu;
    soe_set_a8(r, 0xFFu);
    goto at_A498;
at_A493:
    SOE_AT_LOOP(0xA493, r);
    soe_set_a8(r, ABSI8(r, TERRAIN_COUNTDOWNS_ADDR, r->x));
    soe_nz8(r, SOE_A8(r));
    if ((int8_t)SOE_A8(r) < 0) {
        goto at_A498;
    }
    SOE_AT(0xA49E);
    if (r->p & SOE_Z) {
        goto at_A498;
    }
    SOE_AT(0xA4A0);
    soe_set_a8(r, (uint8_t)(SOE_A8(r) - 1u));
    ABSI8(r, TERRAIN_COUNTDOWNS_ADDR, r->x) = SOE_A8(r);
at_A498:
    SOE_AT(0xA498);
    r->x--;
    soe_nz16(r, r->x);
    if ((int16_t)r->x >= 0) {
        goto at_A493;
    }
    SOE_AT(0xA49B);
    r->p &= (uint8_t)~SOE_M;
}
