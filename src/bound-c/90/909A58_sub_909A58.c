/*
 * Routine: sub_909A58 ($90:9A58) and VRAM DMA streaming helpers ($90:999C, $90:99CE, $90:99FB).
 * Graphics/VRAM DMA queue: enqueues tilemap row / column updates into deferred DMA queue at $013D.
 */

#include "soe.h"
#include "soe_ram.h"

#define RDMPYL      0x4216u
#define WRMPYA      0x4202u

/* The body is a draft (tools/c-to-rom/draft.mts --replace): the hand-written one was off where the recordings do not go
 * (the recomp's bind check: registers, flags or clocks). */
SOE_BIND(sub_909A58, 0x909A58, RTS)
{
    SOE_AT(0x9A58);
    r->x = ABS16(r, VRAM_DMA_QUEUE_CURSOR_ADDR);
    ABSI16(r, VRAM_DMA_QUEUE_ADDR + 4u, r->x) = r->a | DP16(r, 0x04u);
    ABSI16(r, VRAM_DMA_QUEUE_ADDR, r->x) = r->y;
    ABSI16(r, VRAM_DMA_QUEUE_ADDR + 2u, r->x) = 9u;
    ABSI16(r, VRAM_DMA_QUEUE_ADDR + 1u, r->x) = DP16(r, 0x2Eu);
    ABSI16(r, VRAM_DMA_QUEUE_ADDR + 6u, r->x) = 0x0040u;
    soe_carry(r, false);
    r->a = soe_adc16(r, r->x, 8u);
    r->a &= 0x01FFu;
    ABS16(r, VRAM_DMA_QUEUE_CURSOR_ADDR) = r->a;
    soe_nz16(r, r->a);
}

/* STA $0000,y on a ring buffer [$2E, $30) under the caller's DB, Y stepping by 2 and wrapping from $30 to $2E: with DB a
 * system bank, the low WRAM mirror when the ring ends at or below $2000 and Y reaches its end exactly. */
SOE_DB_GATE(sub_9099CE) {
    const uint16_t lo = DP16(r, 0x2Eu), hi = DP16(r, 0x30u);
    return !(r->db & 0x40u) && lo < hi && hi <= 0x2000u && r->y < hi && !((hi - r->y) & 1u) && !((hi - lo) & 1u);
}

SOE_BIND(sub_9099CE, 0x9099CE, RTS) {
    uint32_t ptr_26 = SOE_DPPTR(r, 0x26u);
    while (1) {
        SOE_AT(0x99CE);
        SOE_PUSH(0x99D2, r->y);
        uint16_t tile_idx = LONG16(0x7F0000u | r->x);
        uint16_t word = LONG16(ptr_26 + tile_idx);
        ABS16(r, r->y) = word;
        uint16_t d12 = (uint16_t)(DP16(r, 0x12u) - 1u);
        DP16(r, 0x12u) = d12;
        soe_nz16(r, d12);
        if (d12 == 0u) break;
        r->x = (uint16_t)(r->x + 2u);
        r->y = (uint16_t)(r->y + 2u);
        soe_cmp16(r, r->y, DP16(r, 0x30u));
        if (r->y == DP16(r, 0x30u)) {
            SOE_AT(0x99E6);
            r->y = DP16(r, 0x2Eu);
            soe_nz16(r, r->y);
        }
    }
    SOE_AT(0x99EA);
    uint16_t a = (uint16_t)((DP16(r, 0x02u) & 0x001Fu) << 5);
    r->a = a;
    r->y = 0x0080u;
    sub_909A58_bind(r);
}

SOE_ENTRY_DB(room_tilemap_layer2_parallax_offset_calc, 0x9099CE)

/* The body is a draft (tools/c-to-rom/draft.mts --replace): the hand-written one was off where the recordings do not go
 * (the recomp's bind check: registers, flags or clocks). */
SOE_BIND(room_tilemap_layer2_parallax_offset_calc, 0x90999C, RTS)
{
    uint16_t io_value;
    uint16_t before;
    uint16_t before_2;

    SOE_AT(0x999C);
    r->a = DP16(r, 0x48u);
    r->x = DP16(r, 0x0Cu);
    soe_nz16(r, r->x);
    if (r->x == 0) {
        SOE_AT(0x999B);
        return;
    }
    SOE_AT(0x99A2);
    if (!(r->p & SOE_N)) {
        SOE_AT(0x99A4);
        r->a = (uint16_t)(r->a + 0x000Eu);
    }
    SOE_AT(0x99A8);
    DP16(r, 0x02u) = r->a;
    soe_db_write16(r, WRMPYA, (uint16_t)((r->a << 8 | r->a >> 8) | ABS16(r, ROOM_METATILE_WIDTH_ADDR)));
    io_value = soe_db_read16(r, RDMPYL);
    r->a = (uint16_t)(DP16(r, 0x46u) + io_value);
    before = r->a;
    DP16(r, 0x30u) = (uint16_t)(DP16(r, 0x2Eu) + 0x0040u + ((before & 0x8000u) != 0 ? 1 : 0));
    r->a = DP16(r, 0x46u) & 0x001Fu;
    before_2 = r->a;
    soe_carry(r, (before_2 & 0x8000u) != 0);
    r->a = soe_adc16(r, (uint16_t)(before_2 << 1), DP16(r, 0x2Eu));
    r->y = r->a;
    r->a = ABS16(r, ROOM_PALETTE_GROUP_ID_ADDR);
    DP16(r, 0x12u) = r->a;
    r->x = (uint16_t)(before << 1);
    soe_nz16(r, r->a);
    soe_call_rts(0x9099CEu, r);   /* sub_9099CE */
}

/* The body is a draft (tools/c-to-rom/draft.mts --replace): the hand-written one was off where the recordings do not go
 * (the recomp's bind check: registers, flags or clocks). */
SOE_BIND(room_collision_word_fetch_at_pixel_coords, 0x9099FB, RTS)
{
    uint16_t io_value;
    uint16_t before;
    uint16_t before_2;
    uint16_t saved_y;

    SOE_AT(0x99FB);
    r->a = DP16(r, 0x46u);
    r->x = DP16(r, 0x0Au);
    soe_nz16(r, r->x);
    if (r->x == 0) {
        SOE_AT(0x99FA);
        return;
    }
    SOE_AT(0x9A01);
    if (!(r->p & SOE_N)) {
        SOE_AT(0x9A03);
        r->a = (uint16_t)(r->a + ABS16(r, ROOM_PALETTE_GROUP_ID_ADDR) - 1u);
    }
    SOE_AT(0x9A08);
    DP16(r, 0x02u) = r->a;
    soe_db_write16(r, WRMPYA, (uint16_t)((DP16(r, 0x48u) << 8 | DP16(r, 0x48u) >> 8) | ABS16(r, ROOM_METATILE_WIDTH_ADDR)));
    io_value = soe_db_read16(r, RDMPYL);
    r->a = (uint16_t)(DP16(r, 0x02u) + io_value);
    before = r->a;
    r->x = (uint16_t)(before << 1);
    SOE_LOAD(0x9A1A, r->x);
    DP16(r, 0x30u) = (uint16_t)(DP16(r, 0x2Eu) + 0x0040u + ((before & 0x8000u) != 0 ? 1 : 0));
    r->a = DP16(r, 0x48u) & 0x001Fu;
    before_2 = r->a;
    soe_carry(r, (before_2 & 0x8000u) != 0);
    r->a = soe_adc16(r, (uint16_t)(before_2 << 1), DP16(r, 0x2Eu));
    DP16(r, 0x12u) = 0x000Fu;
    r->y = r->a;
    r->a = 0x000Fu;
    soe_nz16(r, r->a);
    for (;;) {
        SOE_AT_LOOP(0x9A30, r);
        saved_y = r->y;
        SOE_PUSH(0x9A34, saved_y);
        r->y = RAM16(ROOM_METATILE_GRID_ADDR + r->x);
        SOE_LOAD(0x9A35, r->y);
        ABSI16(r, DIRECT_PAGE_BLOCK_ADDR, saved_y) = LONG16(SOE_DPPTR(r, 0x26u) + r->y);
        DP16(r, 0x12u)--;
        r->y = saved_y;
        if (DP16(r, 0x12u) == 0) {
            SOE_AT(0x9A50);
            r->a = DP16(r, 0x02u) & 0x001Fu;
            r->y = 0x0081u;
            soe_nz16(r, r->y);
            sub_909A58_bind(soe_pass(r));
            return;
        }
        SOE_AT(0x9A40);
        soe_carry(r, false);
        r->a = soe_adc16(r, r->x, ABS16(r, ROOM_TILE_WIDTH_ADDR));
        r->x = r->a;
        SOE_LOAD(0x9A45, r->x);
        r->y += 2u;
        soe_cmp16(r, r->y, DP16(r, 0x30u));
        if (r->y == DP16(r, 0x30u)) {
            SOE_AT(0x9A4C);
            r->y = DP16(r, 0x2Eu);
            soe_nz16(r, r->y);
        }
    }
}
