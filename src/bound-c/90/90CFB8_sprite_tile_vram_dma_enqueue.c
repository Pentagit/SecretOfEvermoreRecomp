/*
 * $90:CFB8 sprite_tile_vram_dma_enqueue (knowledge/routines/sprite_tile_vram_dma_enqueue.md), RTL, 16-bit A, X, Y.
 *
 * Sets up a palette DMA transfer from bank $90 using $80:85FA while preserving X, Y, and DB.
 */

#include "soe.h"
#include "soe_ram.h"

void cgram_palette_dma_enqueue_or_immediate_bind(soe_regs r);

SOE_OWN_DB(sprite_tile_vram_dma_enqueue)

/* The body is a draft (tools/c-to-rom/draft.mts --replace): the hand-written one was off where the recordings do not go
 * (the recomp's bind check: registers, flags or clocks). */
SOE_BIND(sprite_tile_vram_dma_enqueue, 0x90CFB8, RTL)
{
    uint16_t saved_x;
    uint16_t saved_y;
    uint8_t caller_db;

    SOE_AT(0xCFB8);
    saved_x = r->x;
    saved_y = r->y;
    r->y = 0x010Fu;
    SOE_AT(0xCFC1);
    caller_db = r->db;
    r->db = 0x90u;
    DP16(r, 0x26u) = r->a;
    r->a = r->y >> 8;
    DP16(r, 0x2Eu) = r->a;
    DP16(r, 0x26u) = (uint16_t)((r->a << 1) + DP16(r, 0x26u) + ((r->a & 0x8000u) != 0 ? 1 : 0));
    DP16(r, 0x28u) = 0x0090u;
    soe_carry(r, ((r->x << 2) & 0x8000u) != 0);
    r->a = soe_adc16(r, (uint16_t)(r->x << 3), 0x0080u);
    r->a = soe_adc16(r, r->a, DP16(r, 0x2Eu));
    DP16(r, 0x2Eu) = r->a;
    r->a = (uint16_t)((r->y & 0x00FFu) << 1);
    r->x = r->a;
    soe_nz16(r, r->x);
    soe_carry(r, false);
    cgram_palette_dma_enqueue_or_immediate_bind(soe_pass(r));
    r->db = caller_db;
    r->x = saved_x;
    r->y = saved_y;
    soe_nz16(r, r->x);
}
