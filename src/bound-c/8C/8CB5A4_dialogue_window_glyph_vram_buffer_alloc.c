/*
 * $8C:B5A4 dialogue_window_glyph_vram_buffer_alloc (knowledge/routines/dialogue_window_glyph_vram_buffer_alloc.md), RTL.
 *
 * Computes the tile slot offset in $7F:C800 for a dialogue window glyph (unless bit 0 of +$2A,Y is set),
 * writes $E572 there, sets DP $26/$28/$2E, X = 2, and tail-calls vram_dma_upload_tile_block ($80:8650).
 */

#include "soe.h"
#include "soe_ram.h"

#define RDMPYL      0x4216u
#define WRMPYA      0x4202u

void vram_dma_upload_tile_block_bind(soe_regs r);

/* The body is a draft (tools/c-to-rom/draft.mts --replace): the hand-written one was off where the recordings do not go
 * (the recomp's bind check: registers, flags or clocks). */
SOE_BIND(dialogue_window_glyph_vram_buffer_alloc, 0x8CB5A4, RTL)
{
    uint16_t io_value;

    SOE_AT(0xB5A4);
    r->a = ABSI16(r, 0x002Au, r->y);
    r->p = (uint8_t)((r->p & ~SOE_N) | ((int16_t)r->a < 0 ? SOE_N : 0));
    soe_bit_imm(r, r->a, 1u);
    if ((r->a & 1u) == 0) {
        SOE_AT(0xB5AD);
        soe_db_write16(r, WRMPYA, (uint16_t)((ABSI16(r, 0x0014u, r->y) + ABSI16(r, 0x001Eu, r->y)) | 0x2000u));
        soe_carry(r, false);
        r->a = soe_adc16(r, ABSI16(r, 0x0016u, r->y), ABSI16(r, 0x001Cu, r->y));
        io_value = soe_db_read16(r, RDMPYL);
        r->a = soe_adc16(r, r->a, io_value);
        r->a = (uint16_t)(r->a + 0xFFFEu + (r->p & SOE_C));
        DP16(r, 0x12u) = r->a;
        r->x = (uint16_t)(r->a << 1);
        SOE_LOAD(0xB5CA, r->x);
        RAM16(SHADOW_TILEMAP_BUF_ADDR + r->x) = 0xE572u;
        DP16(r, 0x26u) = (uint16_t)(r->x + 0xC800u);
        DP16(r, 0x28u) = 0x007Fu;
        soe_carry(r, false);
        r->a = soe_adc16(r, DP16(r, 0x12u), 0x0800u);
        DP16(r, 0x2Eu) = r->a;
        r->x = 2u;
        soe_nz16(r, r->x);
        vram_dma_upload_tile_block_bind(soe_pass(r));
        return;
    }
    SOE_AT(0xB5AC);
}
