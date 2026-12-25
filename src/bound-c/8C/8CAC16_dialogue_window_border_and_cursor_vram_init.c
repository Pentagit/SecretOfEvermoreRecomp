/*
 * $8C:AC16 dialogue_window_border_and_cursor_vram_init, RTL, 16-bit A, 16-bit X and Y.
 * Dialogue window border and cursor VRAM pattern uploader.
 *
 * Uploads dialogue window frame border tiles, font palette, and cursor sprites to VRAM based on active style index
 * `$0B17`. Reads Bank `$C4` addresses from tables `$8C:AC74` and `$8C:AC5E`, uploads 8 bytes of palette data to VRAM
 * `$0004` via `$80:85FA`, transfers 160 bytes of window border patterns to VRAM `$0B80` via `$80:8650`, and stages 16
 * bytes of cursor sprite graphics at VRAM `$1F40`.
 *
 * Drafted from the asm by tools/c-to-rom/draft.mts; the description is the knowledge entry's (confirmed).
 */
#include "soe.h"
#include "soe_ram.h"

void cgram_palette_dma_enqueue_or_immediate_bind(soe_regs r);   /* $80:85FA */
void vram_dma_upload_tile_block_bind(soe_regs r);   /* $80:8650 */

SOE_ENTRY_DB(dialogue_window_border_and_cursor_vram_init, 0x8085FA)

SOE_BIND(dialogue_window_border_and_cursor_vram_init, 0x8CAC16, RTL)
{
    SOE_AT(0xAC16);
    r->x = ABS16(r, NEW_GAME_INIT_FLAG_ADDR);
    SOE_LOAD(0xAC16, r->x);
    DP16(r, 0x26u) = ROM16(0x8CAC74u + r->x);
    DP16(r, 0x28u) = 0x00C4u;
    DP16(r, 0x2Eu) = 4u;
    r->a = 4u;
    r->x = 8u;
    soe_nz16(r, r->x);
    cgram_palette_dma_enqueue_or_immediate_bind(soe_pass(r));
    r->x = ABS16(r, NEW_GAME_INIT_FLAG_ADDR);
    SOE_LOAD(0xAC30, r->x);
    DP16(r, 0x26u) = ROM16(0x8CAC5Eu + r->x);
    DP16(r, 0x2Eu) = 0x0B80u;
    r->a = 0x0B80u;
    r->x = 0x00A0u;
    soe_nz16(r, r->x);
    vram_dma_upload_tile_block_bind(soe_pass(r));
    r->x = ABS16(r, NEW_GAME_INIT_FLAG_ADDR);
    SOE_LOAD(0xAC45, r->x);
    soe_carry(r, false);
    r->a = soe_adc16(r, ROM16(0x8CAC5Eu + r->x), 0x0060u);
    DP16(r, 0x26u) = r->a;
    DP16(r, 0x2Eu) = 0x1F40u;
    r->a = 0x1F40u;
    r->x = 0x0010u;
    soe_nz16(r, r->x);
    vram_dma_upload_tile_block_bind(soe_pass(r));
}
