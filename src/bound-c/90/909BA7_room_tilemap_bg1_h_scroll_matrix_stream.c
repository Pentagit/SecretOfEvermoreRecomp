/*
 * $90:9BA7 room_tilemap_bg1_h_scroll_matrix_stream (knowledge/routines/room_tilemap_bg1_h_scroll_matrix_stream.md),
 * RTS, 16-bit A, X, Y on entry and exit (8-bit A inside).
 *
 * Computes the Mode 7 screen center offset from camera_x/camera_y ($59/$5B), room world origin
 * ($7E:2417/$7E:2419), subpixel accumulator ($00:0F38), and zoom scale ($7E:22FA/$7E:22FB) via
 * M7A/M7B/MPYM ($211B/$211C/$2135), writing the screen coordinates to DP $12 and $14.
 */
#include "soe.h"
#include "soe_ram.h"

#define DP_CAMERA_X   0x59
#define DP_CAMERA_Y   0x5B
#define DP_SCREEN_X   0x12
#define DP_SCREEN_Y   0x14

#define REG_M7A       0x00211Bu
#define REG_M7B       0x00211Cu
#define REG_MPYM      0x002135u

SOE_BIND(room_tilemap_bg1_h_scroll_matrix_stream, 0x909BA7, RTS)
{
    SOE_AT(0x9BA7);
    uint16_t dx = (uint16_t)(DP16(r, DP_CAMERA_X) - LONG16(0x7E2417u));
    uint16_t sx = (uint16_t)((dx << 4) + LONG16(0x000F38u));
    soe_io_write8(REG_M7A, (uint8_t)sx);
    soe_io_write8(REG_M7A, (uint8_t)(sx >> 8));
    soe_io_write8(REG_M7B, LONG8(0x7E22FAu));

    uint16_t prod_x = soe_io_read16(REG_MPYM);
    uint16_t screen_x = (uint16_t)(prod_x + LONG16(0x7E241Bu));
    DP16(r, DP_SCREEN_X) = screen_x;

    uint16_t dy = (uint16_t)(DP16(r, DP_CAMERA_Y) - LONG16(0x7E2419u));
    uint16_t sy = (uint16_t)((dy << 4) + LONG16(0x000F38u));
    soe_io_write8(REG_M7A, (uint8_t)sy);
    soe_io_write8(REG_M7A, (uint8_t)(sy >> 8));
    soe_io_write8(REG_M7B, LONG8(0x7E22FBu));

    uint16_t prod_y = soe_io_read16(REG_MPYM);
    uint32_t sum_y = (uint32_t)prod_y + (uint32_t)LONG16(0x7E241Du);
    uint16_t screen_y = (uint16_t)((uint16_t)sum_y - 1u);
    DP16(r, DP_SCREEN_Y) = screen_y;

    r->a = screen_y;
    soe_nz16(r, screen_y);
    soe_carry(r, sum_y > 0xFFFFu);
}
