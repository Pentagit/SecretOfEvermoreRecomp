/*
 * $8C:B743 video_subsystem_hardware_registers_and_ppu_reset, RTL, 16-bit A, 16-bit X and Y.
 * Resets SNES PPU registers, forced blanking, window masks, and VRAM DMA transfer queues during scene transition.
 *
 * Low confidence — Resets SNES PPU registers, forced blanking, window masks, and VRAM DMA transfer queues during scene
 * transitions.
 *
 * Drafted from the asm by tools/c-to-rom/draft.mts; the description is the knowledge entry's (guess).
 */
#include "soe.h"
#include "soe_ram.h"

#define BG12NBA     0x210Bu
#define BG1SC       0x2107u
#define BG2SC       0x2108u
#define BGMODE      0x2105u
#define CGADSUB     0x2131u
#define CGWSEL      0x2130u
#define INIDISP     0x2100u
#define MOSAIC      0x2106u
#define OBSEL       0x2101u
#define TM          0x212Cu
#define TS          0x212Du

void enable_nmi_auto_joypad_bind(soe_regs r);   /* $80:8507 */
void cgram_palette_dma_enqueue_or_immediate_bind(soe_regs r);   /* $80:85FA */
void vram_dma_upload_tile_block_bind(soe_regs r);   /* $80:8650 */

SOE_ENTRY_DB(video_subsystem_hardware_registers_and_ppu_reset, 0x808507, 0x8085FA)

SOE_BIND(video_subsystem_hardware_registers_and_ppu_reset, 0x8CB743, RTL)
{
    SOE_AT(0xB743);
    soe_call_rtl(0x8CC4F6u, r);   /* cutscene_dialogue_queue_reset */
    enable_nmi_auto_joypad_bind(soe_pass(r));
    ABS16(r, PPU_SHADOW_BG1VOFS_ADDR) = 0xFFFFu;
    ABS16(r, PPU_SHADOW_BG2VOFS_ADDR) = 0xFFFFu;
    ABS16(r, PPU_SHADOW_BG3VOFS_ADDR) = 0xFFFFu;
    ABS16(r, PPU_SHADOW_BG1HOFS_ADDR) = 0u;
    ABS16(r, PPU_SHADOW_BG2HOFS_ADDR) = 0u;
    ABS16(r, PPU_SHADOW_BG3HOFS_ADDR) = 0u;
    soe_db_write8(r, INIDISP, 0x8Fu);
    soe_db_write8(r, OBSEL, 3u);
    soe_db_write8(r, BG1SC, 0u);
    soe_db_write8(r, BG2SC, 8u);
    soe_db_write8(r, BG12NBA, 2u);
    soe_db_write8(r, BGMODE, 4u);
    soe_db_write8(r, TM, 0x13u);
    soe_db_write8(r, TS, 2u);
    soe_db_write8(r, CGADSUB, 0x41u);
    soe_db_write8(r, CGWSEL, 2u);
    soe_db_write8(r, MOSAIC, 0u);
    soe_set_a8(r, 2u);
    DP16(r, 0x26u) = 0x2F74u;
    DP16(r, 0x28u) = 0x00C4u;
    DP16(r, 0x2Eu) = 0x0020u;
    r->a = 0x0020u;
    r->x = 0x0080u;
    soe_nz16(r, r->x);
    cgram_palette_dma_enqueue_or_immediate_bind(soe_pass(r));
    DP16(r, 0x26u) = 0x1EA4u;
    DP16(r, 0x28u) = 0x00C4u;
    DP16(r, 0x2Eu) = 0u;
    r->a = 0x00C4u;
    r->x = 8u;
    soe_nz16(r, r->x);
    cgram_palette_dma_enqueue_or_immediate_bind(soe_pass(r));
    DP16(r, 0x26u) = 0x1EECu;
    DP16(r, 0x28u) = 0x00C4u;
    DP16(r, 0x2Eu) = 8u;
    r->a = 8u;
    r->x = 8u;
    soe_nz16(r, r->x);
    cgram_palette_dma_enqueue_or_immediate_bind(soe_pass(r));
    DP16(r, 0x26u) = 0x1EF4u;
    DP16(r, 0x28u) = 0x00C4u;
    DP16(r, 0x2Eu) = 0x1F80u;
    r->a = 0x1F80u;
    r->x = 0x0080u;
    soe_nz16(r, r->x);
    vram_dma_upload_tile_block_bind(soe_pass(r));
    DP16(r, 0x26u) = 0x1F74u;
    DP16(r, 0x28u) = 0x00C4u;
    DP16(r, 0x2Eu) = 0x2000u;
    r->a = 0x2000u;
    r->x = 0x1000u;
    soe_nz16(r, r->x);
    vram_dma_upload_tile_block_bind(soe_pass(r));
    DP16(r, 0x26u) = 0x2FF4u;
    DP16(r, 0x28u) = 0x00C4u;
    DP16(r, 0x2Eu) = 0u;
    DP16(r, 0x30u) = 0u;
    r->a = 0x00C4u;
    r->x = 0x0700u;
    soe_nz16(r, r->x);
    vram_dma_upload_tile_block_bind(soe_pass(r));
}
