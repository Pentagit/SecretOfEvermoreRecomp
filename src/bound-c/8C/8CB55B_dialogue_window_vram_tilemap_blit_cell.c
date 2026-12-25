/*
 * $8C:B55B dialogue_window_vram_tilemap_blit_cell, RTL, 16-bit A, 16-bit X and Y.
 * Blit tile cell word to dialogue window tilemap in VRAM via DMA.
 *
 * Blits a 2-byte tile cell to the dialogue window tilemap in VRAM. Calculates VRAM address from window position `+$14,Y`
 * and line offsets, writes tile word `$27E8` into buffer `$7F:C800,X`, and uploads 2 bytes via DMA to VRAM `$0800` via
 * `vram_dma_upload_tile_block` (`$80:8650`).
 *
 * Drafted from the asm by tools/c-to-rom/draft.mts; the description is the knowledge entry's (confirmed).
 */
#include "soe.h"
#include "soe_ram.h"

#define RDMPYL      0x4216u
#define WRMPYA      0x4202u

void vram_dma_upload_tile_block_bind(soe_regs r);   /* $80:8650 */

SOE_BIND(dialogue_window_vram_tilemap_blit_cell, 0x8CB55B, RTL)
{
    uint16_t io_value;

    SOE_AT(0xB55B);
    r->a = ABSI16(r, 0x002Au, r->y);
    r->p = (uint8_t)((r->p & ~SOE_N) | ((int16_t)r->a < 0 ? SOE_N : 0));
    soe_bit_imm(r, r->a, 1u);
    if ((r->a & 1u) == 0) {
        SOE_AT(0xB564);
        soe_db_write16(r, WRMPYA, (uint16_t)((ABSI16(r, 0x0014u, r->y) + ABSI16(r, 0x001Eu, r->y)) | 0x2000u));
        soe_carry(r, false);
        r->a = soe_adc16(r, ABSI16(r, 0x0016u, r->y), ABSI16(r, 0x001Cu, r->y));
        io_value = soe_db_read16(r, RDMPYL);
        r->a = soe_adc16(r, r->a, io_value);
        r->a = (uint16_t)(r->a + 0xFFFEu + (r->p & SOE_C));
        DP16(r, 0x12u) = r->a;
        r->x = (uint16_t)(r->a << 1);
        SOE_LOAD(0xB581, r->x);
        RAM16(SHADOW_TILEMAP_BUF_ADDR + r->x) = 0x27E8u;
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
    SOE_AT(0xB563);
}
