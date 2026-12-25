/*
 * $90:A5D0 minimap_cell_stride_and_palette_calc (knowledge/routines/minimap_cell_stride_and_palette_calc.md), RTS.
 *
 * Computes minimap screen buffer destination offset and extracts palette bits.
 * Sets up hardware multiplier for Y * map_width, derives target bounding box ($0FB8..$0FC0),
 * screen buffer address in $0FB6 / DP $AD, extracts palette bits (attr & 0x1F00) >> 3 into $0FB4,
 * and flags DMA commit trigger at $0FC2.
 */

#include "soe.h"
#include "soe_ram.h"

#define RDMPYL      0x4216u
#define WRMPYA      0x4202u

/* The body is a draft (tools/c-to-rom/draft.mts --replace): the hand-written one was off where the recordings do not go
 * (the recomp's bind check: registers, flags or clocks). */
SOE_BIND(minimap_cell_stride_and_palette_calc, 0x90A5D0, RTS)
{
    uint16_t io_value;
    uint16_t saved_y;
    uint16_t io_value_2;
    uint16_t before;

    SOE_AT(0xA5D0);
    soe_db_write16(r, WRMPYA, (r->a & 0x00FFu) | 0x0500u);
    DP16(r, 0xB1u) = DP16(r, 0x8Cu);
    r->a = (uint16_t)((r->x << 1) + ABS16(r, ROOM_OBJECTS_TABLE_STREAM_PTR_ADDR) + ((r->x & 0x8000u) != 0 ? 1 : 0));
    r->y = r->a;
    SOE_LOAD(0xA5E2, r->y);
    io_value = soe_db_read16(r, RDMPYL);
    r->y = (uint16_t)(LONG16(SOE_DPPTR(r, 0x8Bu) + r->y) + io_value + 1u);
    saved_y = r->y;
    SOE_PUSH(0xA5EA, saved_y);
    r->y++;
    r->a = LONG16(SOE_DPPTR(r, 0xAAu) + r->y) & 0x00FFu;
    ABS16(r, MINIMAP_BOUND_ORIGIN_X_ADDR) = r->a;
    ABS16(r, MINIMAP_TARGET_CELL_X_ADDR) = r->a;
    r->y++;
    r->a = LONG16(SOE_DPPTR(r, 0xAAu) + r->y) & 0x00FFu;
    ABS16(r, MINIMAP_TARGET_CELL_Y_ADDR) = r->a;
    soe_db_write16(r, WRMPYA, (uint16_t)((r->a << 8 | r->a >> 8) | ABS16(r, ROOM_METATILE_WIDTH_ADDR)));
    r->y++;
    r->y = LONG16(SOE_DPPTR(r, 0xAAu) + r->y);
    SOE_LOAD(0xA60A, r->y);
    ABS16(r, MINIMAP_BOUND_MAX_X_ADDR) = (uint16_t)((LONG16(SOE_DPPTR(r, 0xAAu) + r->y) & 0x00FFu) + ABS16(r,
        MINIMAP_TARGET_CELL_X_ADDR));
    r->y++;
    ABS16(r, MINIMAP_BOUND_MAX_Y_ADDR) = (uint16_t)((LONG16(SOE_DPPTR(r, 0xAAu) + r->y) & 0x00FFu) + ABS16(r,
        MINIMAP_TARGET_CELL_Y_ADDR));
    DP16(r, 0xB0u) = (uint16_t)(r->y + DP16(r, 0xAAu) + 1u);
    DP16(r, 0xAEu) = 0x7F00u;
    io_value_2 = soe_db_read16(r, RDMPYL);
    soe_carry(r, false);
    r->a = soe_adc16(r, ABS16(r, MINIMAP_TARGET_CELL_X_ADDR), io_value_2);
    r->a = (uint16_t)(r->a << 1);
    DP16(r, 0xADu) = r->a;
    ABS16(r, MINIMAP_SCREEN_DEST_OFFSET_ADDR) = r->a;
    r->a = (ABS16(r, MINIMAP_TARGET_CELL_X_ADDR + 1u) & 0x1F00u) >> 2;
    before = r->a;
    ABS16(r, CELL_COLLISION_FLAGS_ADDR) = before >> 1;
    ABS16(r, MINIMAP_VRAM_DMA_TRIGGER_ADDR) = 1u;
    r->a = 1u;
    r->y = saved_y;
    soe_nz16(r, r->y);
    soe_carry(r, (before & 1u) != 0);
}
