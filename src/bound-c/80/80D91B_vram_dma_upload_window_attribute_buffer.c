/*
 * $80:D91B vram_dma_upload_window_attribute_buffer, RTS, 16-bit A, 16-bit X and Y.
 * DMA 128-byte Mode 2 OPT sky scroll table from WRAM $7E:2010..$7E:208F to VRAM $6400.
 *
 * Transfers the 128-byte (`$0080`) PPU Mode 2 Offset-Per-Tile (OPT) table from WRAM `$7E:2010..$7E:208F` to VRAM word
 * `$6400` (`BG3SC = $64` in `$80:DF51`) via `vram_dma_upload_tile_block` (`$80:8650`): - `$7E:2010..$7E:204F` (64 zero
 * bytes): Row 0 of `BG3` (horizontal OPT offsets = 0). - `$7E:2050..$7E:208F` (64 bytes populated by `$80:CFA9` from
 * `$80:E293,X + $14C8`): Row 1 of `BG3` (vertical OPT offsets shearing the 32 columns of the Mode 2 sky layer during
 * banked turns).
 *
 * Drafted from the asm by tools/c-to-rom/draft.mts; the description is the knowledge entry's (confirmed).
 */
#include "soe.h"
#include "soe_ram.h"

void vram_dma_upload_tile_block_bind(soe_regs r);   /* $80:8650 */

SOE_BIND(vram_dma_upload_window_attribute_buffer, 0x80D91B, RTS)
{
    SOE_AT(0xD91B);
    DP16(r, 0x26u) = 0x2010u;
    DP16(r, 0x28u) = 0x007Eu;
    DP16(r, 0x2Eu) = 0x6400u;
    r->a = 0x007Eu;
    r->x = 0x0080u;
    soe_nz16(r, r->x);
    vram_dma_upload_tile_block_bind(soe_pass(r));
}
