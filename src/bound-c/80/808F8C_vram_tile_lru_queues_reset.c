/*
 * $80:8F8C vram_tile_lru_queues_reset, RTL.
 *
 * Resets the dynamic sprite tile LRU cache queue ($7E:9726 / $7E:96A5 / $7E:97A7 / $7E:97A8)
 * and the 16x16 macro-tile allocator LRU queue ($7E:AB79 / $7E:AB18 / $7E:AB7A / $7E:ABDA / $7E:ABDB),
 * zeroes direct page $CB..$D2, sets direct page $D8 to 0x96, and returns with 16-bit A/X/Y.
 */

#include "soe.h"
#include "soe_ram.h"

SOE_OWN_DB(vram_tile_lru_queues_reset)

/* The body is a draft (tools/c-to-rom/draft.mts --replace): the hand-written one was off where the recordings do not go
 * (the recomp's bind check: registers, flags or clocks). */
SOE_BIND(vram_tile_lru_queues_reset, 0x808F8C, RTL)
{
    uint8_t caller_db;

    SOE_AT(0x8F8C);
    caller_db = r->db;
    r->db = 0x7Eu;
    DP16(r, 0xCBu) = 0u;
    DP16(r, 0xCDu) = 0u;
    DP16(r, 0xCFu) = 0u;
    DP16(r, 0xD1u) = 0u;
    r->y = RAM8(TIER1_LRU_TAIL_NODE_ADDR);
    SOE_LOAD(0x8F9C, r->y);
    r->x &= 0x00FFu;
    if (r->y != 0x81u) {
        SOE_AT(0x8FA3);
        r->x = RAM8(OBJ_TILE_LRU_NEXT_ADDR + 0x80u);
        SOE_LOAD(0x8FA3, r->x);
        RAM8(OBJ_TILE_LRU_PREV_ADDR + r->x) = (uint8_t)r->y;
        RAM8(OBJ_TILE_LRU_NEXT_ADDR + r->y) = (uint8_t)r->x;
        r->y = RAM8(OBJ_TILE_LRU_NEXT_ADDR + 0x81u);
        SOE_LOAD(0x8FAE, r->y);
        RAM8(OBJ_TILE_LRU_PREV_ADDR + r->y) = 0x80u;
        RAM8(OBJ_TILE_LRU_NEXT_ADDR + 0x80u) = (uint8_t)r->y;
    }
    SOE_AT(0x8FB9);
    r->y = RAM8(VRAM_TILE_LRU_MOST_RECENT_ADDR);
    SOE_LOAD(0x8FB9, r->y);
    soe_cmp8(r, r->y, 0x61u);
    if (r->y != 0x61u) {
        SOE_AT(0x8FC0);
        r->x = RAM8(LOW_OAM_ALIGN_PAD_ADDR);
        SOE_LOAD(0x8FC0, r->x);
        RAM8(VRAM_TILE_LRU_PREV_ADDR + r->x) = (uint8_t)r->y;
        RAM8(VRAM_TILE_LRU_NEXT_ADDR + r->y) = (uint8_t)r->x;
        r->y = RAM8(LOW_OAM_ALIGN_PAD_ADDR + 1u);
        SOE_LOAD(0x8FCB, r->y);
        RAM8(VRAM_TILE_LRU_PREV_ADDR + r->y) = 0x60u;
        RAM8(LOW_OAM_ALIGN_PAD_ADDR) = (uint8_t)r->y;
    }
    SOE_AT(0x8FD6);
    RAM8(TIER1_LRU_TAIL_NODE_ADDR) = 0x81u;
    RAM8(OBJ_TILE_LRU_NEXT_ADDR + 0x81u) = 0x81u;
    RAM8(VRAM_TILE_LRU_MOST_RECENT_ADDR) = 0x61u;
    RAM8(LOW_OAM_ALIGN_PAD_ADDR + 1u) = 0x61u;
    DP8(r, 0xD8u) = 0x96u;
    soe_set_a8(r, 0x96u);
    r->db = caller_db;
    soe_nz8(r, caller_db);
}
