/*
 * $80:A4B5 obj_tile_allocate, RTS, 8-bit A, 8-bit X and Y.
 * Dynamic OBJ VRAM tile slot LRU allocator and DMA stager.
 *
 * Allocates a dynamic OBJ VRAM pattern table slot from the LRU cache for a requested sprite tile ID (`$DD`). Relinks the
 * slot to the head of the circular doubly-linked LRU list (`$7E:96A5` / `$7E:9725`), records forward/reverse tile
 * ownership in `$7E:7D51` and `$7E:95A5`, computes the VRAM destination address `(slot * 16) + 0x6000`, queues it into
 * `$7E:15D6`, and copies 32 bytes of 4bpp tile data (direct copy or bitplane expansion) from ROM bank `$D8` into the DMA
 * staging buffer `$7E:6C91`.
 *
 * Drafted from the asm by tools/c-to-rom/draft.mts; the description is the knowledge entry's (confirmed).
 */
#include "soe.h"
#include "soe_ram.h"

SOE_BIND(obj_tile_allocate, 0x80A4B5, RTS)
{
    uint16_t before;
    uint8_t caller_db;
    uint16_t saved_a_2;
    uint16_t saved_a;

    SOE_AT(0xA4B5);
    r->x = ABSI8(r, OBJ_TILE_LRU_PREV_ADDR, r->y);
    SOE_LOAD(0xA4B5, r->x);
    ABS8(r, TIER1_LRU_HEAD_NODE_ADDR) = (uint8_t)r->x;
    ABSI8(r, OBJ_TILE_LRU_NEXT_ADDR, r->x) = 0x80u;
    soe_set_a8(r, ABS8(r, TIER1_LRU_TAIL_NODE_ADDR));
    ABSI8(r, OBJ_TILE_LRU_PREV_ADDR, r->y) = SOE_A8(r);
    r->x = SOE_A8(r);
    SOE_LOAD(0xA4C6, r->x);
    soe_set_a8(r, (uint8_t)r->y);
    ABSI8(r, OBJ_TILE_LRU_NEXT_ADDR, r->x) = SOE_A8(r);
    ABS8(r, TIER1_LRU_TAIL_NODE_ADDR) = SOE_A8(r);
    ABSI8(r, OBJ_TILE_LRU_NEXT_ADDR, r->y) = 0x81u;
    r->x = DP16(r, 0xDDu);
    SOE_LOAD(0xA4D5, r->x);
    ABSI8(r, TIER1_TILE_SLOT_LOOKUP_ADDR, r->x) = (uint8_t)r->y;
    soe_set_a8(r, (uint8_t)r->y);
    r->x = (uint16_t)(r->y << 1);
    SOE_LOAD(0xA4DF, r->x);
    ABSI16(r, TIER1_CACHE_SLOT_TILES_ADDR, r->x) = DP16(r, 0xDDu);
    r->y = DP16(r, 0xCBu);
    ABSI16(r, BG_TILEMAP_DMA_DEST_ADDR, r->y) = (uint16_t)((r->x << 3) + 0x6000u + (((r->x << 2) & 0x8000u) != 0 ? 1 : 0));
    DP16(r, 0xCBu) = (uint16_t)(r->y + 2u);
    r->a = DP16(r, 0xDDu);
    before = r->a;
    soe_carry(r, (before & 0x8000u) != 0);
    r->a = soe_adc16(r, (uint16_t)(before << 1), DP16(r, 0xDDu));
    r->x = r->a;
    SOE_AT(0xA4FA);
    SOE_LOAD(0xA4FA, r->x);
    caller_db = r->db;
    r->a = ROM16(0xD80001u + r->x);
    if ((int16_t)r->a < 0) {
        SOE_AT(0xA505);
        r->a = soe_adc16(r, r->a, 0x5100u);
        saved_a = r->a;
        SOE_PUSH(0xA508, saved_a);
        r->db = (uint8_t)saved_a;
        r->db = (uint8_t)(saved_a >> 8);
        r->a = DP16(r, 0xCFu);
        r->y = ROM16(0xD80000u + r->x);
        r->x = r->a;
        SOE_LOAD(0xA512, r->x);
        r->a = soe_adc16(r, r->a, 0x0020u);
        DP16(r, 0xCFu) = r->a;
        r->a = ABSI16(r, DIRECT_PAGE_BLOCK_ADDR, r->y);
        if (r->a != 0) {
            SOE_AT(0xA55E);
            DP16(r, 0x12u) = r->a;
            soe_carry(r, (DP16(r, 0x12u) & 1u) != 0);
            DP16(r, 0x12u) >>= 1;
            if (!(r->p & SOE_C)) {
                SOE_AT(0xA573);
                soe_carry(r, (DP16(r, 0x12u) & 1u) != 0);
                DP16(r, 0x12u) >>= 1;
                if (!(r->p & SOE_C)) {
                    SOE_AT(0xA597);
                    RAM16(DYNAMIC_VRAM_TILES_8X8_ADDR + r->x) = ABSI16(r, 0x0001u, r->y);
                    RAM16(0x6C93u + r->x) = ABSI16(r, 0x0003u, r->y);
                    r->a = soe_adc16(r, r->y, 4u);
                    r->y = r->a;
                } else {
                    SOE_AT(0xA577);
                    RAM16(DYNAMIC_VRAM_TILES_8X8_ADDR + r->x) = ABSI16(r, 0x0001u, r->y);
                    RAM16(0x6C93u + r->x) = r->d;
                    r->y += 2u;
                }
            } else {
                SOE_AT(0xA564);
                soe_carry(r, (DP16(r, 0x12u) & 1u) != 0);
                DP16(r, 0x12u) >>= 1;
                if (!(r->p & SOE_C)) {
                    SOE_AT(0xA587);
                    RAM16(DYNAMIC_VRAM_TILES_8X8_ADDR + r->x) = r->d;
                    RAM16(0x6C93u + r->x) = ABSI16(r, 0x0001u, r->y);
                    r->y += 2u;
                } else {
                    SOE_AT(0xA568);
                    RAM16(DYNAMIC_VRAM_TILES_8X8_ADDR + r->x) = r->d;
                    RAM16(0x6C93u + r->x) = r->d;
                }
            }
            SOE_AT(0xA5AA);
            soe_carry(r, (DP16(r, 0x12u) & 1u) != 0);
            DP16(r, 0x12u) >>= 1;
            if (!(r->p & SOE_C)) {
                SOE_AT(0xA5BD);
                soe_carry(r, (DP16(r, 0x12u) & 1u) != 0);
                DP16(r, 0x12u) >>= 1;
                if (!(r->p & SOE_C)) {
                    SOE_AT(0xA5E1);
                    RAM16(0x6C95u + r->x) = ABSI16(r, 0x0001u, r->y);
                    RAM16(0x6C97u + r->x) = ABSI16(r, 0x0003u, r->y);
                    r->a = soe_adc16(r, r->y, 4u);
                    r->y = r->a;
                } else {
                    SOE_AT(0xA5C1);
                    RAM16(0x6C95u + r->x) = ABSI16(r, 0x0001u, r->y);
                    RAM16(0x6C97u + r->x) = r->d;
                    r->y += 2u;
                }
            } else {
                SOE_AT(0xA5AE);
                soe_carry(r, (DP16(r, 0x12u) & 1u) != 0);
                DP16(r, 0x12u) >>= 1;
                if (!(r->p & SOE_C)) {
                    SOE_AT(0xA5D1);
                    RAM16(0x6C95u + r->x) = r->d;
                    RAM16(0x6C97u + r->x) = ABSI16(r, 0x0001u, r->y);
                    r->y += 2u;
                } else {
                    SOE_AT(0xA5B2);
                    RAM16(0x6C95u + r->x) = r->d;
                    RAM16(0x6C97u + r->x) = r->d;
                }
            }
            SOE_AT(0xA5F4);
            soe_carry(r, (DP16(r, 0x12u) & 1u) != 0);
            DP16(r, 0x12u) >>= 1;
            if (!(r->p & SOE_C)) {
                SOE_AT(0xA607);
                soe_carry(r, (DP16(r, 0x12u) & 1u) != 0);
                DP16(r, 0x12u) >>= 1;
                if (!(r->p & SOE_C)) {
                    SOE_AT(0xA62B);
                    RAM16(0x6C99u + r->x) = ABSI16(r, 0x0001u, r->y);
                    RAM16(0x6C9Bu + r->x) = ABSI16(r, 0x0003u, r->y);
                    r->a = soe_adc16(r, r->y, 4u);
                    r->y = r->a;
                } else {
                    SOE_AT(0xA60B);
                    RAM16(0x6C99u + r->x) = ABSI16(r, 0x0001u, r->y);
                    RAM16(0x6C9Bu + r->x) = r->d;
                    r->y += 2u;
                }
            } else {
                SOE_AT(0xA5F8);
                soe_carry(r, (DP16(r, 0x12u) & 1u) != 0);
                DP16(r, 0x12u) >>= 1;
                if (!(r->p & SOE_C)) {
                    SOE_AT(0xA61B);
                    RAM16(0x6C99u + r->x) = r->d;
                    RAM16(0x6C9Bu + r->x) = ABSI16(r, 0x0001u, r->y);
                    r->y += 2u;
                } else {
                    SOE_AT(0xA5FC);
                    RAM16(0x6C99u + r->x) = r->d;
                    RAM16(0x6C9Bu + r->x) = r->d;
                }
            }
            SOE_AT(0xA63E);
            soe_carry(r, (DP16(r, 0x12u) & 1u) != 0);
            DP16(r, 0x12u) >>= 1;
            if (!(r->p & SOE_C)) {
                SOE_AT(0xA651);
                soe_carry(r, (DP16(r, 0x12u) & 1u) != 0);
                DP16(r, 0x12u) >>= 1;
                if (!(r->p & SOE_C)) {
                    SOE_AT(0xA675);
                    RAM16(0x6C9Du + r->x) = ABSI16(r, 0x0001u, r->y);
                    RAM16(0x6C9Fu + r->x) = ABSI16(r, 0x0003u, r->y);
                    r->a = soe_adc16(r, r->y, 4u);
                    r->y = r->a;
                } else {
                    SOE_AT(0xA655);
                    RAM16(0x6C9Du + r->x) = ABSI16(r, 0x0001u, r->y);
                    RAM16(0x6C9Fu + r->x) = r->d;
                    r->y += 2u;
                }
            } else {
                SOE_AT(0xA642);
                soe_carry(r, (DP16(r, 0x12u) & 1u) != 0);
                DP16(r, 0x12u) >>= 1;
                if (!(r->p & SOE_C)) {
                    SOE_AT(0xA665);
                    RAM16(0x6C9Du + r->x) = r->d;
                    RAM16(0x6C9Fu + r->x) = ABSI16(r, 0x0001u, r->y);
                    r->y += 2u;
                } else {
                    SOE_AT(0xA646);
                    RAM16(0x6C9Du + r->x) = r->d;
                    RAM16(0x6C9Fu + r->x) = r->d;
                }
            }
        } else {
            SOE_AT(0xA51D);
            RAM16(DYNAMIC_VRAM_TILES_8X8_ADDR + r->x) = ABSI16(r, 0x0001u, r->y);
            RAM16(0x6C93u + r->x) = ABSI16(r, 0x0003u, r->y);
            RAM16(0x6C95u + r->x) = ABSI16(r, 0x0005u, r->y);
            RAM16(0x6C97u + r->x) = ABSI16(r, 0x0007u, r->y);
            RAM16(0x6C99u + r->x) = ABSI16(r, 0x0009u, r->y);
            RAM16(0x6C9Bu + r->x) = ABSI16(r, 0x000Bu, r->y);
            RAM16(0x6C9Du + r->x) = ABSI16(r, 0x000Du, r->y);
            RAM16(0x6C9Fu + r->x) = ABSI16(r, 0x000Fu, r->y);
            soe_carry(r, false);
            r->a = soe_adc16(r, r->y, 0x0010u);
            r->y = r->a;
        }
        SOE_AT(0xA688);
        r->a = ABSI16(r, 0x0001u, r->y);
        if (r->a != 0) {
            SOE_AT(0xA6CE);
            DP16(r, 0x12u) = r->a;
            soe_carry(r, (DP16(r, 0x12u) & 1u) != 0);
            DP16(r, 0x12u) >>= 1;
            if (!(r->p & SOE_C)) {
                SOE_AT(0xA6E3);
                soe_carry(r, (DP16(r, 0x12u) & 1u) != 0);
                DP16(r, 0x12u) >>= 1;
                if (!(r->p & SOE_C)) {
                    SOE_AT(0xA707);
                    RAM16(0x6CA1u + r->x) = ABSI16(r, 0x0002u, r->y);
                    RAM16(0x6CA3u + r->x) = ABSI16(r, 0x0004u, r->y);
                    r->a = soe_adc16(r, r->y, 4u);
                    r->y = r->a;
                } else {
                    SOE_AT(0xA6E7);
                    RAM16(0x6CA1u + r->x) = ABSI16(r, 0x0002u, r->y);
                    RAM16(0x6CA3u + r->x) = r->d;
                    r->y += 2u;
                }
            } else {
                SOE_AT(0xA6D4);
                soe_carry(r, (DP16(r, 0x12u) & 1u) != 0);
                DP16(r, 0x12u) >>= 1;
                if (!(r->p & SOE_C)) {
                    SOE_AT(0xA6F7);
                    RAM16(0x6CA1u + r->x) = r->d;
                    RAM16(0x6CA3u + r->x) = ABSI16(r, 0x0002u, r->y);
                    r->y += 2u;
                } else {
                    SOE_AT(0xA6D8);
                    RAM16(0x6CA1u + r->x) = r->d;
                    RAM16(0x6CA3u + r->x) = r->d;
                }
            }
            SOE_AT(0xA71A);
            soe_carry(r, (DP16(r, 0x12u) & 1u) != 0);
            DP16(r, 0x12u) >>= 1;
            if (!(r->p & SOE_C)) {
                SOE_AT(0xA72D);
                soe_carry(r, (DP16(r, 0x12u) & 1u) != 0);
                DP16(r, 0x12u) >>= 1;
                if (!(r->p & SOE_C)) {
                    SOE_AT(0xA751);
                    RAM16(0x6CA5u + r->x) = ABSI16(r, 0x0002u, r->y);
                    RAM16(0x6CA7u + r->x) = ABSI16(r, 0x0004u, r->y);
                    r->a = soe_adc16(r, r->y, 4u);
                    r->y = r->a;
                } else {
                    SOE_AT(0xA731);
                    RAM16(0x6CA5u + r->x) = ABSI16(r, 0x0002u, r->y);
                    RAM16(0x6CA7u + r->x) = r->d;
                    r->y += 2u;
                }
            } else {
                SOE_AT(0xA71E);
                soe_carry(r, (DP16(r, 0x12u) & 1u) != 0);
                DP16(r, 0x12u) >>= 1;
                if (!(r->p & SOE_C)) {
                    SOE_AT(0xA741);
                    RAM16(0x6CA5u + r->x) = r->d;
                    RAM16(0x6CA7u + r->x) = ABSI16(r, 0x0002u, r->y);
                    r->y += 2u;
                } else {
                    SOE_AT(0xA722);
                    RAM16(0x6CA5u + r->x) = r->d;
                    RAM16(0x6CA7u + r->x) = r->d;
                }
            }
            SOE_AT(0xA764);
            soe_carry(r, (DP16(r, 0x12u) & 1u) != 0);
            DP16(r, 0x12u) >>= 1;
            if (!(r->p & SOE_C)) {
                SOE_AT(0xA777);
                soe_carry(r, (DP16(r, 0x12u) & 1u) != 0);
                DP16(r, 0x12u) >>= 1;
                if (!(r->p & SOE_C)) {
                    SOE_AT(0xA79B);
                    RAM16(0x6CA9u + r->x) = ABSI16(r, 0x0002u, r->y);
                    RAM16(0x6CABu + r->x) = ABSI16(r, 0x0004u, r->y);
                    r->a = soe_adc16(r, r->y, 4u);
                    r->y = r->a;
                } else {
                    SOE_AT(0xA77B);
                    RAM16(0x6CA9u + r->x) = ABSI16(r, 0x0002u, r->y);
                    RAM16(0x6CABu + r->x) = r->d;
                    r->y += 2u;
                }
            } else {
                SOE_AT(0xA768);
                soe_carry(r, (DP16(r, 0x12u) & 1u) != 0);
                DP16(r, 0x12u) >>= 1;
                if (!(r->p & SOE_C)) {
                    SOE_AT(0xA78B);
                    RAM16(0x6CA9u + r->x) = r->d;
                    RAM16(0x6CABu + r->x) = ABSI16(r, 0x0002u, r->y);
                    r->y += 2u;
                } else {
                    SOE_AT(0xA76C);
                    RAM16(0x6CA9u + r->x) = r->d;
                    RAM16(0x6CABu + r->x) = r->d;
                }
            }
            SOE_AT(0xA7AE);
            soe_carry(r, (DP16(r, 0x12u) & 1u) != 0);
            DP16(r, 0x12u) >>= 1;
            if (!(r->p & SOE_C)) {
                SOE_AT(0xA7C1);
                soe_carry(r, (DP16(r, 0x12u) & 1u) != 0);
                DP16(r, 0x12u) >>= 1;
                if (!(r->p & SOE_C)) {
                    SOE_AT(0xA7E5);
                    RAM16(0x6CADu + r->x) = ABSI16(r, 0x0002u, r->y);
                    RAM16(0x6CAFu + r->x) = ABSI16(r, 0x0004u, r->y);
                    r->a = soe_adc16(r, r->y, 4u);
                    r->y = r->a;
                    SOE_AT(0xA7F8);
                    r->db = caller_db;
                    soe_nz8(r, caller_db);
                    r->p &= (uint8_t)~(SOE_M | SOE_X);
                    return;
                }
                SOE_AT(0xA7C5);
                RAM16(0x6CADu + r->x) = ABSI16(r, 0x0002u, r->y);
                RAM16(0x6CAFu + r->x) = r->d;
                r->a = r->d;
                r->y += 2u;
                SOE_AT(0xA7F8);
                r->db = caller_db;
                soe_nz8(r, caller_db);
                r->p &= (uint8_t)~(SOE_M | SOE_X);
                return;
            }
            SOE_AT(0xA7B2);
            soe_carry(r, (DP16(r, 0x12u) & 1u) != 0);
            DP16(r, 0x12u) >>= 1;
            if (!(r->p & SOE_C)) {
                SOE_AT(0xA7D5);
                RAM16(0x6CADu + r->x) = r->d;
                r->a = ABSI16(r, 0x0002u, r->y);
                RAM16(0x6CAFu + r->x) = r->a;
                r->y += 2u;
                SOE_AT(0xA7F8);
                r->db = caller_db;
                soe_nz8(r, caller_db);
                r->p &= (uint8_t)~(SOE_M | SOE_X);
                return;
            }
            SOE_AT(0xA7B6);
            RAM16(0x6CADu + r->x) = r->d;
            RAM16(0x6CAFu + r->x) = r->d;
            r->a = r->d;
            SOE_AT(0xA7F8);
            r->db = caller_db;
            soe_nz8(r, caller_db);
            r->p &= (uint8_t)~(SOE_M | SOE_X);
            return;
        }
        SOE_AT(0xA68D);
        RAM16(0x6CA1u + r->x) = ABSI16(r, 0x0002u, r->y);
        RAM16(0x6CA3u + r->x) = ABSI16(r, 0x0004u, r->y);
        RAM16(0x6CA5u + r->x) = ABSI16(r, 0x0006u, r->y);
        RAM16(0x6CA7u + r->x) = ABSI16(r, 0x0008u, r->y);
        RAM16(0x6CA9u + r->x) = ABSI16(r, 0x000Au, r->y);
        RAM16(0x6CABu + r->x) = ABSI16(r, 0x000Cu, r->y);
        RAM16(0x6CADu + r->x) = ABSI16(r, 0x000Eu, r->y);
        RAM16(0x6CAFu + r->x) = ABSI16(r, 0x0010u, r->y);
        soe_carry(r, false);
        r->a = soe_adc16(r, r->y, 0x0010u);
        r->y = r->a;
        SOE_AT(0xA7F8);
        r->db = caller_db;
        soe_nz8(r, caller_db);
        r->p &= (uint8_t)~(SOE_M | SOE_X);
        return;
    }
    SOE_AT(0xA502);
    SOE_AT(0xA7FA);
    r->a = soe_adc16(r, r->a, 0xD100u);
    saved_a_2 = r->a;
    SOE_PUSH(0xA7FD, saved_a_2);
    r->db = (uint8_t)saved_a_2;
    r->db = (uint8_t)(saved_a_2 >> 8);
    r->a = DP16(r, 0xCFu);
    r->y = ROM16(0xD80000u + r->x);
    r->x = r->a;
    SOE_LOAD(0xA807, r->x);
    r->a = soe_adc16(r, r->a, 0x0020u);
    DP16(r, 0xCFu) = r->a;
    RAM16(DYNAMIC_VRAM_TILES_8X8_ADDR + r->x) = ABSI16(r, DIRECT_PAGE_BLOCK_ADDR, r->y);
    RAM16(0x6C93u + r->x) = ABSI16(r, 0x0002u, r->y);
    RAM16(0x6C95u + r->x) = ABSI16(r, 0x0004u, r->y);
    RAM16(0x6C97u + r->x) = ABSI16(r, 0x0006u, r->y);
    RAM16(0x6C99u + r->x) = ABSI16(r, 0x0008u, r->y);
    RAM16(0x6C9Bu + r->x) = ABSI16(r, 0x000Au, r->y);
    RAM16(0x6C9Du + r->x) = ABSI16(r, 0x000Cu, r->y);
    RAM16(0x6C9Fu + r->x) = ABSI16(r, 0x000Eu, r->y);
    RAM16(0x6CA1u + r->x) = ABSI16(r, 0x0010u, r->y);
    RAM16(0x6CA3u + r->x) = ABSI16(r, 0x0012u, r->y);
    RAM16(0x6CA5u + r->x) = ABSI16(r, 0x0014u, r->y);
    RAM16(0x6CA7u + r->x) = ABSI16(r, 0x0016u, r->y);
    RAM16(0x6CA9u + r->x) = ABSI16(r, 0x0018u, r->y);
    RAM16(0x6CABu + r->x) = ABSI16(r, 0x001Au, r->y);
    RAM16(0x6CADu + r->x) = ABSI16(r, 0x001Cu, r->y);
    r->a = ABSI16(r, 0x001Eu, r->y);
    RAM16(0x6CAFu + r->x) = r->a;
    r->db = caller_db;
    soe_nz8(r, caller_db);
    r->p &= (uint8_t)~(SOE_M | SOE_X);
}
