/*
 * $80:C16D vram_dma_upload_tile_plane_1, RTS, 16-bit A, 16-bit X and Y.
 * Upload 16KB tile pattern block to VRAM Plane 1 via DMA.
 *
 * Transfers 16KB (`$4000` bytes) from source into VRAM address `$0000` (plane 1) via `func_80DD47` (`$80:DD47`).
 *
 * Drafted from the asm by tools/c-to-rom/draft.mts; the description is the knowledge entry's (confirmed).
 */
#include "soe.h"
#include "soe_ram.h"

void vram_dma_channel_5_upload_16kb_bind(soe_regs r);   /* $80:DD47 */

SOE_ENTRY_DB(vram_dma_upload_tile_plane_1, 0x80DD47)

SOE_BIND(vram_dma_upload_tile_plane_1, 0x80C16D, RTS)
{
    SOE_AT(0xC16D);
    DP16(r, 0x2Eu) = 0u;
    r->x = 0x4000u;
    soe_nz16(r, r->x);
    vram_dma_channel_5_upload_16kb_bind(soe_pass(r));
}
