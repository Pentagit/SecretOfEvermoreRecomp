/*
 * $90:9B8E hblank_scanline_window_bounds_type_b, RTS, 16-bit A, 16-bit X and Y.
 * Calculate raster window scanline bounding coordinates variant B.
 *
 * Window border HDMA raster calculator variant B (counterpart to `$90:9B75`). Calls `func_909BA7` (`$90:9BA7`), sets
 * horizontal start `$010E = <$59` and width `$0112 = <$12`, sets vertical start `$0110 = <$5B - 1` and height `$0114 =
 * <$14`.
 *
 * Drafted from the asm by tools/c-to-rom/draft.mts; the description is the knowledge entry's (confirmed).
 */
#include "soe.h"
#include "soe_ram.h"

void room_tilemap_bg1_h_scroll_matrix_stream_bind(soe_regs r);   /* $90:9BA7 */

SOE_ENTRY_DB(hblank_scanline_window_bounds_type_b, 0x909BA7)

SOE_BIND(hblank_scanline_window_bounds_type_b, 0x909B8E, RTS)
{
    SOE_AT(0x9B8E);
    room_tilemap_bg1_h_scroll_matrix_stream_bind(soe_pass(r));
    ABS16(r, PPU_SHADOW_BG1HOFS_ADDR) = DP16(r, 0x59u);
    ABS16(r, PPU_SHADOW_BG2HOFS_ADDR) = DP16(r, 0x12u);
    ABS16(r, PPU_SHADOW_BG1VOFS_ADDR) = (uint16_t)(DP16(r, 0x5Bu) - 1u);
    r->a = DP16(r, 0x14u);
    ABS16(r, PPU_SHADOW_BG2VOFS_ADDR) = r->a;
    soe_nz16(r, r->a);
}
