/*
 * $90:9BFF hblank_color_gradient_dma_setup, RTS, 16-bit A, 16-bit X and Y.
 * Configure HDMA and IRQ timer for raster color gradient effects.
 *
 * Sets HDMA/PPU color gradient scanline parameters. Sets `$0FAC = $001C`, resets `$1516`, initializes scanline control
 * tables at `$1518` and `$153E` via helper `func_909C9E`, sets CGRAM target `$7001` at `$151A`, installs IRQ timer
 * handler at `$90:9C3B` via `func_808552`, and re-enables interrupts (`CLI`).
 *
 * Drafted from the asm by tools/c-to-rom/draft.mts; the description is the knowledge entry's (confirmed).
 */
#include "soe.h"
#include "soe_ram.h"

SOE_ENTRY_DB(hblank_color_gradient_dma_setup, 0x909C9E, 0x808552)

SOE_BIND(hblank_color_gradient_dma_setup, 0x909BFF, RTS)
{
    SOE_AT(0x9BFF);
    ABS16(r, ROOM_PALETTE_GROUP_ID_ADDR) = 0x001Cu;
    ABS16(r, HDMA_DOUBLE_BUFFER_ALIGN_PAD_ADDR) = 0u;
    ABS16(r, HDMA_ACTIVE_BANK_PTR_ADDR) = 0x151Au;
    r->a = 0x151Au;
    soe_nz16(r, r->a);
    soe_call_rts(0x909C9Eu, r);   /* room_lighting_ambient_tint_and_sine_pulsation_tick */
    ABS16(r, HDMA_ACTIVE_BANK_PTR_ADDR) = 0x153Eu;
    r->a = 0x153Eu;
    soe_nz16(r, r->a);
    soe_call_rts(0x909C9Eu, r);   /* room_lighting_ambient_tint_and_sine_pulsation_tick */
    ABS16(r, HDMA_BUFFER_A_ADDR) = 0x7001u;
    r->a = 0x0090u;
    r->x = 0x9C3Bu;
    r->y = 0x7001u;
    soe_nz16(r, r->x);
    soe_call_rtl(0x808552u, r);   /* snes_set_timer_irq_scanline_and_vector */
    r->p &= (uint8_t)~SOE_I;
}
