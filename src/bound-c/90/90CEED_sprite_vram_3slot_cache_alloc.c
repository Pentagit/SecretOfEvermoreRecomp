/*
 * $90:CEED sprite_vram_3slot_cache_alloc, RTL, 16-bit A, 16-bit X and Y.
 * Query 3-slot associative sprite VRAM cache and allocate on miss.
 *
 * Maintains a 3-slot associative cache of active sprite graphics assets in VRAM at `$7E:1288`, `$7E:128A`, and
 * `$7E:128C`. On a cache hit, returns the slot index immediately; on a cache miss, assigns an empty slot and enqueues
 * the tile graphics for streaming to VRAM via DMA. Full disassembly and clean C reconstruction:
 * `docs/disassembly/entities/sprite-slicer.md`.
 *
 * Drafted from the asm by tools/c-to-rom/draft.mts; the description is the knowledge entry's (confirmed).
 */
#include "soe.h"
#include "soe_ram.h"

void sprite_tile_vram_dma_enqueue_bind(soe_regs r);   /* $90:CFB8 */

SOE_OWN_DB(sprite_vram_3slot_cache_alloc)

SOE_BIND(sprite_vram_3slot_cache_alloc, 0x90CEED, RTL)
{
    uint8_t caller_db;
    uint16_t saved_x;

    SOE_AT(0xCEED);
    caller_db = r->db;
    r->db = 0x7Eu;
    r->x = 0u;
    soe_cmp16(r, r->a, RAM16(SPRITE_VRAM_CACHE_ADDR + 0u));
    if (r->a == RAM16(SPRITE_VRAM_CACHE_ADDR + 0u)) {
        SOE_AT(0xCF0B);
        r->db = caller_db;
        r->a = r->x;
        soe_nz8(r, caller_db);
        return;
    }
    SOE_AT(0xCEFB);
    r->x = 2u;
    soe_cmp16(r, r->a, RAM16(SPRITE_VRAM_CACHE_ADDR + 2u));
    if (r->a == RAM16(SPRITE_VRAM_CACHE_ADDR + 2u)) {
        SOE_AT(0xCF0B);
        r->db = caller_db;
        r->a = r->x;
        soe_nz8(r, caller_db);
        return;
    }
    SOE_AT(0xCF03);
    r->x = 4u;
    soe_cmp16(r, r->a, RAM16(SPRITE_VRAM_CACHE_ADDR + 4u));
    if (r->a != RAM16(SPRITE_VRAM_CACHE_ADDR + 4u)) {
        SOE_AT(0xCF0E);
        DP16(r, 0x12u) = r->a;
        r->x = 0u;
        if (RAM16(SPRITE_VRAM_CACHE_ADDR + 0u) != 0) {
            SOE_AT(0xCF18);
            r->x = 2u;
            if (RAM16(SPRITE_VRAM_CACHE_ADDR + 2u) != 0) {
                SOE_AT(0xCF20);
                r->x = 4u;
                if (RAM16(SPRITE_VRAM_CACHE_ADDR + 4u) != 0) {
                    SOE_AT(0xCF35);
                    r->db = caller_db;
                    r->a = 0u;
                    soe_nz8(r, caller_db);
                    return;
                }
            }
        }
        SOE_AT(0xCF28);
        r->a = DP16(r, 0x12u);
        RAM16(SPRITE_VRAM_CACHE_ADDR + r->x) = r->a;
        saved_x = r->x;
        SOE_PUSH(0xCF2D, saved_x);
        soe_nz16(r, r->a);
        sprite_tile_vram_dma_enqueue_bind(soe_pass(r));
        r->db = caller_db;
        r->a = saved_x;
        soe_nz8(r, caller_db);
        return;
    }
    SOE_AT(0xCF0B);
    r->db = caller_db;
    r->a = r->x;
    soe_nz8(r, caller_db);
}
