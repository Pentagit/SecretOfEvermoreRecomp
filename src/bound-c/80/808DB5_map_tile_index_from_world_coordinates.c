/*
 * $80:8DB5 map_tile_index_from_world_coordinates, RTL, 16-bit A, 16-bit X and Y.
 * Converts 16-bit world pixel coordinates (X, Y) into a linear tilemap collision grid offset.
 *
 * Low confidence — Converts 16-bit world pixel coordinates (X, Y) into a linear tilemap collision grid offset.
 *
 * Drafted from the asm by tools/c-to-rom/draft.mts; the description is the knowledge entry's (guess).
 */
#include "soe.h"
#include "soe_ram.h"

SOE_OWN_DB(map_tile_index_from_world_coordinates)

SOE_BIND(map_tile_index_from_world_coordinates, 0x808DB5, RTL)
{
    uint8_t caller_db;
    bool kept;

    SOE_AT(0x8DB5);
    caller_db = r->db;
    r->db = 0x7Eu;
    DP16(r, 0x2Eu) = (DP16(r, 0x2Eu) & 0x1FF0u) >> 4;
    r->a = (uint16_t)(((DP16(r, 0x30u) & 0x1FF0u) >> 4) + 1u);
    DP16(r, 0x30u) = r->a;
    if (r->a >= 0x0080u) {
        SOE_AT(0x8DD7);
        r->a = 0x0080u;
    }
    SOE_AT(0x8DDA);
    DP16(r, 0x14u) = r->a;
    r->x = DP16(r, 0x2Eu);
    soe_cmp16(r, r->x, 0x0080u);
    if (r->x < 0x0080u) {
        SOE_AT(0x8DE3);
        r->p |= SOE_M | SOE_X;
        r->x = r->x & 0x00FFu;
        r->y = r->y & 0x00FFu;
        do {
            SOE_AT_LOOP(0x8DE5, r);
            r->y = RAM8(OBJ_TILE_LRU_PREV_ADDR + r->x);
            SOE_LOAD(0x8DE5, r->y);
            soe_set_a8(r, RAM8(OBJ_TILE_LRU_NEXT_ADDR + r->x));
            RAM8(OBJ_TILE_LRU_NEXT_ADDR + r->y) = SOE_A8(r);
            r->y = SOE_A8(r);
            SOE_LOAD(0x8DEE, r->y);
            RAM8(OBJ_TILE_LRU_PREV_ADDR + r->y) = RAM8(OBJ_TILE_LRU_PREV_ADDR + r->x);
            soe_set_a8(r, (uint8_t)r->x);
            RAM8(OBJ_TILE_LRU_PREV_ADDR + r->x) = SOE_A8(r);
            RAM8(OBJ_TILE_LRU_NEXT_ADDR + r->x) = SOE_A8(r);
            RAM8(TIER1_CACHE_SLOT_TILES_ADDR + r->x) = 0xFFu;
            r->x = (uint8_t)(r->x + 1u);
            soe_set_a8(r, 0xFFu);
            soe_cmp8(r, r->x, DP8(r, 0x14u));
        } while (r->x != DP8(r, 0x14u));
        SOE_AT(0x8E06);
        r->p &= (uint8_t)~(SOE_M | SOE_X);
    }
    SOE_AT(0x8E08);
    r->a = (uint16_t)(DP16(r, 0x2Eu) - 0x0080u);
    if ((int16_t)r->a < 0) {
        SOE_AT(0x8E10);
        r->a = r->d;
    }
    SOE_AT(0x8E11);
    DP16(r, 0x12u) = (r->a >> 2) & 0xFFF8u;
    soe_carry(r, true);
    r->a = soe_sbc16(r, DP16(r, 0x30u), 0x0080u);
    if (r->p & SOE_N) {
        SOE_AT(0x8E50);
        r->db = caller_db;
        soe_nz8(r, caller_db);
        return;
    }
    SOE_AT(0x8E20);
    kept = ((r->a >> 1) & 1u) != 0;
    r->a = (r->a >> 2) | 7u;
    DP16(r, 0x14u) = r->a;
    r->p |= SOE_M | SOE_X;
    r->x = DP8(r, 0x12u);
    SOE_LOAD(0x8E29, r->x);
    r->y &= 0x00FFu;
    soe_nz8(r, r->x);
    soe_carry(r, kept);
    for (;;) {
        SOE_AT_LOOP(0x8E4A, r);
        soe_cmp8(r, r->x, DP8(r, 0x14u));
        if (r->x == DP8(r, 0x14u)) {
            break;
        }
        SOE_AT(0x8E2D);
        r->y = RAM8(VRAM_TILE_LRU_PREV_ADDR + r->x);
        SOE_LOAD(0x8E2D, r->y);
        soe_set_a8(r, RAM8(VRAM_TILE_LRU_NEXT_ADDR + r->x));
        RAM8(VRAM_TILE_LRU_NEXT_ADDR + r->y) = SOE_A8(r);
        r->y = SOE_A8(r);
        SOE_LOAD(0x8E36, r->y);
        RAM8(VRAM_TILE_LRU_PREV_ADDR + r->y) = RAM8(VRAM_TILE_LRU_PREV_ADDR + r->x);
        soe_set_a8(r, (uint8_t)r->x);
        RAM8(VRAM_TILE_LRU_PREV_ADDR + r->x) = SOE_A8(r);
        RAM8(VRAM_TILE_LRU_NEXT_ADDR + r->x) = SOE_A8(r);
        RAM8(TIER2_CACHE_SLOT_TILES_ADDR + r->x) = 0xFFu;
        soe_set_a8(r, 0xFFu);
        r->x = (uint8_t)(r->x + 1u);
        soe_nz8(r, r->x);
    }
    SOE_AT(0x8E4E);
    r->p &= (uint8_t)~(SOE_M | SOE_X);
    SOE_AT(0x8E50);
    r->db = caller_db;
    soe_nz8(r, caller_db);
}
