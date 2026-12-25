/*
 * $90:A4A6 hud_minimap_vram_blit (knowledge/routines/hud_minimap_vram_blit.md), RTS.
 *
 * Commit prepared minimap radar tile buffer to VRAM with DMA safety lock.
 * If DP $B0 == 0, returns early with Carry clear.
 * Otherwise locks VRAM queue ($0F3A++), streams radar metatiles within window bounds ($0F8C..$0F9A)
 * into VRAM staging ring buffers at $1174 and $11F4, updates cell coordinates ($0FB8/$0FBA),
 * manages VRAM DMA triggers ($0FC2), and unlocks VRAM queue ($0F3A--) upon completion or exhaustion.
 */

#include "soe.h"
#include "soe_ram.h"

/* The body is a draft (tools/c-to-rom/draft.mts --replace): the hand-written one was off where the recordings do not go
 * (the recomp's bind check: registers, flags or clocks). */
SOE_BIND(hud_minimap_vram_blit, 0x90A4A6, RTS)
{
    bool kept;

    SOE_AT(0xA4A6);
    r->a = DP16(r, 0xB0u);
    soe_nz16(r, r->a);
    if (r->a != 0) {
        SOE_AT(0xA4B7);
        ABS16(r, VRAM_DMA_LOCK_ADDR)++;
        r->y = ABS16(r, VRAM_SINGLE_TILE_QUEUE_TAIL_ADDR);
        soe_nz16(r, r->y);
        for (;;) {
            SOE_AT_LOOP(0xA4BD, r);
            r->a = ABS16(r, VRAM_SINGLE_TILE_RATE_LIMIT_ADDR);
            if ((int16_t)r->a < 0) {
                SOE_AT(0xA4AC);
                ABS16(r, VRAM_SINGLE_TILE_QUEUE_TAIL_ADDR) = r->y;
                ABS16(r, VRAM_DMA_LOCK_ADDR)--;
                soe_nz16(r, ABS16(r, VRAM_DMA_LOCK_ADDR));
                soe_carry(r, true);
                return;
            }
            SOE_AT(0xA4C2);
            soe_carry(r, (ABS16(r, MINIMAP_VRAM_DMA_TRIGGER_ADDR) & 1u) != 0);
            ABS16(r, MINIMAP_VRAM_DMA_TRIGGER_ADDR) >>= 1;
            kept = r->p & SOE_C;
            soe_nz16(r, ABS16(r, MINIMAP_VRAM_DMA_TRIGGER_ADDR));
            if (kept) {
                SOE_AT(0xA4C7);
                if (r->p & SOE_Z) {
                    SOE_AT(0xA4C9);
                    r->a = LONG16(SOE_DPPTR(r, 0xB0u));
                    DP16(r, 0xB0u)++;
                    ABS16(r, MINIMAP_VRAM_DMA_TRIGGER_ADDR) = ((r->a & 0x00FFu) | 0x0100u) >> 1;
                    if ((((r->a & 0x00FFu) | 0x0100u) & 1u) == 0) {
                        goto at_A4B4;
                    }
                }
                SOE_AT(0xA4D9);
                r->x = LONG16(SOE_DPPTR(r, 0xADu));
                SOE_LOAD(0xA4DB, r->x);
                DP16(r, 0x12u) = RAM16(ROOM_METATILE_GRID_ADDR + r->x);
                DP16(r, 0x14u) = RAM16(0x10002u + r->x);
                r->a = r->x ^ LONG16(SOE_DPPTR(r, 0xB0u));
                LONG16(SOE_DPPTR(r, 0xADu)) = r->a;
                r->x = r->a;
                SOE_LOAD(0xA4ED, r->x);
                DP16(r, 0xB0u) += 2u;
                r->a = RAM16(ROOM_METATILE_GRID_ADDR + r->x);
                if (r->a != DP16(r, 0x12u)) {
                    SOE_AT(0xA4FC);
                    ABSI16(r, VRAM_SINGLE_TILE_DATA_QUEUE_ADDR, r->y) = r->a;
                    r->a = ABS16(r, MINIMAP_TARGET_CELL_Y_ADDR);
                    if (r->a >= ABS16(r, MINIMAP_RADAR_WINDOW_TOP_ADDR)) {
                        SOE_AT(0xA507);
                        if (r->a < ABS16(r, MINIMAP_RADAR_WINDOW_BOTTOM_ADDR)) {
                            SOE_AT(0xA50C);
                            r->a = ABS16(r, MINIMAP_TARGET_CELL_X_ADDR);
                            if (r->a >= ABS16(r, MINIMAP_RADAR_WINDOW_LEFT_ADDR)) {
                                SOE_AT(0xA514);
                                if (r->a < ABS16(r, MINIMAP_RADAR_WINDOW_RIGHT_ADDR)) {
                                    SOE_AT(0xA519);
                                    ABSI16(r, VRAM_SINGLE_TILE_ADDR_QUEUE_ADDR, r->y) = (r->a & 0x001Fu) | ABS16(r,
                                        CELL_COLLISION_FLAGS_ADDR);
                                    r->y += 2u;
                                    if (r->y == 0x0080u) {
                                        SOE_AT(0xA529);
                                        r->y = 0u;
                                    }
                                    SOE_AT(0xA52C);
                                    ABS16(r, VRAM_SINGLE_TILE_RATE_LIMIT_ADDR)--;
                                }
                            }
                        }
                    }
                }
                SOE_AT(0xA52F);
                r->a = RAM16(0x10002u + r->x);
                if (r->a == DP16(r, 0x14u)) {
                    goto at_A56D;
                }
                SOE_AT(0xA537);
                ABSI16(r, VRAM_SINGLE_TILE_DATA_QUEUE_ADDR, r->y) = r->a;
                r->a = ABS16(r, MINIMAP_TARGET_CELL_Y_ADDR);
                if (r->a < ABS16(r, BG2_METATILE_VIEWPORT_TOP_ADDR)) {
                    goto at_A56D;
                }
                SOE_AT(0xA542);
                if (r->a >= ABS16(r, BG2_METATILE_VIEWPORT_BOTTOM_ADDR)) {
                    goto at_A56D;
                }
                SOE_AT(0xA547);
                r->a = ABS16(r, MINIMAP_TARGET_CELL_X_ADDR);
                if (r->a < ABS16(r, BG2_METATILE_VIEWPORT_LEFT_ADDR)) {
                    goto at_A56D;
                }
                SOE_AT(0xA54F);
                if (r->a >= ABS16(r, BG2_METATILE_VIEWPORT_RIGHT_ADDR)) {
                    goto at_A56D;
                }
                SOE_AT(0xA554);
                ABSI16(r, VRAM_SINGLE_TILE_ADDR_QUEUE_ADDR, r->y) = (r->a & 0x001Fu) | ABS16(r, CELL_COLLISION_FLAGS_ADDR) |
                    0x0400u;
                r->y += 2u;
                if (r->y == 0x0080u) {
                    SOE_AT(0xA567);
                    r->y = 0u;
                }
                SOE_AT(0xA56A);
                ABS16(r, VRAM_SINGLE_TILE_RATE_LIMIT_ADDR)--;
                goto at_A56D;
            }
        at_A4B4:
            SOE_AT(0xA4B4);
        at_A56D:
            SOE_AT(0xA56D);
            r->a = (uint16_t)(ABS16(r, MINIMAP_TARGET_CELL_X_ADDR) + 1u);
            soe_cmp16(r, r->a, ABS16(r, MINIMAP_BOUND_MAX_X_ADDR));
            if (r->a == ABS16(r, MINIMAP_BOUND_MAX_X_ADDR)) {
                SOE_AT(0xA582);
                r->a = (uint16_t)(ABS16(r, MINIMAP_TARGET_CELL_Y_ADDR) + 1u);
                if (r->a == ABS16(r, MINIMAP_BOUND_MAX_Y_ADDR)) {
                    break;
                }
                SOE_AT(0xA58B);
                ABS16(r, MINIMAP_TARGET_CELL_Y_ADDR) = r->a;
                ABS16(r, MINIMAP_TARGET_CELL_X_ADDR) = ABS16(r, MINIMAP_BOUND_ORIGIN_X_ADDR);
                r->a = (uint16_t)(ABS16(r, MINIMAP_SCREEN_DEST_OFFSET_ADDR) + ABS16(r, ROOM_TILE_WIDTH_ADDR));
                ABS16(r, MINIMAP_SCREEN_DEST_OFFSET_ADDR) = r->a;
                DP16(r, 0xADu) = r->a;
                soe_carry(r, false);
                r->a = soe_adc16(r, ABS16(r, CELL_COLLISION_FLAGS_ADDR), 0x0020u);
                r->a &= 0x03FFu;
                ABS16(r, CELL_COLLISION_FLAGS_ADDR) = r->a;
                soe_nz16(r, r->a);
            } else {
                SOE_AT(0xA576);
                ABS16(r, MINIMAP_TARGET_CELL_X_ADDR) = r->a;
                r->a = (uint16_t)(DP16(r, 0xADu) + 2u);
                DP16(r, 0xADu) = r->a;
                soe_nz16(r, r->a);
            }
        }
        SOE_AT(0xA5B0);
        DP16(r, 0xB0u) = 0u;
        ABS16(r, VRAM_SINGLE_TILE_QUEUE_TAIL_ADDR) = r->y;
        ABS16(r, VRAM_DMA_LOCK_ADDR)--;
        soe_nz16(r, ABS16(r, VRAM_DMA_LOCK_ADDR));
        soe_carry(r, false);
        return;
    }
    SOE_AT(0xA4AA);
    soe_carry(r, false);
}
