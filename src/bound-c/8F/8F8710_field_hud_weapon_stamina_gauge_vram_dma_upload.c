/* Reconstructed from Secret of Evermore (USA) [$8F8710..$8F87FD].
 * Verification: Gate G1 (reference + fuzzed wram, regs, P).
 */

#include "soe.h"
#include "soe_ram.h"

void vram_dma_upload_tile_block_bind(soe_regs r);   /* $80:8650 */
void cgram_palette_dma_enqueue_or_immediate_bind(soe_regs r);   /* $80:85FA */

static inline void set_nz16(soe_regs r, uint16_t v) {
    r->p = (uint8_t)((r->p & ~(SOE_FLAG_N | SOE_FLAG_Z)) |
                     (v == 0 ? SOE_FLAG_Z : 0) |
                     ((v & 0x8000u) ? SOE_FLAG_N : 0));
}

SOE_ENTRY_DB(field_hud_weapon_stamina_gauge_vram_dma_upload, 0x8085FA)

/* The body is a draft (tools/c-to-rom/draft.mts --replace): the hand-written one was off where the recordings do not go
 * (the recomp's bind check: registers, flags or clocks). */
SOE_BIND(field_hud_weapon_stamina_gauge_vram_dma_upload, 0x8F8710, RTL)
{
    SOE_AT(0x8710);
    DP16(r, 0x26u) = 0x3704u;
    DP16(r, 0x28u) = 0x00C4u;
    DP16(r, 0x2Eu) = 0x1F48u;
    r->a = 0x1F48u;
    r->x = 0x0160u;
    soe_nz16(r, r->x);
    vram_dma_upload_tile_block_bind(soe_pass(r));
    DP16(r, 0x26u) = 0x3864u;
    DP16(r, 0x28u) = 0x00C4u;
    DP16(r, 0x2Eu) = 8u;
    r->a = 8u;
    r->x = 8u;
    soe_nz16(r, r->x);
    cgram_palette_dma_enqueue_or_immediate_bind(soe_pass(r));
    DP16(r, 0x26u) = 0x386Cu;
    DP16(r, 0x28u) = 0x00C4u;
    DP16(r, 0x2Eu) = 0x000Cu;
    r->a = 0x000Cu;
    r->x = 8u;
    soe_nz16(r, r->x);
    cgram_palette_dma_enqueue_or_immediate_bind(soe_pass(r));
    ABS16(r, HUD_BOY_STATUS_WIDGET_ADDR + 2u) = 0x0019u;
    ABS16(r, HUD_DOG_STATUS_WIDGET_ADDR + 2u) = 0x0019u;
    ABS16(r, HUD_BOY_STATUS_WIDGET_ADDR) = 3u;
    ABS16(r, HUD_DOG_STATUS_WIDGET_ADDR) = 0x0013u;
    ABS16(r, HUD_BOY_STATUS_WIDGET_ADDR + 4u) = 0x3A3Eu;
    ABS16(r, HUD_DOG_STATUS_WIDGET_ADDR + 4u) = 0x3A7Eu;
    ABS16(r, HUD_BOY_STATUS_WIDGET_ADDR + 6u) = 0x1F00u;
    ABS16(r, HUD_DOG_STATUS_WIDGET_ADDR + 6u) = 0x1F20u;
    ABS16(r, HUD_BOY_STATUS_WIDGET_ADDR + 0x28u) = 0x2BE9u;
    ABS16(r, HUD_DOG_STATUS_WIDGET_ADDR + 0x28u) = 0x2BE9u;
    ABS16(r, HUD_BOY_STATUS_WIDGET_ADDR + 0x2Au) = 0x2BE9u;
    ABS16(r, HUD_DOG_STATUS_WIDGET_ADDR + 0x2Au) = 0x2BE9u;
    ABS16(r, HUD_BOY_STATUS_WIDGET_ADDR + 0x2Cu) = 0x2BE9u;
    ABS16(r, HUD_DOG_STATUS_WIDGET_ADDR + 0x2Cu) = 0x2BE9u;
    ABS16(r, HUD_BOY_STATUS_WIDGET_ADDR + 0x2Eu) = 0x2BE9u;
    ABS16(r, HUD_DOG_STATUS_WIDGET_ADDR + 0x2Eu) = 0x2BE9u;
    ABS16(r, HUD_BOY_STATUS_WIDGET_ADDR + 0x30u) = 0x2BE9u;
    ABS16(r, HUD_DOG_STATUS_WIDGET_ADDR + 0x30u) = 0x2BE9u;
    ABS16(r, HUD_BOY_STATUS_WIDGET_ADDR + 0x32u) = 0x2BE9u;
    ABS16(r, HUD_DOG_STATUS_WIDGET_ADDR + 0x32u) = 0x2BE9u;
    ABS16(r, HUD_BOY_STATUS_WIDGET_ADDR + 0x34u) = 0x2BE9u;
    ABS16(r, HUD_DOG_STATUS_WIDGET_ADDR + 0x34u) = 0x2BE9u;
    ABS16(r, HUD_BOY_STATUS_WIDGET_ADDR + 0x10u) = 0x2FE0u;
    ABS16(r, HUD_BOY_STATUS_WIDGET_ADDR + 0x12u) = 0x2FE1u;
    ABS16(r, HUD_BOY_STATUS_WIDGET_ADDR + 0x14u) = 0x2FE2u;
    ABS16(r, HUD_BOY_STATUS_WIDGET_ADDR + 0x16u) = 0x2FE3u;
    ABS16(r, HUD_BOY_STATUS_WIDGET_ADDR + 0x0Eu) = 0x6FE0u;
    ABS16(r, HUD_BOY_STATUS_WIDGET_ADDR + 0x0Cu) = 0x6FE1u;
    ABS16(r, HUD_BOY_STATUS_WIDGET_ADDR + 0x0Au) = 0x6FE2u;
    ABS16(r, HUD_BOY_STATUS_WIDGET_ADDR + 8u) = 0x6FE3u;
    ABS16(r, HUD_DOG_STATUS_WIDGET_ADDR + 0x10u) = 0x2FE4u;
    ABS16(r, HUD_DOG_STATUS_WIDGET_ADDR + 0x12u) = 0x2FE5u;
    ABS16(r, HUD_DOG_STATUS_WIDGET_ADDR + 0x14u) = 0x2FE6u;
    ABS16(r, HUD_DOG_STATUS_WIDGET_ADDR + 0x16u) = 0x2FE7u;
    ABS16(r, HUD_DOG_STATUS_WIDGET_ADDR + 0x0Eu) = 0x6FE4u;
    ABS16(r, HUD_DOG_STATUS_WIDGET_ADDR + 0x0Cu) = 0x6FE5u;
    ABS16(r, HUD_DOG_STATUS_WIDGET_ADDR + 0x0Au) = 0x6FE6u;
    ABS16(r, HUD_DOG_STATUS_WIDGET_ADDR + 8u) = 0x6FE7u;
    ABS16(r, HUD_DIRTY_UPDATE_FLAGS_ADDR) = 1u;
    r->a = 1u;
    soe_nz16(r, r->a);
}
