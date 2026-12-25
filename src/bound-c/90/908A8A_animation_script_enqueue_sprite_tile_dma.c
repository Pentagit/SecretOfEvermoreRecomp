/*
 * $90:8A8A animation_script_enqueue_sprite_tile_dma, RTS, 8-bit A, 16-bit X and Y.
 * Enqueue sprite tile DMA transfer from script bytecode operands.
 *
 * Enqueues sprite tile upload from animation script. Reads source and target descriptors from `[<$5D]` and `[<$5D]+2`,
 * invokes `sprite_tile_vram_dma_enqueue` (`$90:CFB8`), and advances script pointer `<$5D` by 4 bytes.
 *
 * Drafted from the asm by tools/c-to-rom/draft.mts; the description is the knowledge entry's (confirmed).
 */
#include "soe.h"
#include "soe_ram.h"

void sprite_tile_vram_dma_enqueue_bind(soe_regs r);   /* $90:CFB8 */

SOE_BIND(animation_script_enqueue_sprite_tile_dma, 0x908A8A, RTS)
{
    uint16_t saved_y;

    SOE_AT(0x8A8A);
    saved_y = r->y;
    r->a = LONG16(SOE_DPPTR(r, 0x5Du) + 2u);
    r->x = LONG16(SOE_DPPTR(r, 0x5Du) + 0u);
    r->y = 2u;
    soe_nz16(r, r->a);
    r->p &= (uint8_t)~SOE_M;
    sprite_tile_vram_dma_enqueue_bind(soe_pass(r));
    soe_carry(r, false);
    r->a = soe_adc16(r, DP16(r, 0x5Du), 4u);
    SOE_AT(0x8AA1);
    DP16(r, 0x5Du) = r->a;
    r->y = saved_y;
    soe_nz16(r, r->y);
    r->p |= SOE_M;
}
