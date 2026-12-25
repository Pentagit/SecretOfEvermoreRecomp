/*
 * Routines: sub_8E9AC3, sub_8E9B16 ($8E:9AC3, $8E:9B16)
 * Sound/Audio subsystem: scans audio table in WRAM $7E0000+X and updates audio queue pointers and counters.
 */

#include "soe.h"
#include "soe_ram.h"

/* The body is a draft (tools/c-to-rom/draft.mts --replace): the hand-written one was off where the recordings do not go
 * (the recomp's bind check: registers, flags or clocks). */
SOE_BIND(sub_8E9B16, 0x8E9B16, RTL)
{
    for (;;) {
        SOE_AT_LOOP(0x9B16, r);
        r->a = RAM16(r->x);
        if (r->a != 0) {
            break;
        }
        SOE_AT(0x9B1C);
        soe_cmp16(r, r->x, 0x2343u);
        if (r->x == 0x2343u) {
            goto at_9B2D;
        }
        SOE_AT(0x9B21);
        r->x++;
        soe_nz16(r, r->x);
    }
    SOE_AT(0x9B24);
    ABS16(r, RING_DOG_OPTIONS_ITEMS_ADDR + 0x0Au) = 0x0020u;
    ABS16(r, RING_DOG_OPTIONS_COUNT_ADDR)++;
at_9B2D:
    SOE_AT(0x9B2D);
    r->a = (uint16_t)(ABS16(r, RING_DOG_OPTIONS_COUNT_ADDR) - 1u);
    soe_cmp16(r, r->a, ABS16(r, RING_DOG_OPTIONS_CURSOR_ADDR));
    if ((int16_t)(r->a - ABS16(r, RING_DOG_OPTIONS_CURSOR_ADDR)) >= 0) {
        SOE_AT(0x9B39);
        return;
    }
    SOE_AT(0x9B36);
    ABS16(r, RING_DOG_OPTIONS_CURSOR_ADDR) = 0u;
    SOE_AT(0x9B39);
}

/* The body is a draft (tools/c-to-rom/draft.mts --replace): the hand-written one was off where the recordings do not go
 * (the recomp's bind check: registers, flags or clocks). */
SOE_BIND(sub_8E9AC3, 0x8E9AC3, RTL)
{
    for (;;) {
        SOE_AT_LOOP(0x9AC3, r);
        r->a = RAM16(r->x);
        if (r->a != 0) {
            break;
        }
        SOE_AT(0x9AC9);
        soe_cmp16(r, r->x, 0x233Fu);
        if (r->x == 0x233Fu) {
            goto at_9AD9;
        }
        SOE_AT(0x9ACE);
        r->x++;
        soe_nz16(r, r->x);
    }
    SOE_AT(0x9AD1);
    ABSI16(r, RING_BOY_OPTIONS_ITEMS_ADDR, r->y) = 0x0020u;
    r->y += 2u;
at_9AD9:
    SOE_AT(0x9AD9);
    ABSI16(r, RING_BOY_OPTIONS_ITEMS_ADDR, r->y) = 0x0026u;
    r->y += 2u;
    r->a = r->y >> 1;
    ABS16(r, RING_BOY_OPTIONS_COUNT_ADDR) = r->a;
    r->a--;
    soe_cmp16(r, r->a, ABS16(r, RING_BOY_OPTIONS_CURSOR_ADDR));
    if ((int16_t)(r->a - ABS16(r, RING_BOY_OPTIONS_CURSOR_ADDR)) < 0) {
        SOE_AT(0x9AEC);
        ABS16(r, RING_BOY_OPTIONS_CURSOR_ADDR) = 0u;
    }
    SOE_AT(0x9AEF);
    ABS16(r, RING_DOG_OPTIONS_COUNT_ADDR) = 5u;
    ABS16(r, RING_DOG_OPTIONS_ITEMS_ADDR) = 0x0018u;
    ABS16(r, RING_DOG_OPTIONS_ITEMS_ADDR + 2u) = 0x001Au;
    ABS16(r, RING_DOG_OPTIONS_ITEMS_ADDR + 4u) = 0x001Cu;
    ABS16(r, RING_DOG_OPTIONS_ITEMS_ADDR + 6u) = 0x001Eu;
    ABS16(r, RING_DOG_OPTIONS_ITEMS_ADDR + 8u) = 0x0022u;
    r->a = 0x0022u;
    r->x = 0x2341u;
    soe_nz16(r, r->x);
    sub_8E9B16_bind(soe_pass(r));
}
