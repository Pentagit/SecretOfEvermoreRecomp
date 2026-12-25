/*
 * $90:A739 cuttable_grass_apply_metatile_mutation, RTS, 16-bit A, 16-bit X and Y.
 * "Cuttable grass: apply metatile mutation and stage VRAM tile updates".
 *
 * Stamps a replacement metatile ID into the live WRAM field map grid at `$7F:0000,X` and queues tilemap pattern updates
 * to the VRAM DMA staging ring buffer at `$7E:1174` / `$7E:11F4` for visible Layer 1 and Layer 2 tiles.
 *
 * Drafted from the asm by tools/c-to-rom/draft.mts; the description is the knowledge entry's (confirmed).
 */
#include "soe.h"
#include "soe_ram.h"

SOE_BIND(cuttable_grass_apply_metatile_mutation, 0x90A739, RTS)
{
    SOE_AT(0xA739);
    r->x = DP16(r, 0x04u);
    SOE_LOAD(0xA739, r->x);
    r->x = RAM16(ROOM_METATILE_GRID_ADDR + r->x);
    SOE_LOAD(0xA73F, r->x);
    DP16(r, 0x12u) = RAM16(ROOM_METATILE_GRID_ADDR + r->x);
    DP16(r, 0x14u) = RAM16(0x10002u + r->x);
    r->x = DP16(r, 0x04u);
    SOE_LOAD(0xA74C, r->x);
    r->a = DP16(r, 0x02u);
    RAM16(ROOM_METATILE_GRID_ADDR + r->x) = r->a;
    r->x = r->a;
    SOE_LOAD(0xA754, r->x);
    r->a = RAM16(ROOM_METATILE_GRID_ADDR + r->x);
    if (r->a != DP16(r, 0x12u)) {
        SOE_AT(0xA75D);
        DP16(r, 0x12u) = r->a;
        r->a = DP16(r, 0x46u);
        if ((int16_t)(r->a - ABS16(r, MINIMAP_RADAR_WINDOW_LEFT_ADDR)) >= 0) {
            SOE_AT(0xA766);
            if ((int16_t)(r->a - ABS16(r, MINIMAP_RADAR_WINDOW_RIGHT_ADDR)) < 0) {
                SOE_AT(0xA76B);
                r->a = DP16(r, 0x48u);
                if ((int16_t)(r->a - ABS16(r, MINIMAP_RADAR_WINDOW_TOP_ADDR)) >= 0) {
                    SOE_AT(0xA772);
                    if ((int16_t)(r->a - ABS16(r, MINIMAP_RADAR_WINDOW_BOTTOM_ADDR)) < 0) {
                        SOE_AT(0xA777);
                        r->a = ((((((uint16_t)(r->a << 8 | r->a >> 8) >> 1) >> 2) & 0x03E0u) ^ DP16(r, 0x46u)) & 0xFFE0u) ^
                            DP16(r, 0x46u);
                        r->y = ABS16(r, VRAM_SINGLE_TILE_QUEUE_TAIL_ADDR);
                        ABSI16(r, VRAM_SINGLE_TILE_ADDR_QUEUE_ADDR, r->y) = r->a;
                        ABSI16(r, VRAM_SINGLE_TILE_DATA_QUEUE_ADDR, r->y) = DP16(r, 0x12u);
                        r->y += 2u;
                        if (r->y == 0x0080u) {
                            SOE_AT(0xA797);
                            r->y = 0u;
                        }
                        SOE_AT(0xA79A);
                        ABS16(r, VRAM_SINGLE_TILE_QUEUE_TAIL_ADDR) = r->y;
                    }
                }
            }
        }
    }
    SOE_AT(0xA79D);
    r->x = DP16(r, 0x02u);
    SOE_LOAD(0xA79D, r->x);
    r->a = RAM16(0x10002u + r->x);
    soe_cmp16(r, r->a, DP16(r, 0x14u));
    if (r->a == DP16(r, 0x14u)) {
        SOE_AT(0xA7EA);
        return;
    }
    SOE_AT(0xA7A7);
    DP16(r, 0x14u) = r->a;
    r->a = DP16(r, 0x46u);
    soe_cmp16(r, r->a, ABS16(r, BG2_METATILE_VIEWPORT_LEFT_ADDR));
    if ((int16_t)(r->a - ABS16(r, BG2_METATILE_VIEWPORT_LEFT_ADDR)) < 0) {
        SOE_AT(0xA7EA);
        return;
    }
    SOE_AT(0xA7B0);
    soe_cmp16(r, r->a, ABS16(r, BG2_METATILE_VIEWPORT_RIGHT_ADDR));
    if ((int16_t)(r->a - ABS16(r, BG2_METATILE_VIEWPORT_RIGHT_ADDR)) >= 0) {
        SOE_AT(0xA7EA);
        return;
    }
    SOE_AT(0xA7B5);
    r->a = DP16(r, 0x48u);
    soe_cmp16(r, r->a, ABS16(r, BG2_METATILE_VIEWPORT_TOP_ADDR));
    if ((int16_t)(r->a - ABS16(r, BG2_METATILE_VIEWPORT_TOP_ADDR)) < 0) {
        SOE_AT(0xA7EA);
        return;
    }
    SOE_AT(0xA7BC);
    soe_cmp16(r, r->a, ABS16(r, BG2_METATILE_VIEWPORT_BOTTOM_ADDR));
    if ((int16_t)(r->a - ABS16(r, BG2_METATILE_VIEWPORT_BOTTOM_ADDR)) >= 0) {
        SOE_AT(0xA7EA);
        return;
    }
    SOE_AT(0xA7C1);
    r->a = ((((((uint16_t)(r->a << 8 | r->a >> 8) >> 1) >> 2) & 0x03E0u) | 0x0400u) ^ DP16(r, 0x46u)) & 0xFFE0u;
    r->y = ABS16(r, VRAM_SINGLE_TILE_QUEUE_TAIL_ADDR);
    ABSI16(r, VRAM_SINGLE_TILE_ADDR_QUEUE_ADDR, r->y) = r->a ^ DP16(r, 0x46u);
    r->a = DP16(r, 0x14u);
    ABSI16(r, VRAM_SINGLE_TILE_DATA_QUEUE_ADDR, r->y) = r->a;
    r->y += 2u;
    soe_cmp16(r, r->y, 0x0080u);
    if (r->y == 0x0080u) {
        SOE_AT(0xA7E4);
        r->y = 0u;
        soe_nz16(r, r->y);
    }
    SOE_AT(0xA7E7);
    ABS16(r, VRAM_SINGLE_TILE_QUEUE_TAIL_ADDR) = r->y;
    SOE_AT(0xA7EA);
}
