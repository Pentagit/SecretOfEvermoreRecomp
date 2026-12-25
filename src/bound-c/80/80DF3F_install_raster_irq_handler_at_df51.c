/*
 * $80:DF3F install_raster_irq_handler_at_df51, RTS, 16-bit A, 16-bit X and Y.
 * Split-screen Mode 2 / Mode 7 scanline raster IRQ handlers ($80:DF3F, $80:DF51, $80:DFB4) and landing zone bounding-box
 * check.
 *
 * Contains the two-stage scanline raster IRQ that splits the screen between a PPU Mode 2 (Offset-Per-Tile) sky and a PPU
 * Mode 7 perspective ground plane, followed at `$80:DFFF` by the overworld landing zone bounding-box lookup:
 *
 * Drafted from the asm by tools/c-to-rom/draft.mts; the description is the knowledge entry's (confirmed).
 */
#include "soe.h"
#include "soe_ram.h"

SOE_ENTRY_DB(install_raster_irq_handler_at_df51, 0x808552)

SOE_BIND(install_raster_irq_handler_at_df51, 0x80DF3F, RTS)
{
    SOE_AT(0xDF3F);
    r->p |= SOE_I;
    r->a = 0x0080u;
    r->x = 0xDF51u;
    r->y = 5u;
    soe_nz16(r, r->y);
    soe_call_rtl(0x808552u, r);   /* snes_set_timer_irq_scanline_and_vector */
    r->p &= (uint8_t)~SOE_I;
}
