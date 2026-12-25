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

SOE_OWN_DB(hdma_vertical_scanline_table_interpolate)

/* The body is a draft (tools/c-to-rom/draft.mts --replace): the hand-written one was off where the recordings do not go
 * (the recomp's bind check: registers, flags or clocks). */
SOE_BIND(hdma_vertical_scanline_table_interpolate, 0x91C3A4, RTS)
{
    uint8_t caller_db;

    SOE_AT(0xC3A4);
    r->a = ABS16(r, WEATHER_SYSTEM_ACTIVE_FLAG_ADDR);
    r->x = ABS16(r, PPU_SHADOW_BG1VOFS_ADDR);
    if ((r->a & 1u) != 0) {
        SOE_AT(0xC3AF);
        r->x = ABS16(r, PPU_SHADOW_BG2VOFS_ADDR);
    }
    SOE_AT(0xC3B2);
    DP16(r, 0x02u) = r->x;
    DP16(r, 0x04u) = ABS16(r, WEATHER_PARTICLE_WIND_BASE_RATE_ADDR);
    soe_carry(r, false);
    r->a = soe_adc16(r, ABS16(r, WEATHER_PARTICLE_PREV_SCROLL_DELTA_X_ADDR), ABS16(r, WEATHER_PARTICLE_PREV_SCROLL_DELTA_Y_ADDR));
    ABS16(r, WEATHER_PARTICLE_PREV_SCROLL_DELTA_X_ADDR) = r->a;
    DP16(r, 0x06u) = r->a;
    caller_db = r->db;
    r->db = 0x7Fu;
    r->y = 0u;
    soe_nz16(r, r->y);
    for (;;) {
        SOE_AT_LOOP(0xC3CE, r);
        r->a = (uint16_t)(DP16(r, 0x06u) + DP16(r, 0x04u));
        DP16(r, 0x06u) = r->a;
        r->x = (uint16_t)(((r->a & 0xFF00u) << 8 | (r->a & 0xFF00u) >> 8) << 1);
        SOE_LOAD(0xC3DA, r->x);
        r->a = ROM16(0x8088A3u + r->x);
        if ((int16_t)r->a >= 0) {
            SOE_AT(0xC3FA);
            soe_carry(r, false);
            r->a = soe_adc16(r, r->a >> 4, DP16(r, 0x02u));
            r->a &= 0x03FFu;
            RAM16(0x1D1C0u + r->y) = r->a;
            r->y += 2u;
            soe_cmp16(r, r->y, 0x01C0u);
            if (r->y >= 0x01C0u) {
                SOE_AT(0xC40E);
                r->db = caller_db;
                soe_nz8(r, caller_db);
                return;
            }
        } else {
            SOE_AT(0xC3E1);
            soe_carry(r, false);
            r->a = soe_adc16(r, (r->a >> 4) | 0xF000u, DP16(r, 0x02u));
            r->a &= 0x03FFu;
            RAM16(0x1D1C0u + r->y) = r->a;
            r->y += 2u;
            soe_cmp16(r, r->y, 0x01C0u);
            if (r->y >= 0x01C0u) {
                break;
            }
        }
    }
    SOE_AT(0xC3F8);
    SOE_AT(0xC40E);
    r->db = caller_db;
    soe_nz8(r, caller_db);
}
