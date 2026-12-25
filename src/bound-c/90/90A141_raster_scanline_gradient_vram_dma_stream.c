/*
 * $90:A141 raster_scanline_gradient_vram_dma_stream, RTL, 16-bit A, 16-bit X and Y.
 * Raster IRQ scanline gradient attribute streamer to VRAM.
 *
 * Streams scanline background palette and tile attribute gradients into VRAM during horizontal raster IRQ splits,
 * enabling dynamic atmospheric sky shading.
 *
 * Drafted from the asm by tools/c-to-rom/draft.mts; the description is the knowledge entry's (confirmed).
 */
#include "soe.h"
#include "soe_ram.h"

void vram_dma_upload_tile_block_bind(soe_regs r);   /* $80:8650 */

SOE_OWN_DB(raster_scanline_gradient_vram_dma_stream)

SOE_BIND(raster_scanline_gradient_vram_dma_stream, 0x90A141, RTL)
{
    uint8_t caller_db;
    uint16_t saved_x;
    uint16_t before;

    SOE_AT(0xA141);
    caller_db = r->db;
    r->db = 0x7Eu;
    r->x = 0u;
    soe_nz16(r, r->x);
    for (;;) {
        SOE_AT_LOOP(0xA1AD, r);
        soe_cmp16(r, r->x, RAM16(ACTIVE_ANIM_CHANNELS_ADDR));
        if (r->x == RAM16(ACTIVE_ANIM_CHANNELS_ADDR)) {
            SOE_AT(0xA1B2);
            r->db = caller_db;
            soe_nz8(r, caller_db);
            return;
        }
        SOE_AT(0xA14D);
        saved_x = r->x;
        SOE_PUSH(0xA14D, saved_x);
        r->y = (uint16_t)(((r->x << 1) + 1u) << 1);
        SOE_LOAD(0xA152, r->y);
        r->a = RAM16(MAP_ANIM_FRAMES_ADDR + r->x) & 0x00FFu;
        DP16(r, 0x12u) = r->a;
        r->a = (uint16_t)((r->a << 1) + DP16(r, 0x12u) + ((r->a & 0x8000u) != 0 ? 1 : 0) + LONG16(SOE_DPPTR(r, 0xA7u) + r->y) +
            1u);
        r->y = r->a;
        SOE_LOAD(0xA161, r->y);
        r->a = LONG16(SOE_DPPTR(r, 0xA7u) + r->y);
        DP16(r, 0x12u) = r->a;
        r->x = (uint16_t)((r->a << 1) + DP16(r, 0x12u) + ((r->a & 0x8000u) != 0 ? 1 : 0));
        DP16(r, 0x27u) = ROM16(0xEE0001u + r->x);
        DP16(r, 0x26u) = (uint16_t)(ROM16(0xEE0000u + r->x) + 1u);
        soe_carry(r, false);
        r->a = soe_adc16(r, saved_x, RAM16(ANIM_TILE_VRAM_BASE_ADDR));
        r->a = (uint16_t)(r->a << 5);
        DP16(r, 0x12u) = r->a;
        DP16(r, 0x2Eu) = r->a & 0x00E0u;
        r->a = DP16(r, 0x12u);
        before = r->a;
        r->a = (before << 1) & 0xFE00u;
        DP16(r, 0x2Eu) |= r->a;
        r->x = 0x0040u;
        soe_nz16(r, r->x);
        soe_carry(r, (before & 0x8000u) != 0);
        vram_dma_upload_tile_block_bind(soe_pass(r));
        r->a = soe_adc16(r, DP16(r, 0x26u), 0x0040u);
        DP16(r, 0x26u) = r->a;
        DP16(r, 0x2Eu) |= 0x0100u;
        r->a = 0x0100u;
        r->x = 0x0040u;
        soe_nz16(r, r->x);
        vram_dma_upload_tile_block_bind(soe_pass(r));
        r->x = (uint16_t)(saved_x + 1u);
        soe_nz16(r, r->x);
    }
}
