/*
 * $80:8E52 obj_tile_lru_cache_reclaim_orphaned_slots, RTL, 16-bit A, 16-bit X and Y.
 * OBJ sprite tile LRU cache orphan auditor and free list restorer.
 *
 * Audits both active sprite tile LRU caches in WRAM and restores unlinked or orphaned tile slots to their respective
 * free lists. Scans all 128 slots in the primary OBJ tile cache (`$7E:96A5`, `OBJ_TILE_LRU_PREV`), splicing orphaned
 * slots onto free list head `$7E:9725` with forward links at `$7E:9727`. Performs an identical sweep across the 96 slots
 * of the secondary tile cache at `$7E:AB18`, linking freed slots back to head `$7E:AB78` and forward list `$7E:AB7A`.
 *
 * Drafted from the asm by tools/c-to-rom/draft.mts; the description is the knowledge entry's (confirmed).
 */
#include "soe.h"
#include "soe_ram.h"

SOE_OWN_DB(obj_tile_lru_cache_reclaim_orphaned_slots)

SOE_BIND(obj_tile_lru_cache_reclaim_orphaned_slots, 0x808E52, RTL)
{
    uint8_t caller_db;

    SOE_AT(0x8E52);
    caller_db = r->db;
    r->db = 0x7Eu;
    r->p |= SOE_M | SOE_X;
    r->x = 0x7Fu;
    r->y &= 0x00FFu;
    soe_nz8(r, r->x);
    do {
        SOE_AT_LOOP(0x8E5C, r);
        soe_set_a8(r, (uint8_t)r->x);
        soe_cmp8(r, SOE_A8(r), RAM8(OBJ_TILE_LRU_PREV_ADDR + r->x));
        if (SOE_A8(r) == RAM8(OBJ_TILE_LRU_PREV_ADDR + r->x)) {
            SOE_AT(0x8E62);
            soe_set_a8(r, RAM8(TIER1_LRU_HEAD_NODE_ADDR));
            RAM8(OBJ_TILE_LRU_PREV_ADDR + r->x) = SOE_A8(r);
            r->y = SOE_A8(r);
            SOE_LOAD(0x8E68, r->y);
            RAM8(OBJ_TILE_LRU_NEXT_ADDR + r->y) = (uint8_t)r->x;
            RAM8(OBJ_TILE_LRU_NEXT_ADDR + r->x) = 0x80u;
            RAM8(TIER1_LRU_HEAD_NODE_ADDR) = (uint8_t)r->x;
            soe_set_a8(r, 0x80u);
        }
        SOE_AT(0x8E75);
        r->x = (uint8_t)(r->x - 1u);
        soe_nz8(r, r->x);
    } while ((int8_t)r->x >= 0);
    SOE_AT(0x8E78);
    r->x = 0x5Fu;
    soe_nz8(r, r->x);
    do {
        SOE_AT_LOOP(0x8E7A, r);
        soe_set_a8(r, (uint8_t)r->x);
        soe_cmp8(r, SOE_A8(r), RAM8(VRAM_TILE_LRU_PREV_ADDR + r->x));
        if (SOE_A8(r) == RAM8(VRAM_TILE_LRU_PREV_ADDR + r->x)) {
            SOE_AT(0x8E80);
            soe_set_a8(r, RAM8(VRAM_TILE_LRU_HEAD_ADDR));
            RAM8(VRAM_TILE_LRU_PREV_ADDR + r->x) = SOE_A8(r);
            r->y = SOE_A8(r);
            SOE_LOAD(0x8E86, r->y);
            RAM8(VRAM_TILE_LRU_NEXT_ADDR + r->y) = (uint8_t)r->x;
            RAM8(VRAM_TILE_LRU_NEXT_ADDR + r->x) = 0x60u;
            RAM8(VRAM_TILE_LRU_HEAD_ADDR) = (uint8_t)r->x;
            soe_set_a8(r, 0x60u);
        }
        SOE_AT(0x8E93);
        r->x = (uint8_t)(r->x - 1u);
        soe_nz8(r, r->x);
    } while ((int8_t)r->x >= 0);
    SOE_AT(0x8E96);
    r->p &= (uint8_t)~(SOE_M | SOE_X);
    r->db = caller_db;
    soe_nz8(r, caller_db);
}
