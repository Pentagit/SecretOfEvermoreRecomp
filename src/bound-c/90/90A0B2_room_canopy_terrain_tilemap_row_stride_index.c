/* Reconstructed from Secret of Evermore (USA) [$90A0B2..$90A140].
 * Verification: Gate G1 (reference + fuzzed wram, regs, P).
 */

#include "soe.h"
#include "soe_ram.h"

static inline void set_nz8(soe_regs r, uint8_t v) {
    r->p = (uint8_t)((r->p & ~(SOE_FLAG_N | SOE_FLAG_Z)) |
                     (v == 0 ? SOE_FLAG_Z : 0) |
                     ((v & 0x80u) ? SOE_FLAG_N : 0));
}

static inline void set_nz16(soe_regs r, uint16_t v) {
    r->p = (uint8_t)((r->p & ~(SOE_FLAG_N | SOE_FLAG_Z)) |
                     (v == 0 ? SOE_FLAG_Z : 0) |
                     ((v & 0x8000u) ? SOE_FLAG_N : 0));
}

SOE_OWN_DB(room_canopy_terrain_tilemap_row_stride_index)

/* The body is a draft (tools/c-to-rom/draft.mts --replace): the hand-written one was off where the recordings do not go
 * (the recomp's bind check: registers, flags or clocks). */
SOE_BIND(room_canopy_terrain_tilemap_row_stride_index, 0x90A0B2, RTL)
{
    uint8_t caller_db;
    uint16_t before;
    bool kept;

    SOE_AT(0xA0B2);
    caller_db = r->db;
    r->db = 0x7Eu;
    DP16(r, 0x26u) = 0u;
    DP16(r, 0x28u) = 0xFFFFu;
    r->a = DP16(r, 0x2Eu) >> 5;
    RAM16(ANIM_TILE_VRAM_BASE_ADDR) = r->a & 7u;
    RAM16(ANIM_TILE_VRAM_BASE_ADDR) |= (r->a >> 1) & 0xFFF8u;
    r->y = r->a;
    r->a = RAM16(ACTIVE_ANIM_CHANNELS_ADDR);
    before = r->a;
    r->a = (uint16_t)(before << 1);
    DP16(r, 0x14u) = r->a;
    r->x = 0u;
    soe_nz16(r, r->x);
    soe_carry(r, (before & 0x8000u) != 0);
    for (;;) {
        SOE_AT_LOOP(0xA11A, r);
        soe_cmp16(r, r->x, DP16(r, 0x14u));
        if (r->x == DP16(r, 0x14u)) {
            break;
        }
        SOE_AT(0xA0E0);
        r->y = (uint16_t)(r->x << 1);
        SOE_LOAD(0xA0E2, r->y);
        r->a = LONG16(SOE_DPPTR(r, 0xA7u) + r->y) & 0x00FFu;
        if (r->a != DP16(r, 0x28u)) {
            SOE_AT(0xA0EC);
            DP16(r, 0x28u) = r->a;
            r->a = r->y;
            r->y = DP16(r, 0x26u);
            SOE_LOAD(0xA0EF, r->y);
            RAM16(MAP_ANIM_DESCRIPTORS_ADDR + r->y) = r->a;
            DP16(r, 0x26u) = (uint16_t)(r->y + 2u);
        }
        SOE_AT(0xA0F8);
        r->y = r->x >> 1;
        SOE_LOAD(0xA0FA, r->y);
        r->p |= SOE_M;
        RAM8(MAP_ANIM_TIMERS_ADDR + r->y) = (uint8_t)r->d;
        RAM8(MAP_ANIM_FRAMES_ADDR + r->y) = (uint8_t)r->d;
        RAM8(MAP_ANIM_CYCLES_ADDR + r->y) = (uint8_t)(((uint8_t)r->d) - 1u);
        soe_set_a8(r, (uint8_t)(((uint8_t)r->d) - 1u));
        r->p &= (uint8_t)~SOE_M;
        r->y = (uint16_t)((r->x + 1u) << 1);
        SOE_LOAD(0xA10D, r->y);
        r->y = (uint16_t)(LONG16(SOE_DPPTR(r, 0xA7u) + r->y) + 1u);
        r->a = LONG16(SOE_DPPTR(r, 0xA7u) + r->y);
        RAM16(LZSS_DECOMP_WINDOW_ADDR + r->x) = r->a;
        kept = ((r->x + 1u) & 0x8000u) != 0;
        r->x += 2u;
        soe_nz16(r, r->x);
        soe_carry(r, kept);
    }
    SOE_AT(0xA11E);
    r->y = DP16(r, 0x26u);
    SOE_LOAD(0xA11E, r->y);
    RAM16(MAP_ANIM_DESCRIPTORS_ADDR + r->y) = 0xFFFFu;
    r->p |= SOE_M;
    r->x = RAM16(ACTIVE_ANIM_CHANNELS_ADDR);
    SOE_LOAD(0xA128, r->x);
    RAM8(MAP_ANIM_CYCLES_ADDR + r->x) = 0xFFu;
    r->p &= (uint8_t)~SOE_M;
    DP16(r, 0x26u) = 0xA000u;
    DP16(r, 0x28u) = 0x007Fu;
    r->a = r->x;
    soe_nz16(r, r->a);
    soe_call_rtl(0x90934Bu, r);   /* vram_stream_16x16_tile_column_batch */
    r->db = caller_db;
    soe_nz8(r, caller_db);
}
