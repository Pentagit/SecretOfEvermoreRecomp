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

#define M7A         0x211Bu
#define M7B         0x211Cu
#define MPYM        0x2135u

#define DP_CAMERA_X   0x59
#define DP_CAMERA_Y   0x5B
#define DP_SCREEN_X   0x12
#define DP_SCREEN_Y   0x14

#define REG_M7A       0x00211Bu
#define REG_M7B       0x00211Cu
#define REG_MPYM      0x002135u

/* The body is a draft (tools/c-to-rom/draft.mts --replace): the hand-written one was off where the recordings do not go
 * (the recomp's bind check: registers, flags or clocks). */
SOE_BIND(room_tilemap_bg1_h_scroll_matrix_stream, 0x909BA7, RTS)
{
    SOE_AT(0x9BA7);
    r->a = (uint16_t)(((DP16(r, 0x59u) - RAM16(CAMERA_WORLD_ORIGIN_X_ADDR)) << 4) + RAM16(CAMERA_SUBPIXEL_ACC_ADDR));
    soe_db_write8(r, M7A, SOE_A8(r));
    soe_db_write8(r, M7A, (uint8_t)(r->a << 8 | r->a >> 8));
    soe_db_write8(r, M7B, RAM8(CAMERA_ZOOM_SCALE_X_ADDR));
    soe_set_a8(r, RAM8(CAMERA_ZOOM_SCALE_X_ADDR));
    r->a = soe_db_read16(r, MPYM);
    DP16(r, 0x12u) = (uint16_t)(r->a + RAM16(CAMERA_SCREEN_CENTER_X_ADDR));
    r->a = (uint16_t)(((DP16(r, 0x5Bu) - RAM16(CAMERA_WORLD_ORIGIN_Y_ADDR)) << 4) + RAM16(CAMERA_SUBPIXEL_ACC_ADDR));
    soe_db_write8(r, M7A, SOE_A8(r));
    soe_db_write8(r, M7A, (uint8_t)(r->a << 8 | r->a >> 8));
    soe_db_write8(r, M7B, RAM8(CAMERA_ZOOM_SCALE_Y_ADDR));
    soe_set_a8(r, RAM8(CAMERA_ZOOM_SCALE_Y_ADDR));
    r->a = soe_db_read16(r, MPYM);
    soe_carry(r, false);
    r->a = soe_adc16(r, r->a, RAM16(CAMERA_SCREEN_CENTER_Y_ADDR));
    r->a--;
    DP16(r, 0x14u) = r->a;
    soe_nz16(r, r->a);
}
