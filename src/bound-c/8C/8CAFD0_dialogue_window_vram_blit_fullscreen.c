/*
 * $8C:AFD0 dialogue_window_vram_blit_fullscreen, RTL, 16-bit A, 16-bit X and Y.
 * Dialogue/menu window 1792-byte tilemap VRAM blitter.
 *
 * Blits 1792 bytes (`$0700`, 896 tilemap words = 28x32 tiles) from dialogue staging buffer `$7F:C800` into PPU VRAM
 * address `$0800` using the hardware blitter `$80:8650`.
 *
 * Drafted from the asm by tools/c-to-rom/draft.mts; the description is the knowledge entry's (confirmed).
 */
#include "soe.h"
#include "soe_ram.h"

void vram_dma_upload_tile_block_bind(soe_regs r);   /* $80:8650 */

SOE_BIND(dialogue_window_vram_blit_fullscreen, 0x8CAFD0, RTL)
{
    SOE_AT(0xAFD0);
    DP16(r, 0x26u) = 0xC800u;
    DP16(r, 0x28u) = 0x007Fu;
    DP16(r, 0x2Eu) = 0x0800u;
    r->a = 0x0800u;
    r->x = 0x0700u;
    soe_nz16(r, r->x);
    vram_dma_upload_tile_block_bind(soe_pass(r));
}
