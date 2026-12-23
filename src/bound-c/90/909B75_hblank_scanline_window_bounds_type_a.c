/*
 * $90:9B75 hblank_scanline_window_bounds_type_a
 * (knowledge/routines/hblank_scanline_window_bounds_type_a.md), RTS, 16-bit A, X, Y.
 *
 * Updates the BG1 and BG2 scroll shadow registers ($010E..$0114) from the Mode 7 center
 * offsets computed by room_tilemap_bg1_h_scroll_matrix_stream ($90:9BA7) and camera_x/y ($59/$5B).
 */
#include "soe.h"
#include "soe_ram.h"

void room_tilemap_bg1_h_scroll_matrix_stream_bind(soe_regs r);

#define DP_SCREEN_X 0x12
#define DP_SCREEN_Y 0x14
#define DP_CAMERA_X 0x59
#define DP_CAMERA_Y 0x5B

SOE_BIND(hblank_scanline_window_bounds_type_a, 0x909B75, RTS)
{
    SOE_AT(0x9B75);
    room_tilemap_bg1_h_scroll_matrix_stream_bind(r);

    ABS16(r, PPU_SHADOW_BG1HOFS_ADDR) = DP16(r, DP_SCREEN_X);
    ABS16(r, PPU_SHADOW_BG2HOFS_ADDR) = DP16(r, DP_CAMERA_X);
    ABS16(r, PPU_SHADOW_BG1VOFS_ADDR) = DP16(r, DP_SCREEN_Y);
    uint16_t bg2y = (uint16_t)(DP16(r, DP_CAMERA_Y) - 1u);
    ABS16(r, PPU_SHADOW_BG2VOFS_ADDR) = bg2y;

    r->a = bg2y;
    soe_nz16(r, bg2y);
}
