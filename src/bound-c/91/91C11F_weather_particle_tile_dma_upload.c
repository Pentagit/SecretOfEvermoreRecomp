/*
 * $91:C11F weather_particle_tile_dma_upload, RTS, 16-bit A, 16-bit X and Y.
 * Upload weather particle pattern block to VRAM via DMA.
 *
 * Weather particle VRAM tile updater. Indexes weather tile offset table `$91:C14B` using weather state `$14F4 * 2`.
 * Compares against cached tile ID `$14FC`; if changed, sets source pointer `$91:C52E + offset`, VRAM target address
 * `$67F0` (in `<$2E`), length 32 bytes (`#$20`), and uploads via `vram_dma_upload_tile_block` (`$80:8650`).
 *
 * Drafted from the asm by tools/c-to-rom/draft.mts; the description is the knowledge entry's (confirmed).
 */
#include "soe.h"
#include "soe_ram.h"

void vram_dma_upload_tile_block_bind(soe_regs r);   /* $80:8650 */

SOE_OWN_DB(weather_particle_tile_dma_upload)

SOE_BIND(weather_particle_tile_dma_upload, 0x91C11F, RTS)
{
    uint8_t caller_db;

    SOE_AT(0xC11F);
    caller_db = r->db;
    r->db = 0x91u;
    r->x = (uint16_t)(RAM16(WEATHER_PARTICLE_CURRENT_WIND_ADDR) << 1);
    SOE_LOAD(0xC126, r->x);
    r->a = ROM16(0x91C14Bu + r->x);
    soe_cmp16(r, r->a, RAM16(WEATHER_PARTICLE_CACHED_TILE_OFFSET_ADDR));
    if (r->a == RAM16(WEATHER_PARTICLE_CACHED_TILE_OFFSET_ADDR)) {
        SOE_AT(0xC149);
        r->db = caller_db;
        soe_nz8(r, caller_db);
        return;
    }
    SOE_AT(0xC12F);
    RAM16(WEATHER_PARTICLE_CACHED_TILE_OFFSET_ADDR) = r->a;
    soe_carry(r, false);
    r->a = soe_adc16(r, r->a, 0xC52Eu);
    DP16(r, 0x26u) = r->a;
    DP16(r, 0x28u) = 0x0091u;
    DP16(r, 0x2Eu) = 0x67F0u;
    r->a = 0x67F0u;
    r->x = 0x0020u;
    soe_nz16(r, r->x);
    vram_dma_upload_tile_block_bind(soe_pass(r));
    SOE_AT(0xC149);
    r->db = caller_db;
    soe_nz8(r, caller_db);
}
