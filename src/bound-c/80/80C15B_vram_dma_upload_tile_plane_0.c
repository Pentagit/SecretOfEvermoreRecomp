/*
 * $80:C15B vram_dma_upload_tile_plane_0, RTS, 16-bit A, 16-bit X and Y.
 * Upload 16KB tile pattern block to VRAM Plane 0 via DMA.
 *
 * Transfers 16KB (`$4000` bytes) from source into VRAM address `$0000` (plane 0) via `func_80DD1C` (`$80:DD1C`).
 *
 * Drafted from the asm by tools/c-to-rom/draft.mts; the description is the knowledge entry's (confirmed).
 */
#include "soe.h"
#include "soe_ram.h"

void vram_high_byte_dma_stream_ch5_bind(soe_regs r);   /* $80:DD1C */

SOE_ENTRY_DB(vram_dma_upload_tile_plane_0, 0x80DD1C)

SOE_BIND(vram_dma_upload_tile_plane_0, 0x80C15B, RTS)
{
    SOE_AT(0xC15B);
    DP16(r, 0x2Eu) = 0u;
    r->x = 0x4000u;
    soe_nz16(r, r->x);
    vram_high_byte_dma_stream_ch5_bind(soe_pass(r));
}
