/*
 * $90:A650 minimap_poi_blip_project (knowledge/routines/minimap_poi_blip_project.md), RTL.
 *
 * Scans dynamic POI blips from $90:0000, offsets world coordinates by $0FCC/$0FCE,
 * downsamples 16:1 via LSR #4 into radar cell candidate coordinates DP $46/$48,
 * validates against map dimensions ($08EE/$08F0), indexes map metatile array at $7F:0000,
 * and if below tile property threshold $0FC8, matches POI type table [$8B] to allocate
 * and commit a tracking slot ($0FD2, $1002, $1032).
 */

#include "soe.h"
#include "soe_ram.h"

#define RDMPYL      0x4216u
#define WRMPYA      0x4202u

/* The body is a draft (tools/c-to-rom/draft.mts --replace): the hand-written one was off where the recordings do not go
 * (the recomp's bind check: registers, flags or clocks). */
SOE_BIND(minimap_poi_blip_project, 0x90A650, RTL)
{
    uint16_t io_value;
    uint16_t saved_y;

    SOE_AT(0xA650);
    r->x = ABS16(r, MINIMAP_POI_SCAN_OFFSET_ADDR);
    SOE_LOAD(0xA650, r->x);
    soe_nz16(r, r->x);
    if (r->x == 0) {
        SOE_AT(0xA68A);
        return;
    }
    SOE_AT(0xA655);
    r->a = LONG16(0x900000u + r->x);
    soe_cmp16(r, r->a, 0x8000u);
    if (r->a == 0x8000u) {
        SOE_AT(0xA687);
        ABS16(r, MINIMAP_POI_SCAN_OFFSET_ADDR) = 0u;
        SOE_AT(0xA68A);
        return;
    }
    SOE_AT(0xA65E);
    DP16(r, 0x46u) = (((uint16_t)(r->a + ABS16(r, MINIMAP_POI_OFFSET_X_ADDR)) >> 1) >> 3) & 0x00FFu;
    r->a = (((uint16_t)(LONG16(0x900002u + r->x) + ABS16(r, MINIMAP_POI_OFFSET_Y_ADDR)) >> 1) >> 3) & 0x00FFu;
    DP16(r, 0x48u) = r->a;
    soe_carry(r, false);
    r->a = soe_adc16(r, r->x, 4u);
    ABS16(r, MINIMAP_POI_SCAN_OFFSET_ADDR) = r->a;
    SOE_AT(0xA68B);
    r->a = DP16(r, 0x46u);
    soe_cmp16(r, r->a, ABS16(r, ROOM_METATILE_WIDTH_ADDR));
    if (r->a >= ABS16(r, ROOM_METATILE_WIDTH_ADDR)) {
        SOE_AT(0xA6B3);
        return;
    }
    SOE_AT(0xA692);
    r->a = DP16(r, 0x48u);
    soe_cmp16(r, r->a, ABS16(r, ROOM_METATILE_HEIGHT_ADDR));
    if (r->a >= ABS16(r, ROOM_METATILE_HEIGHT_ADDR)) {
        SOE_AT(0xA6B3);
        return;
    }
    SOE_AT(0xA699);
    soe_io_write16(WRMPYA, (uint16_t)((r->a << 8 | r->a >> 8) | ABS16(r, ROOM_METATILE_WIDTH_ADDR)));
    io_value = soe_io_read16(RDMPYL);
    soe_carry(r, false);
    r->a = soe_adc16(r, DP16(r, 0x46u), io_value);
    r->x = (uint16_t)(r->a << 1);
    SOE_LOAD(0xA6A9, r->x);
    r->a = RAM16(ROOM_METATILE_GRID_ADDR + r->x);
    soe_cmp16(r, r->a, ABS16(r, MINIMAP_METATILE_PROP_THRESH_ADDR));
    if (r->a < ABS16(r, MINIMAP_METATILE_PROP_THRESH_ADDR)) {
        SOE_AT(0xA6B4);
        DP16(r, 0x04u) = r->x;
        r->x = r->a;
        r->y = (uint16_t)(ABS16(r, MINIMAP_POI_TYPE_INDEX_ADDR) + 1u);
        soe_nz16(r, r->x);
        for (;;) {
            SOE_AT_LOOP(0xA6BB, r);
            r->y++;
            soe_cmp16(r, r->a, LONG16(SOE_DPPTR(r, 0x8Bu) + r->y));
            if (r->a == LONG16(SOE_DPPTR(r, 0x8Bu) + r->y)) {
                break;
            }
            do {
                SOE_AT_LOOP(0xA6C0, r);
                r->y += 2u;
                r->a = LONG16(SOE_DPPTR(r, 0x8Bu) + r->y);
                soe_nz16(r, r->a);
            } while (r->a != 0);
            SOE_AT(0xA6C6);
            r->a = r->x;
            r->y += 2u;
            soe_nz16(r, r->a);
        }
        SOE_AT(0xA6CB);
        saved_y = r->y;
        SOE_PUSH(0xA6CB, saved_y);
        r->x = ABS16(r, GRASS_BATCH_CURSOR_ADDR);
        SOE_LOAD(0xA6CC, r->x);
        r->y = 4u;
        soe_nz16(r, r->y);
        for (;;) {
            SOE_AT_LOOP(0xA6D2, r);
            r->a = ABSI16(r, GRASS_SWAP_QUEUE_ADDR, r->x);
            if (r->a == 0) {
                goto at_A6DE;
            }
            SOE_AT(0xA6D7);
            r->x += 2u;
            r->y--;
            soe_nz16(r, r->y);
            if (r->y == 0) {
                break;
            }
        }
        SOE_AT(0xA6DC);
        r->y = saved_y;
        soe_nz16(r, r->y);
        return;
    at_A6DE:
        SOE_AT(0xA6DE);
        ABSI16(r, GRASS_SWAP_QUEUE_ADDR, r->x) = saved_y;
        ABSI16(r, GRASS_SWAP_PACKED_COORDS_ADDR, r->x) = DP16(r, 0x46u) | DP16(r, 0x47u);
        r->a = DP16(r, 0x04u);
        ABSI16(r, GRASS_SWAP_TILEMAP_OFFSETS_ADDR, r->x) = r->a;
        soe_nz16(r, r->a);
        return;
    }
    SOE_AT(0xA6B3);
}
