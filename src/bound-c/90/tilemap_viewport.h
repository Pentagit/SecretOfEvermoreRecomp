#ifndef SOE_TILEMAP_VIEWPORT_H
#define SOE_TILEMAP_VIEWPORT_H

#include "soe.h"
#include "soe_ram.h"

#define VIEWPORT_HEIGHT_METATILES 0x000Fu
#define TILEMAP_SCREEN_COLS       0x0020u
#define VRAM_CLEAR_BYTES          0x0800u
#define VRAM_DMA_ZERO_SRC_ADDR    0x8000u
#define VRAM_DMA_ZERO_SRC_BANK    0x80u

/**
 * Shared VRAM DMA clear + 15-row wrapped tilemap seam upload helper entered at
 * $90:93DF from both BG1 ($90:9379) and BG2 ($90:93AA) viewport setup routines.
 */
static inline void tilemap_viewport_upload(soe_regs r, uint16_t x_tile, uint16_t vram_base, uint16_t word_off) {
    soe_io_write16(0x2116u, vram_base);
    soe_io_write16(0x4310u, 0x1809u);
    soe_io_write16(0x4315u, VRAM_CLEAR_BYTES);
    soe_io_write16(0x4312u, VRAM_DMA_ZERO_SRC_ADDR);
    soe_io_write8(0x4314u, VRAM_DMA_ZERO_SRC_BANK);
    soe_io_write8(0x420Bu, 0x02u);

    soe_io_write16(0x4202u, (uint16_t)(DP16(r, 0x47u) | ABS16(r, ROOM_METATILE_WIDTH_ADDR)));
    uint16_t tile_map_off = (uint16_t)((x_tile + soe_io_read16(0x4216u)) << 1);
    DP16(r, 0x0Au) = tile_map_off;

    uint16_t vram_row = (uint16_t)(((DP16(r, 0x47u) & 0x1F00u) >> 3) + vram_base);
    uint16_t vram_addr = (uint16_t)(vram_row | (x_tile & 0x001Fu));
    DP16(r, 0x0Cu) = vram_addr;

    uint16_t screen_cols = RAM16(ROOM_PALETTE_GROUP_ID_ADDR);
    int16_t overflow = (int16_t)((x_tile & 0x001Fu) - TILEMAP_SCREEN_COLS + screen_cols);
    uint16_t wrap_cols = (overflow >= 0) ? (SOE_AT(0x943A), (uint16_t)overflow) : r->d;   /* BPL taken, or TDC */
    DP16(r, 0x08u) = wrap_cols;

    uint16_t first_cols = (uint16_t)(screen_cols - wrap_cols);
    DP16(r, 0x46u) = first_cols;
    DP16(r, 0x14u) = VIEWPORT_HEIGHT_METATILES;

    soe_io_write8(0x2115u, 0x80u);

    uint16_t x = tile_map_off;
    uint16_t y = r->y;
    bool last_c = false;

    for (uint16_t row = VIEWPORT_HEIGHT_METATILES; row != 0u; row--) {
        DP16(r, 0x12u) = first_cols;
        soe_io_write16(0x2116u, vram_addr);
        x = tile_map_off;
        for (uint16_t col = first_cols; col != 0u; col--) {
            SOE_AT(0x9460);                                 /* each pass: BNE back here */
            y = LONG16(0x7F0000u | x);
            soe_io_write16(0x2118u, LONG16(0x7F0000u | (uint16_t)(word_off + y)));
            x = (uint16_t)(x + 2u);
        }
        SOE_AT(0x946F);                                     /* loop left: the next I/O must not take BNE $9460 */
        if (wrap_cols != 0u) {
            DP16(r, 0x12u) = wrap_cols;
            soe_io_write16(0x2116u, (uint16_t)(vram_addr & 0xFFE0u));
            for (uint16_t col = wrap_cols; col != 0u; col--) {
                SOE_AT(0x947E);
                y = LONG16(0x7F0000u | x);
                soe_io_write16(0x2118u, LONG16(0x7F0000u | (uint16_t)(word_off + y)));
                x = (uint16_t)(x + 2u);
            }
        }
        SOE_AT(0x948D);                                     /* BEQ taken (no wrap), or the wrap loop left */
        DP16(r, 0x12u) = 0u;
        vram_addr = (uint16_t)(((vram_addr + TILEMAP_SCREEN_COLS) & 0x03FFu) | vram_base);
        DP16(r, 0x0Cu) = vram_addr;

        soe_carry(r, false);
        tile_map_off = soe_adc16(r, tile_map_off, RAM16(ROOM_TILE_WIDTH_ADDR));
        DP16(r, 0x0Au) = tile_map_off;
        last_c = (r->p & SOE_C) != 0;
        if (row == 1u) SOE_AT(0x94A9);                      /* DEC $14 reached 0: BEQ out */
    }

    DP16(r, 0x14u) = 0u;
    r->a = tile_map_off;
    r->x = x;
    r->y = y;
    r->p &= (uint8_t)~(SOE_M | SOE_X);
    soe_nz8(r, r->db);
    soe_carry(r, last_c);
}

#endif
