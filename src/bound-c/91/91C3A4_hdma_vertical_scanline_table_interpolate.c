/*
 * $91:C3A4 hdma_vertical_scanline_table_interpolate
 * (knowledge/routines/hdma_vertical_scanline_table_interpolate.md), RTS, 16-bit A, X, Y.
 *
 * Builds the 224-scanline ($01C0 bytes) sine-wave HDMA vertical scroll table at $7F:D1C0
 * from PPU_SHADOW_BG1VOFS/BG2VOFS ($0110/$0114), WEATHER_PARTICLE_WIND_BASE_RATE ($14DE),
 * WEATHER_PARTICLE_PREV_SCROLL_DELTA_X/Y ($14DA/$14DC), and the sine table at $80:88A3.
 */
#include "soe.h"
#include "soe_ram.h"

#define DP_BASE_V     0x02
#define DP_STEP       0x04
#define DP_PHASE      0x06
#define TBL_SINE      0x8088A3u
#define HDMA_BUF_OFF  0xD1C0u

SOE_BIND(hdma_vertical_scanline_table_interpolate, 0x91C3A4, RTS)
{
    SOE_AT(0xC3A4);
    uint16_t base_v = ABS16(r, PPU_SHADOW_BG1VOFS_ADDR);
    if ((ABS16(r, WEATHER_SYSTEM_ACTIVE_FLAG_ADDR) & 0x0001u) != 0u) {
        SOE_AT(0xC3AF);
        base_v = ABS16(r, PPU_SHADOW_BG2VOFS_ADDR);
    }
    SOE_AT(0xC3B2);
    DP16(r, DP_BASE_V) = base_v;

    uint16_t step = ABS16(r, WEATHER_PARTICLE_WIND_BASE_RATE_ADDR);
    DP16(r, DP_STEP) = step;

    uint16_t phase = (uint16_t)(ABS16(r, WEATHER_PARTICLE_PREV_SCROLL_DELTA_X_ADDR)
        + ABS16(r, WEATHER_PARTICLE_PREV_SCROLL_DELTA_Y_ADDR));
    ABS16(r, WEATHER_PARTICLE_PREV_SCROLL_DELTA_X_ADDR) = phase;
    DP16(r, DP_PHASE) = phase;

    uint8_t saved_db = r->db;
    r->db = 0x7Fu;
    uint16_t y = 0u;
    uint16_t out = 0u;

    for (;;) {
        SOE_AT_LOOP(0xC3CE, r);
        phase = (uint16_t)(phase + DP16(r, DP_STEP));
        DP16(r, DP_PHASE) = phase;
        uint16_t sin_idx = (uint16_t)((phase >> 8) << 1);
        SOE_LOAD(0xC3DA, sin_idx);
        uint16_t sin_val = ROM16(TBL_SINE + sin_idx);

        if ((sin_val & 0x8000u) != 0u) {
            uint16_t delta = (uint16_t)((sin_val >> 4) | 0xF000u);
            out = (uint16_t)((delta + DP16(r, DP_BASE_V)) & 0x03FFu);
            ABSI16(r, HDMA_BUF_OFF, y) = out;
        } else {
            SOE_AT(0xC3FA);
            uint16_t delta = (uint16_t)(sin_val >> 4);
            out = (uint16_t)((delta + DP16(r, DP_BASE_V)) & 0x03FFu);
            ABSI16(r, HDMA_BUF_OFF, y) = out;
        }

        y = (uint16_t)(y + 2u);
        if (y >= 0x01C0u) {
            break;
        }
    }

    r->db = saved_db;
    r->a = out;
    r->x = (uint16_t)((phase >> 8) << 1);
    r->y = y;
    soe_nz16(r, out);
    soe_carry(r, true);
}
