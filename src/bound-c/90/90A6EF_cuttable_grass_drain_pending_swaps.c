/*
 * $90:A6EF cuttable_grass_drain_pending_swaps (knowledge/routines/cuttable_grass_drain_pending_swaps.md), RTL, 16-bit A, X, Y.
 *
 * Steps through 4 slots of the cuttable grass swap queue starting at $0FD0, reading script words
 * from [$8B],Y and applying metatile mutations via $90:A739.
 */

#include "soe.h"
#include "soe_ram.h"

void cuttable_grass_apply_metatile_mutation_bind(soe_regs r);   /* $90:A739 */

/* The body is a draft (tools/c-to-rom/draft.mts --replace): the hand-written one was off where the recordings do not go
 * (the recomp's bind check: registers, flags or clocks). */
SOE_BIND(cuttable_grass_drain_pending_swaps, 0x90A6EF, RTL)
{
    uint16_t saved_x;

    SOE_AT(0xA6EF);
    r->x = ABS16(r, GRASS_BATCH_CURSOR_ADDR);
    DP16(r, 0x42u) = 4u;
    r->a = 4u;
    soe_nz16(r, r->a);
    do {
        SOE_AT_LOOP(0xA6F7, r);
        r->y = ABSI16(r, GRASS_SWAP_QUEUE_ADDR, r->x);
        SOE_LOAD(0xA6F7, r->y);
        if (r->y != 0) {
            SOE_AT(0xA6FC);
            r->a = LONG16(SOE_DPPTR(r, 0x8Bu) + r->y);
            if (r->a == 0) {
                SOE_AT(0xA734);
                ABSI16(r, GRASS_SWAP_QUEUE_ADDR, r->x) = 0u;
            } else {
                SOE_AT(0xA700);
                DP16(r, 0x02u) = r->a;
                r->y += 2u;
                ABSI16(r, GRASS_SWAP_QUEUE_ADDR, r->x) = r->y;
                DP16(r, 0x04u) = ABSI16(r, GRASS_SWAP_TILEMAP_OFFSETS_ADDR, r->x);
                DP16(r, 0x46u) = ABSI16(r, GRASS_SWAP_PACKED_COORDS_ADDR, r->x) & 0x00FFu;
                r->a = ABSI16(r, GRASS_SWAP_PACKED_COORDS_ADDR + 1u, r->x) & 0x00FFu;
                DP16(r, 0x48u) = r->a;
                saved_x = r->x;
                SOE_PUSH(0xA71D, saved_x);
                soe_nz16(r, r->a);
                cuttable_grass_apply_metatile_mutation_bind(soe_pass(r));
                r->x = saved_x;
            }
        }
        SOE_AT(0xA722);
        DP16(r, 0x42u)--;
        r->x += 2u;
        soe_nz16(r, DP16(r, 0x42u));
    } while (DP16(r, 0x42u) != 0);
    SOE_AT(0xA728);
    soe_cmp16(r, r->x, 0x0030u);
    if (r->x != 0x0030u) {
        SOE_AT(0xA730);
        ABS16(r, GRASS_BATCH_CURSOR_ADDR) = r->x;
        return;
    }
    SOE_AT(0xA72D);
    r->x = 0u;
    soe_nz16(r, r->x);
    SOE_AT(0xA730);
    ABS16(r, GRASS_BATCH_CURSOR_ADDR) = r->x;
}
