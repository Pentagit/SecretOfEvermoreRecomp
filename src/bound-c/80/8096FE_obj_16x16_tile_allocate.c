/*
 * $80:96FE obj_16x16_tile_allocate, RTS, 8-bit A, 8-bit X and Y.
 * Dynamic 16x16 OBJ macro-tile VRAM cache slot allocator.
 *
 * Allocates an active VRAM tile slot for a 16x16 sprite macro-block (4 OBJ tiles = 128 bytes). Unlinks the oldest slot
 * from LRU queue `$7E:AB78`, moves it to MRU head `$7E:AB79`, updates forward mapping `$7E:97A9` and reverse mapping
 * `$7E:AA58`, resolves VRAM target word address from `$80:9539,X`, queues the destination into DMA upload buffer
 * `$7E:163C`, and initiates decompression from master table `$EC:0000,X` via `$80:9741`.
 *
 * Drafted from the asm by tools/c-to-rom/draft.mts; the description is the knowledge entry's (confirmed).
 */
#include "soe.h"
#include "soe_ram.h"

SOE_BIND(obj_16x16_tile_allocate, 0x8096FE, RTS)
{
    uint16_t before;
    uint8_t caller_db;
    uint16_t saved_a_2;
    uint16_t saved_a;

    SOE_AT(0x96FE);
    r->x = ABSI8(r, VRAM_TILE_LRU_PREV_ADDR, r->y);
    SOE_LOAD(0x96FE, r->x);
    ABS8(r, VRAM_TILE_LRU_HEAD_ADDR) = (uint8_t)r->x;
    ABSI8(r, VRAM_TILE_LRU_NEXT_ADDR, r->x) = 0x60u;
    soe_set_a8(r, ABS8(r, VRAM_TILE_LRU_MOST_RECENT_ADDR));
    ABSI8(r, VRAM_TILE_LRU_PREV_ADDR, r->y) = SOE_A8(r);
    r->x = SOE_A8(r);
    SOE_LOAD(0x970F, r->x);
    soe_set_a8(r, (uint8_t)r->y);
    ABSI8(r, VRAM_TILE_LRU_NEXT_ADDR, r->x) = SOE_A8(r);
    ABS8(r, VRAM_TILE_LRU_MOST_RECENT_ADDR) = SOE_A8(r);
    ABSI8(r, VRAM_TILE_LRU_NEXT_ADDR, r->y) = 0x61u;
    r->x = DP16(r, 0xDDu);
    SOE_LOAD(0x971E, r->x);
    ABSI8(r, TIER2_TILE_SLOT_LOOKUP_ADDR, r->x) = (uint8_t)r->y;
    soe_set_a8(r, (uint8_t)r->y);
    r->x = (uint16_t)(r->y << 1);
    SOE_LOAD(0x9728, r->x);
    ABSI16(r, TIER2_CACHE_SLOT_TILES_ADDR, r->x) = DP16(r, 0xDDu);
    r->y = DP16(r, 0xCDu);
    ABSI16(r, VRAM_TILE_DMA_QUEUE_ADDR, r->y) = ROM16(0x809539u + r->x);
    DP16(r, 0xCDu) = (uint16_t)(r->y + 2u);
    r->a = DP16(r, 0xDDu);
    before = r->a;
    soe_carry(r, (before & 0x8000u) != 0);
    r->a = soe_adc16(r, (uint16_t)(before << 1), DP16(r, 0xDDu));
    r->x = r->a;
    SOE_AT(0x9740);
    SOE_LOAD(0x9740, r->x);
    caller_db = r->db;
    r->a = ROM16(0xEC0001u + r->x);
    if ((int16_t)r->a < 0) {
        SOE_AT(0x974B);
        r->a = soe_adc16(r, r->a, 0x5900u);
        saved_a = r->a;
        SOE_PUSH(0x974E, saved_a);
        r->db = (uint8_t)saved_a;
        r->db = (uint8_t)(saved_a >> 8);
        r->a = DP16(r, 0xD1u);
        r->y = ROM16(0xEC0000u + r->x);
        r->x = r->a;
        SOE_LOAD(0x9758, r->x);
        r->a = soe_adc16(r, r->a, 0x0080u);
        DP16(r, 0xD1u) = r->a;
        r->a = ABSI16(r, DIRECT_PAGE_BLOCK_ADDR, r->y);
        if (r->a != 0) {
            SOE_AT(0x97A4);
            DP16(r, 0x12u) = r->a;
            soe_carry(r, (DP16(r, 0x12u) & 1u) != 0);
            DP16(r, 0x12u) >>= 1;
            if (!(r->p & SOE_C)) {
                SOE_AT(0x97B9);
                soe_carry(r, (DP16(r, 0x12u) & 1u) != 0);
                DP16(r, 0x12u) >>= 1;
                if (!(r->p & SOE_C)) {
                    SOE_AT(0x97DD);
                    RAM16(SPRITE_TILE_STAGING_BUF_ADDR + r->x) = ABSI16(r, 0x0001u, r->y);
                    RAM16(SPRITE_TILE_STAGING_BUF_ADDR + 2u + r->x) = ABSI16(r, 0x0003u, r->y);
                    r->a = soe_adc16(r, r->y, 4u);
                    r->y = r->a;
                } else {
                    SOE_AT(0x97BD);
                    RAM16(SPRITE_TILE_STAGING_BUF_ADDR + r->x) = ABSI16(r, 0x0001u, r->y);
                    RAM16(SPRITE_TILE_STAGING_BUF_ADDR + 2u + r->x) = r->d;
                    r->y += 2u;
                }
            } else {
                SOE_AT(0x97AA);
                soe_carry(r, (DP16(r, 0x12u) & 1u) != 0);
                DP16(r, 0x12u) >>= 1;
                if (!(r->p & SOE_C)) {
                    SOE_AT(0x97CD);
                    RAM16(SPRITE_TILE_STAGING_BUF_ADDR + r->x) = r->d;
                    RAM16(SPRITE_TILE_STAGING_BUF_ADDR + 2u + r->x) = ABSI16(r, 0x0001u, r->y);
                    r->y += 2u;
                } else {
                    SOE_AT(0x97AE);
                    RAM16(SPRITE_TILE_STAGING_BUF_ADDR + r->x) = r->d;
                    RAM16(SPRITE_TILE_STAGING_BUF_ADDR + 2u + r->x) = r->d;
                }
            }
            SOE_AT(0x97F0);
            soe_carry(r, (DP16(r, 0x12u) & 1u) != 0);
            DP16(r, 0x12u) >>= 1;
            if (!(r->p & SOE_C)) {
                SOE_AT(0x9803);
                soe_carry(r, (DP16(r, 0x12u) & 1u) != 0);
                DP16(r, 0x12u) >>= 1;
                if (!(r->p & SOE_C)) {
                    SOE_AT(0x9827);
                    RAM16(SPRITE_TILE_STAGING_BUF_ADDR + 4u + r->x) = ABSI16(r, 0x0001u, r->y);
                    RAM16(SPRITE_TILE_STAGING_BUF_ADDR + 6u + r->x) = ABSI16(r, 0x0003u, r->y);
                    r->a = soe_adc16(r, r->y, 4u);
                    r->y = r->a;
                } else {
                    SOE_AT(0x9807);
                    RAM16(SPRITE_TILE_STAGING_BUF_ADDR + 4u + r->x) = ABSI16(r, 0x0001u, r->y);
                    RAM16(SPRITE_TILE_STAGING_BUF_ADDR + 6u + r->x) = r->d;
                    r->y += 2u;
                }
            } else {
                SOE_AT(0x97F4);
                soe_carry(r, (DP16(r, 0x12u) & 1u) != 0);
                DP16(r, 0x12u) >>= 1;
                if (!(r->p & SOE_C)) {
                    SOE_AT(0x9817);
                    RAM16(SPRITE_TILE_STAGING_BUF_ADDR + 4u + r->x) = r->d;
                    RAM16(SPRITE_TILE_STAGING_BUF_ADDR + 6u + r->x) = ABSI16(r, 0x0001u, r->y);
                    r->y += 2u;
                } else {
                    SOE_AT(0x97F8);
                    RAM16(SPRITE_TILE_STAGING_BUF_ADDR + 4u + r->x) = r->d;
                    RAM16(SPRITE_TILE_STAGING_BUF_ADDR + 6u + r->x) = r->d;
                }
            }
            SOE_AT(0x983A);
            soe_carry(r, (DP16(r, 0x12u) & 1u) != 0);
            DP16(r, 0x12u) >>= 1;
            if (!(r->p & SOE_C)) {
                SOE_AT(0x984D);
                soe_carry(r, (DP16(r, 0x12u) & 1u) != 0);
                DP16(r, 0x12u) >>= 1;
                if (!(r->p & SOE_C)) {
                    SOE_AT(0x9871);
                    RAM16(SPRITE_TILE_STAGING_BUF_ADDR + 8u + r->x) = ABSI16(r, 0x0001u, r->y);
                    RAM16(SPRITE_TILE_STAGING_BUF_ADDR + 0x0Au + r->x) = ABSI16(r, 0x0003u, r->y);
                    r->a = soe_adc16(r, r->y, 4u);
                    r->y = r->a;
                } else {
                    SOE_AT(0x9851);
                    RAM16(SPRITE_TILE_STAGING_BUF_ADDR + 8u + r->x) = ABSI16(r, 0x0001u, r->y);
                    RAM16(SPRITE_TILE_STAGING_BUF_ADDR + 0x0Au + r->x) = r->d;
                    r->y += 2u;
                }
            } else {
                SOE_AT(0x983E);
                soe_carry(r, (DP16(r, 0x12u) & 1u) != 0);
                DP16(r, 0x12u) >>= 1;
                if (!(r->p & SOE_C)) {
                    SOE_AT(0x9861);
                    RAM16(SPRITE_TILE_STAGING_BUF_ADDR + 8u + r->x) = r->d;
                    RAM16(SPRITE_TILE_STAGING_BUF_ADDR + 0x0Au + r->x) = ABSI16(r, 0x0001u, r->y);
                    r->y += 2u;
                } else {
                    SOE_AT(0x9842);
                    RAM16(SPRITE_TILE_STAGING_BUF_ADDR + 8u + r->x) = r->d;
                    RAM16(SPRITE_TILE_STAGING_BUF_ADDR + 0x0Au + r->x) = r->d;
                }
            }
            SOE_AT(0x9884);
            soe_carry(r, (DP16(r, 0x12u) & 1u) != 0);
            DP16(r, 0x12u) >>= 1;
            if (!(r->p & SOE_C)) {
                SOE_AT(0x9897);
                soe_carry(r, (DP16(r, 0x12u) & 1u) != 0);
                DP16(r, 0x12u) >>= 1;
                if (!(r->p & SOE_C)) {
                    SOE_AT(0x98BB);
                    RAM16(SPRITE_TILE_STAGING_BUF_ADDR + 0x0Cu + r->x) = ABSI16(r, 0x0001u, r->y);
                    RAM16(SPRITE_TILE_STAGING_BUF_ADDR + 0x0Eu + r->x) = ABSI16(r, 0x0003u, r->y);
                    r->a = soe_adc16(r, r->y, 4u);
                    r->y = r->a;
                } else {
                    SOE_AT(0x989B);
                    RAM16(SPRITE_TILE_STAGING_BUF_ADDR + 0x0Cu + r->x) = ABSI16(r, 0x0001u, r->y);
                    RAM16(SPRITE_TILE_STAGING_BUF_ADDR + 0x0Eu + r->x) = r->d;
                    r->y += 2u;
                }
            } else {
                SOE_AT(0x9888);
                soe_carry(r, (DP16(r, 0x12u) & 1u) != 0);
                DP16(r, 0x12u) >>= 1;
                if (!(r->p & SOE_C)) {
                    SOE_AT(0x98AB);
                    RAM16(SPRITE_TILE_STAGING_BUF_ADDR + 0x0Cu + r->x) = r->d;
                    RAM16(SPRITE_TILE_STAGING_BUF_ADDR + 0x0Eu + r->x) = ABSI16(r, 0x0001u, r->y);
                    r->y += 2u;
                } else {
                    SOE_AT(0x988C);
                    RAM16(SPRITE_TILE_STAGING_BUF_ADDR + 0x0Cu + r->x) = r->d;
                    RAM16(SPRITE_TILE_STAGING_BUF_ADDR + 0x0Eu + r->x) = r->d;
                }
            }
        } else {
            SOE_AT(0x9763);
            RAM16(SPRITE_TILE_STAGING_BUF_ADDR + r->x) = ABSI16(r, 0x0001u, r->y);
            RAM16(SPRITE_TILE_STAGING_BUF_ADDR + 2u + r->x) = ABSI16(r, 0x0003u, r->y);
            RAM16(SPRITE_TILE_STAGING_BUF_ADDR + 4u + r->x) = ABSI16(r, 0x0005u, r->y);
            RAM16(SPRITE_TILE_STAGING_BUF_ADDR + 6u + r->x) = ABSI16(r, 0x0007u, r->y);
            RAM16(SPRITE_TILE_STAGING_BUF_ADDR + 8u + r->x) = ABSI16(r, 0x0009u, r->y);
            RAM16(SPRITE_TILE_STAGING_BUF_ADDR + 0x0Au + r->x) = ABSI16(r, 0x000Bu, r->y);
            RAM16(SPRITE_TILE_STAGING_BUF_ADDR + 0x0Cu + r->x) = ABSI16(r, 0x000Du, r->y);
            RAM16(SPRITE_TILE_STAGING_BUF_ADDR + 0x0Eu + r->x) = ABSI16(r, 0x000Fu, r->y);
            soe_carry(r, false);
            r->a = soe_adc16(r, r->y, 0x0010u);
            r->y = r->a;
        }
        SOE_AT(0x98CE);
        r->a = ABSI16(r, 0x0001u, r->y);
        if (r->a != 0) {
            SOE_AT(0x9914);
            DP16(r, 0x12u) = r->a;
            soe_carry(r, (DP16(r, 0x12u) & 1u) != 0);
            DP16(r, 0x12u) >>= 1;
            if (!(r->p & SOE_C)) {
                SOE_AT(0x9929);
                soe_carry(r, (DP16(r, 0x12u) & 1u) != 0);
                DP16(r, 0x12u) >>= 1;
                if (!(r->p & SOE_C)) {
                    SOE_AT(0x994D);
                    RAM16(SPRITE_TILE_STAGING_BUF_ADDR + 0x10u + r->x) = ABSI16(r, 0x0002u, r->y);
                    RAM16(SPRITE_TILE_STAGING_BUF_ADDR + 0x12u + r->x) = ABSI16(r, 0x0004u, r->y);
                    r->a = soe_adc16(r, r->y, 4u);
                    r->y = r->a;
                } else {
                    SOE_AT(0x992D);
                    RAM16(SPRITE_TILE_STAGING_BUF_ADDR + 0x10u + r->x) = ABSI16(r, 0x0002u, r->y);
                    RAM16(SPRITE_TILE_STAGING_BUF_ADDR + 0x12u + r->x) = r->d;
                    r->y += 2u;
                }
            } else {
                SOE_AT(0x991A);
                soe_carry(r, (DP16(r, 0x12u) & 1u) != 0);
                DP16(r, 0x12u) >>= 1;
                if (!(r->p & SOE_C)) {
                    SOE_AT(0x993D);
                    RAM16(SPRITE_TILE_STAGING_BUF_ADDR + 0x10u + r->x) = r->d;
                    RAM16(SPRITE_TILE_STAGING_BUF_ADDR + 0x12u + r->x) = ABSI16(r, 0x0002u, r->y);
                    r->y += 2u;
                } else {
                    SOE_AT(0x991E);
                    RAM16(SPRITE_TILE_STAGING_BUF_ADDR + 0x10u + r->x) = r->d;
                    RAM16(SPRITE_TILE_STAGING_BUF_ADDR + 0x12u + r->x) = r->d;
                }
            }
            SOE_AT(0x9960);
            soe_carry(r, (DP16(r, 0x12u) & 1u) != 0);
            DP16(r, 0x12u) >>= 1;
            if (!(r->p & SOE_C)) {
                SOE_AT(0x9973);
                soe_carry(r, (DP16(r, 0x12u) & 1u) != 0);
                DP16(r, 0x12u) >>= 1;
                if (!(r->p & SOE_C)) {
                    SOE_AT(0x9997);
                    RAM16(SPRITE_TILE_STAGING_BUF_ADDR + 0x14u + r->x) = ABSI16(r, 0x0002u, r->y);
                    RAM16(SPRITE_TILE_STAGING_BUF_ADDR + 0x16u + r->x) = ABSI16(r, 0x0004u, r->y);
                    r->a = soe_adc16(r, r->y, 4u);
                    r->y = r->a;
                } else {
                    SOE_AT(0x9977);
                    RAM16(SPRITE_TILE_STAGING_BUF_ADDR + 0x14u + r->x) = ABSI16(r, 0x0002u, r->y);
                    RAM16(SPRITE_TILE_STAGING_BUF_ADDR + 0x16u + r->x) = r->d;
                    r->y += 2u;
                }
            } else {
                SOE_AT(0x9964);
                soe_carry(r, (DP16(r, 0x12u) & 1u) != 0);
                DP16(r, 0x12u) >>= 1;
                if (!(r->p & SOE_C)) {
                    SOE_AT(0x9987);
                    RAM16(SPRITE_TILE_STAGING_BUF_ADDR + 0x14u + r->x) = r->d;
                    RAM16(SPRITE_TILE_STAGING_BUF_ADDR + 0x16u + r->x) = ABSI16(r, 0x0002u, r->y);
                    r->y += 2u;
                } else {
                    SOE_AT(0x9968);
                    RAM16(SPRITE_TILE_STAGING_BUF_ADDR + 0x14u + r->x) = r->d;
                    RAM16(SPRITE_TILE_STAGING_BUF_ADDR + 0x16u + r->x) = r->d;
                }
            }
            SOE_AT(0x99AA);
            soe_carry(r, (DP16(r, 0x12u) & 1u) != 0);
            DP16(r, 0x12u) >>= 1;
            if (!(r->p & SOE_C)) {
                SOE_AT(0x99BD);
                soe_carry(r, (DP16(r, 0x12u) & 1u) != 0);
                DP16(r, 0x12u) >>= 1;
                if (!(r->p & SOE_C)) {
                    SOE_AT(0x99E1);
                    RAM16(SPRITE_TILE_STAGING_BUF_ADDR + 0x18u + r->x) = ABSI16(r, 0x0002u, r->y);
                    RAM16(SPRITE_TILE_STAGING_BUF_ADDR + 0x1Au + r->x) = ABSI16(r, 0x0004u, r->y);
                    r->a = soe_adc16(r, r->y, 4u);
                    r->y = r->a;
                } else {
                    SOE_AT(0x99C1);
                    RAM16(SPRITE_TILE_STAGING_BUF_ADDR + 0x18u + r->x) = ABSI16(r, 0x0002u, r->y);
                    RAM16(SPRITE_TILE_STAGING_BUF_ADDR + 0x1Au + r->x) = r->d;
                    r->y += 2u;
                }
            } else {
                SOE_AT(0x99AE);
                soe_carry(r, (DP16(r, 0x12u) & 1u) != 0);
                DP16(r, 0x12u) >>= 1;
                if (!(r->p & SOE_C)) {
                    SOE_AT(0x99D1);
                    RAM16(SPRITE_TILE_STAGING_BUF_ADDR + 0x18u + r->x) = r->d;
                    RAM16(SPRITE_TILE_STAGING_BUF_ADDR + 0x1Au + r->x) = ABSI16(r, 0x0002u, r->y);
                    r->y += 2u;
                } else {
                    SOE_AT(0x99B2);
                    RAM16(SPRITE_TILE_STAGING_BUF_ADDR + 0x18u + r->x) = r->d;
                    RAM16(SPRITE_TILE_STAGING_BUF_ADDR + 0x1Au + r->x) = r->d;
                }
            }
            SOE_AT(0x99F4);
            soe_carry(r, (DP16(r, 0x12u) & 1u) != 0);
            DP16(r, 0x12u) >>= 1;
            if (!(r->p & SOE_C)) {
                SOE_AT(0x9A07);
                soe_carry(r, (DP16(r, 0x12u) & 1u) != 0);
                DP16(r, 0x12u) >>= 1;
                if (!(r->p & SOE_C)) {
                    SOE_AT(0x9A2B);
                    RAM16(SPRITE_TILE_STAGING_BUF_ADDR + 0x1Cu + r->x) = ABSI16(r, 0x0002u, r->y);
                    RAM16(SPRITE_TILE_STAGING_BUF_ADDR + 0x1Eu + r->x) = ABSI16(r, 0x0004u, r->y);
                    r->a = soe_adc16(r, r->y, 4u);
                    r->y = r->a;
                } else {
                    SOE_AT(0x9A0B);
                    RAM16(SPRITE_TILE_STAGING_BUF_ADDR + 0x1Cu + r->x) = ABSI16(r, 0x0002u, r->y);
                    RAM16(SPRITE_TILE_STAGING_BUF_ADDR + 0x1Eu + r->x) = r->d;
                    r->y += 2u;
                }
            } else {
                SOE_AT(0x99F8);
                soe_carry(r, (DP16(r, 0x12u) & 1u) != 0);
                DP16(r, 0x12u) >>= 1;
                if (!(r->p & SOE_C)) {
                    SOE_AT(0x9A1B);
                    RAM16(SPRITE_TILE_STAGING_BUF_ADDR + 0x1Cu + r->x) = r->d;
                    RAM16(SPRITE_TILE_STAGING_BUF_ADDR + 0x1Eu + r->x) = ABSI16(r, 0x0002u, r->y);
                    r->y += 2u;
                } else {
                    SOE_AT(0x99FC);
                    RAM16(SPRITE_TILE_STAGING_BUF_ADDR + 0x1Cu + r->x) = r->d;
                    RAM16(SPRITE_TILE_STAGING_BUF_ADDR + 0x1Eu + r->x) = r->d;
                }
            }
        } else {
            SOE_AT(0x98D3);
            RAM16(SPRITE_TILE_STAGING_BUF_ADDR + 0x10u + r->x) = ABSI16(r, 0x0002u, r->y);
            RAM16(SPRITE_TILE_STAGING_BUF_ADDR + 0x12u + r->x) = ABSI16(r, 0x0004u, r->y);
            RAM16(SPRITE_TILE_STAGING_BUF_ADDR + 0x14u + r->x) = ABSI16(r, 0x0006u, r->y);
            RAM16(SPRITE_TILE_STAGING_BUF_ADDR + 0x16u + r->x) = ABSI16(r, 0x0008u, r->y);
            RAM16(SPRITE_TILE_STAGING_BUF_ADDR + 0x18u + r->x) = ABSI16(r, 0x000Au, r->y);
            RAM16(SPRITE_TILE_STAGING_BUF_ADDR + 0x1Au + r->x) = ABSI16(r, 0x000Cu, r->y);
            RAM16(SPRITE_TILE_STAGING_BUF_ADDR + 0x1Cu + r->x) = ABSI16(r, 0x000Eu, r->y);
            RAM16(SPRITE_TILE_STAGING_BUF_ADDR + 0x1Eu + r->x) = ABSI16(r, 0x0010u, r->y);
            soe_carry(r, false);
            r->a = soe_adc16(r, r->y, 0x0010u);
            r->y = r->a;
        }
        SOE_AT(0x9A3E);
        r->a = ABSI16(r, 0x0002u, r->y);
        if (r->a != 0) {
            SOE_AT(0x9A84);
            DP16(r, 0x12u) = r->a;
            soe_carry(r, (DP16(r, 0x12u) & 1u) != 0);
            DP16(r, 0x12u) >>= 1;
            if (!(r->p & SOE_C)) {
                SOE_AT(0x9A99);
                soe_carry(r, (DP16(r, 0x12u) & 1u) != 0);
                DP16(r, 0x12u) >>= 1;
                if (!(r->p & SOE_C)) {
                    SOE_AT(0x9ABD);
                    RAM16(SPRITE_TILE_STAGING_BUF_ADDR + 0x20u + r->x) = ABSI16(r, 0x0003u, r->y);
                    RAM16(SPRITE_TILE_STAGING_BUF_ADDR + 0x22u + r->x) = ABSI16(r, 0x0005u, r->y);
                    r->a = soe_adc16(r, r->y, 4u);
                    r->y = r->a;
                } else {
                    SOE_AT(0x9A9D);
                    RAM16(SPRITE_TILE_STAGING_BUF_ADDR + 0x20u + r->x) = ABSI16(r, 0x0003u, r->y);
                    RAM16(SPRITE_TILE_STAGING_BUF_ADDR + 0x22u + r->x) = r->d;
                    r->y += 2u;
                }
            } else {
                SOE_AT(0x9A8A);
                soe_carry(r, (DP16(r, 0x12u) & 1u) != 0);
                DP16(r, 0x12u) >>= 1;
                if (!(r->p & SOE_C)) {
                    SOE_AT(0x9AAD);
                    RAM16(SPRITE_TILE_STAGING_BUF_ADDR + 0x20u + r->x) = r->d;
                    RAM16(SPRITE_TILE_STAGING_BUF_ADDR + 0x22u + r->x) = ABSI16(r, 0x0003u, r->y);
                    r->y += 2u;
                } else {
                    SOE_AT(0x9A8E);
                    RAM16(SPRITE_TILE_STAGING_BUF_ADDR + 0x20u + r->x) = r->d;
                    RAM16(SPRITE_TILE_STAGING_BUF_ADDR + 0x22u + r->x) = r->d;
                }
            }
            SOE_AT(0x9AD0);
            soe_carry(r, (DP16(r, 0x12u) & 1u) != 0);
            DP16(r, 0x12u) >>= 1;
            if (!(r->p & SOE_C)) {
                SOE_AT(0x9AE3);
                soe_carry(r, (DP16(r, 0x12u) & 1u) != 0);
                DP16(r, 0x12u) >>= 1;
                if (!(r->p & SOE_C)) {
                    SOE_AT(0x9B07);
                    RAM16(SPRITE_TILE_STAGING_BUF_ADDR + 0x24u + r->x) = ABSI16(r, 0x0003u, r->y);
                    RAM16(SPRITE_TILE_STAGING_BUF_ADDR + 0x26u + r->x) = ABSI16(r, 0x0005u, r->y);
                    r->a = soe_adc16(r, r->y, 4u);
                    r->y = r->a;
                } else {
                    SOE_AT(0x9AE7);
                    RAM16(SPRITE_TILE_STAGING_BUF_ADDR + 0x24u + r->x) = ABSI16(r, 0x0003u, r->y);
                    RAM16(SPRITE_TILE_STAGING_BUF_ADDR + 0x26u + r->x) = r->d;
                    r->y += 2u;
                }
            } else {
                SOE_AT(0x9AD4);
                soe_carry(r, (DP16(r, 0x12u) & 1u) != 0);
                DP16(r, 0x12u) >>= 1;
                if (!(r->p & SOE_C)) {
                    SOE_AT(0x9AF7);
                    RAM16(SPRITE_TILE_STAGING_BUF_ADDR + 0x24u + r->x) = r->d;
                    RAM16(SPRITE_TILE_STAGING_BUF_ADDR + 0x26u + r->x) = ABSI16(r, 0x0003u, r->y);
                    r->y += 2u;
                } else {
                    SOE_AT(0x9AD8);
                    RAM16(SPRITE_TILE_STAGING_BUF_ADDR + 0x24u + r->x) = r->d;
                    RAM16(SPRITE_TILE_STAGING_BUF_ADDR + 0x26u + r->x) = r->d;
                }
            }
            SOE_AT(0x9B1A);
            soe_carry(r, (DP16(r, 0x12u) & 1u) != 0);
            DP16(r, 0x12u) >>= 1;
            if (!(r->p & SOE_C)) {
                SOE_AT(0x9B2D);
                soe_carry(r, (DP16(r, 0x12u) & 1u) != 0);
                DP16(r, 0x12u) >>= 1;
                if (!(r->p & SOE_C)) {
                    SOE_AT(0x9B51);
                    RAM16(SPRITE_TILE_STAGING_BUF_ADDR + 0x28u + r->x) = ABSI16(r, 0x0003u, r->y);
                    RAM16(SPRITE_TILE_STAGING_BUF_ADDR + 0x2Au + r->x) = ABSI16(r, 0x0005u, r->y);
                    r->a = soe_adc16(r, r->y, 4u);
                    r->y = r->a;
                } else {
                    SOE_AT(0x9B31);
                    RAM16(SPRITE_TILE_STAGING_BUF_ADDR + 0x28u + r->x) = ABSI16(r, 0x0003u, r->y);
                    RAM16(SPRITE_TILE_STAGING_BUF_ADDR + 0x2Au + r->x) = r->d;
                    r->y += 2u;
                }
            } else {
                SOE_AT(0x9B1E);
                soe_carry(r, (DP16(r, 0x12u) & 1u) != 0);
                DP16(r, 0x12u) >>= 1;
                if (!(r->p & SOE_C)) {
                    SOE_AT(0x9B41);
                    RAM16(SPRITE_TILE_STAGING_BUF_ADDR + 0x28u + r->x) = r->d;
                    RAM16(SPRITE_TILE_STAGING_BUF_ADDR + 0x2Au + r->x) = ABSI16(r, 0x0003u, r->y);
                    r->y += 2u;
                } else {
                    SOE_AT(0x9B22);
                    RAM16(SPRITE_TILE_STAGING_BUF_ADDR + 0x28u + r->x) = r->d;
                    RAM16(SPRITE_TILE_STAGING_BUF_ADDR + 0x2Au + r->x) = r->d;
                }
            }
            SOE_AT(0x9B64);
            soe_carry(r, (DP16(r, 0x12u) & 1u) != 0);
            DP16(r, 0x12u) >>= 1;
            if (!(r->p & SOE_C)) {
                SOE_AT(0x9B77);
                soe_carry(r, (DP16(r, 0x12u) & 1u) != 0);
                DP16(r, 0x12u) >>= 1;
                if (!(r->p & SOE_C)) {
                    SOE_AT(0x9B9B);
                    RAM16(SPRITE_TILE_STAGING_BUF_ADDR + 0x2Cu + r->x) = ABSI16(r, 0x0003u, r->y);
                    RAM16(SPRITE_TILE_STAGING_BUF_ADDR + 0x2Eu + r->x) = ABSI16(r, 0x0005u, r->y);
                    r->a = soe_adc16(r, r->y, 4u);
                    r->y = r->a;
                } else {
                    SOE_AT(0x9B7B);
                    RAM16(SPRITE_TILE_STAGING_BUF_ADDR + 0x2Cu + r->x) = ABSI16(r, 0x0003u, r->y);
                    RAM16(SPRITE_TILE_STAGING_BUF_ADDR + 0x2Eu + r->x) = r->d;
                    r->y += 2u;
                }
            } else {
                SOE_AT(0x9B68);
                soe_carry(r, (DP16(r, 0x12u) & 1u) != 0);
                DP16(r, 0x12u) >>= 1;
                if (!(r->p & SOE_C)) {
                    SOE_AT(0x9B8B);
                    RAM16(SPRITE_TILE_STAGING_BUF_ADDR + 0x2Cu + r->x) = r->d;
                    RAM16(SPRITE_TILE_STAGING_BUF_ADDR + 0x2Eu + r->x) = ABSI16(r, 0x0003u, r->y);
                    r->y += 2u;
                } else {
                    SOE_AT(0x9B6C);
                    RAM16(SPRITE_TILE_STAGING_BUF_ADDR + 0x2Cu + r->x) = r->d;
                    RAM16(SPRITE_TILE_STAGING_BUF_ADDR + 0x2Eu + r->x) = r->d;
                }
            }
        } else {
            SOE_AT(0x9A43);
            RAM16(SPRITE_TILE_STAGING_BUF_ADDR + 0x20u + r->x) = ABSI16(r, 0x0003u, r->y);
            RAM16(SPRITE_TILE_STAGING_BUF_ADDR + 0x22u + r->x) = ABSI16(r, 0x0005u, r->y);
            RAM16(SPRITE_TILE_STAGING_BUF_ADDR + 0x24u + r->x) = ABSI16(r, 0x0007u, r->y);
            RAM16(SPRITE_TILE_STAGING_BUF_ADDR + 0x26u + r->x) = ABSI16(r, 0x0009u, r->y);
            RAM16(SPRITE_TILE_STAGING_BUF_ADDR + 0x28u + r->x) = ABSI16(r, 0x000Bu, r->y);
            RAM16(SPRITE_TILE_STAGING_BUF_ADDR + 0x2Au + r->x) = ABSI16(r, 0x000Du, r->y);
            RAM16(SPRITE_TILE_STAGING_BUF_ADDR + 0x2Cu + r->x) = ABSI16(r, 0x000Fu, r->y);
            RAM16(SPRITE_TILE_STAGING_BUF_ADDR + 0x2Eu + r->x) = ABSI16(r, 0x0011u, r->y);
            soe_carry(r, false);
            r->a = soe_adc16(r, r->y, 0x0010u);
            r->y = r->a;
        }
        SOE_AT(0x9BAE);
        r->a = ABSI16(r, 0x0003u, r->y);
        if (r->a != 0) {
            SOE_AT(0x9BF4);
            DP16(r, 0x12u) = r->a;
            soe_carry(r, (DP16(r, 0x12u) & 1u) != 0);
            DP16(r, 0x12u) >>= 1;
            if (!(r->p & SOE_C)) {
                SOE_AT(0x9C09);
                soe_carry(r, (DP16(r, 0x12u) & 1u) != 0);
                DP16(r, 0x12u) >>= 1;
                if (!(r->p & SOE_C)) {
                    SOE_AT(0x9C2D);
                    RAM16(SPRITE_TILE_STAGING_BUF_ADDR + 0x30u + r->x) = ABSI16(r, 0x0004u, r->y);
                    RAM16(SPRITE_TILE_STAGING_BUF_ADDR + 0x32u + r->x) = ABSI16(r, 0x0006u, r->y);
                    r->a = soe_adc16(r, r->y, 4u);
                    r->y = r->a;
                } else {
                    SOE_AT(0x9C0D);
                    RAM16(SPRITE_TILE_STAGING_BUF_ADDR + 0x30u + r->x) = ABSI16(r, 0x0004u, r->y);
                    RAM16(SPRITE_TILE_STAGING_BUF_ADDR + 0x32u + r->x) = r->d;
                    r->y += 2u;
                }
            } else {
                SOE_AT(0x9BFA);
                soe_carry(r, (DP16(r, 0x12u) & 1u) != 0);
                DP16(r, 0x12u) >>= 1;
                if (!(r->p & SOE_C)) {
                    SOE_AT(0x9C1D);
                    RAM16(SPRITE_TILE_STAGING_BUF_ADDR + 0x30u + r->x) = r->d;
                    RAM16(SPRITE_TILE_STAGING_BUF_ADDR + 0x32u + r->x) = ABSI16(r, 0x0004u, r->y);
                    r->y += 2u;
                } else {
                    SOE_AT(0x9BFE);
                    RAM16(SPRITE_TILE_STAGING_BUF_ADDR + 0x30u + r->x) = r->d;
                    RAM16(SPRITE_TILE_STAGING_BUF_ADDR + 0x32u + r->x) = r->d;
                }
            }
            SOE_AT(0x9C40);
            soe_carry(r, (DP16(r, 0x12u) & 1u) != 0);
            DP16(r, 0x12u) >>= 1;
            if (!(r->p & SOE_C)) {
                SOE_AT(0x9C53);
                soe_carry(r, (DP16(r, 0x12u) & 1u) != 0);
                DP16(r, 0x12u) >>= 1;
                if (!(r->p & SOE_C)) {
                    SOE_AT(0x9C77);
                    RAM16(SPRITE_TILE_STAGING_BUF_ADDR + 0x34u + r->x) = ABSI16(r, 0x0004u, r->y);
                    RAM16(SPRITE_TILE_STAGING_BUF_ADDR + 0x36u + r->x) = ABSI16(r, 0x0006u, r->y);
                    r->a = soe_adc16(r, r->y, 4u);
                    r->y = r->a;
                } else {
                    SOE_AT(0x9C57);
                    RAM16(SPRITE_TILE_STAGING_BUF_ADDR + 0x34u + r->x) = ABSI16(r, 0x0004u, r->y);
                    RAM16(SPRITE_TILE_STAGING_BUF_ADDR + 0x36u + r->x) = r->d;
                    r->y += 2u;
                }
            } else {
                SOE_AT(0x9C44);
                soe_carry(r, (DP16(r, 0x12u) & 1u) != 0);
                DP16(r, 0x12u) >>= 1;
                if (!(r->p & SOE_C)) {
                    SOE_AT(0x9C67);
                    RAM16(SPRITE_TILE_STAGING_BUF_ADDR + 0x34u + r->x) = r->d;
                    RAM16(SPRITE_TILE_STAGING_BUF_ADDR + 0x36u + r->x) = ABSI16(r, 0x0004u, r->y);
                    r->y += 2u;
                } else {
                    SOE_AT(0x9C48);
                    RAM16(SPRITE_TILE_STAGING_BUF_ADDR + 0x34u + r->x) = r->d;
                    RAM16(SPRITE_TILE_STAGING_BUF_ADDR + 0x36u + r->x) = r->d;
                }
            }
            SOE_AT(0x9C8A);
            soe_carry(r, (DP16(r, 0x12u) & 1u) != 0);
            DP16(r, 0x12u) >>= 1;
            if (!(r->p & SOE_C)) {
                SOE_AT(0x9C9D);
                soe_carry(r, (DP16(r, 0x12u) & 1u) != 0);
                DP16(r, 0x12u) >>= 1;
                if (!(r->p & SOE_C)) {
                    SOE_AT(0x9CC1);
                    RAM16(SPRITE_TILE_STAGING_BUF_ADDR + 0x38u + r->x) = ABSI16(r, 0x0004u, r->y);
                    RAM16(SPRITE_TILE_STAGING_BUF_ADDR + 0x3Au + r->x) = ABSI16(r, 0x0006u, r->y);
                    r->a = soe_adc16(r, r->y, 4u);
                    r->y = r->a;
                } else {
                    SOE_AT(0x9CA1);
                    RAM16(SPRITE_TILE_STAGING_BUF_ADDR + 0x38u + r->x) = ABSI16(r, 0x0004u, r->y);
                    RAM16(SPRITE_TILE_STAGING_BUF_ADDR + 0x3Au + r->x) = r->d;
                    r->y += 2u;
                }
            } else {
                SOE_AT(0x9C8E);
                soe_carry(r, (DP16(r, 0x12u) & 1u) != 0);
                DP16(r, 0x12u) >>= 1;
                if (!(r->p & SOE_C)) {
                    SOE_AT(0x9CB1);
                    RAM16(SPRITE_TILE_STAGING_BUF_ADDR + 0x38u + r->x) = r->d;
                    RAM16(SPRITE_TILE_STAGING_BUF_ADDR + 0x3Au + r->x) = ABSI16(r, 0x0004u, r->y);
                    r->y += 2u;
                } else {
                    SOE_AT(0x9C92);
                    RAM16(SPRITE_TILE_STAGING_BUF_ADDR + 0x38u + r->x) = r->d;
                    RAM16(SPRITE_TILE_STAGING_BUF_ADDR + 0x3Au + r->x) = r->d;
                }
            }
            SOE_AT(0x9CD4);
            soe_carry(r, (DP16(r, 0x12u) & 1u) != 0);
            DP16(r, 0x12u) >>= 1;
            if (!(r->p & SOE_C)) {
                SOE_AT(0x9CE7);
                soe_carry(r, (DP16(r, 0x12u) & 1u) != 0);
                DP16(r, 0x12u) >>= 1;
                if (!(r->p & SOE_C)) {
                    SOE_AT(0x9D0B);
                    RAM16(SPRITE_TILE_STAGING_BUF_ADDR + 0x3Cu + r->x) = ABSI16(r, 0x0004u, r->y);
                    RAM16(SPRITE_TILE_STAGING_BUF_ADDR + 0x3Eu + r->x) = ABSI16(r, 0x0006u, r->y);
                    r->a = soe_adc16(r, r->y, 4u);
                    r->y = r->a;
                } else {
                    SOE_AT(0x9CEB);
                    RAM16(SPRITE_TILE_STAGING_BUF_ADDR + 0x3Cu + r->x) = ABSI16(r, 0x0004u, r->y);
                    RAM16(SPRITE_TILE_STAGING_BUF_ADDR + 0x3Eu + r->x) = r->d;
                    r->y += 2u;
                }
            } else {
                SOE_AT(0x9CD8);
                soe_carry(r, (DP16(r, 0x12u) & 1u) != 0);
                DP16(r, 0x12u) >>= 1;
                if (!(r->p & SOE_C)) {
                    SOE_AT(0x9CFB);
                    RAM16(SPRITE_TILE_STAGING_BUF_ADDR + 0x3Cu + r->x) = r->d;
                    RAM16(SPRITE_TILE_STAGING_BUF_ADDR + 0x3Eu + r->x) = ABSI16(r, 0x0004u, r->y);
                    r->y += 2u;
                } else {
                    SOE_AT(0x9CDC);
                    RAM16(SPRITE_TILE_STAGING_BUF_ADDR + 0x3Cu + r->x) = r->d;
                    RAM16(SPRITE_TILE_STAGING_BUF_ADDR + 0x3Eu + r->x) = r->d;
                }
            }
        } else {
            SOE_AT(0x9BB3);
            RAM16(SPRITE_TILE_STAGING_BUF_ADDR + 0x30u + r->x) = ABSI16(r, 0x0004u, r->y);
            RAM16(SPRITE_TILE_STAGING_BUF_ADDR + 0x32u + r->x) = ABSI16(r, 0x0006u, r->y);
            RAM16(SPRITE_TILE_STAGING_BUF_ADDR + 0x34u + r->x) = ABSI16(r, 0x0008u, r->y);
            RAM16(SPRITE_TILE_STAGING_BUF_ADDR + 0x36u + r->x) = ABSI16(r, 0x000Au, r->y);
            RAM16(SPRITE_TILE_STAGING_BUF_ADDR + 0x38u + r->x) = ABSI16(r, 0x000Cu, r->y);
            RAM16(SPRITE_TILE_STAGING_BUF_ADDR + 0x3Au + r->x) = ABSI16(r, 0x000Eu, r->y);
            RAM16(SPRITE_TILE_STAGING_BUF_ADDR + 0x3Cu + r->x) = ABSI16(r, 0x0010u, r->y);
            RAM16(SPRITE_TILE_STAGING_BUF_ADDR + 0x3Eu + r->x) = ABSI16(r, 0x0012u, r->y);
            soe_carry(r, false);
            r->a = soe_adc16(r, r->y, 0x0010u);
            r->y = r->a;
        }
        SOE_AT(0x9D1E);
        r->a = ABSI16(r, 0x0004u, r->y);
        if (r->a != 0) {
            SOE_AT(0x9D64);
            DP16(r, 0x12u) = r->a;
            soe_carry(r, (DP16(r, 0x12u) & 1u) != 0);
            DP16(r, 0x12u) >>= 1;
            if (!(r->p & SOE_C)) {
                SOE_AT(0x9D79);
                soe_carry(r, (DP16(r, 0x12u) & 1u) != 0);
                DP16(r, 0x12u) >>= 1;
                if (!(r->p & SOE_C)) {
                    SOE_AT(0x9D9D);
                    RAM16(SPRITE_TILE_STAGING_BUF_ADDR + 0x40u + r->x) = ABSI16(r, 0x0005u, r->y);
                    RAM16(SPRITE_TILE_STAGING_BUF_ADDR + 0x42u + r->x) = ABSI16(r, 0x0007u, r->y);
                    r->a = soe_adc16(r, r->y, 4u);
                    r->y = r->a;
                } else {
                    SOE_AT(0x9D7D);
                    RAM16(SPRITE_TILE_STAGING_BUF_ADDR + 0x40u + r->x) = ABSI16(r, 0x0005u, r->y);
                    RAM16(SPRITE_TILE_STAGING_BUF_ADDR + 0x42u + r->x) = r->d;
                    r->y += 2u;
                }
            } else {
                SOE_AT(0x9D6A);
                soe_carry(r, (DP16(r, 0x12u) & 1u) != 0);
                DP16(r, 0x12u) >>= 1;
                if (!(r->p & SOE_C)) {
                    SOE_AT(0x9D8D);
                    RAM16(SPRITE_TILE_STAGING_BUF_ADDR + 0x40u + r->x) = r->d;
                    RAM16(SPRITE_TILE_STAGING_BUF_ADDR + 0x42u + r->x) = ABSI16(r, 0x0005u, r->y);
                    r->y += 2u;
                } else {
                    SOE_AT(0x9D6E);
                    RAM16(SPRITE_TILE_STAGING_BUF_ADDR + 0x40u + r->x) = r->d;
                    RAM16(SPRITE_TILE_STAGING_BUF_ADDR + 0x42u + r->x) = r->d;
                }
            }
            SOE_AT(0x9DB0);
            soe_carry(r, (DP16(r, 0x12u) & 1u) != 0);
            DP16(r, 0x12u) >>= 1;
            if (!(r->p & SOE_C)) {
                SOE_AT(0x9DC3);
                soe_carry(r, (DP16(r, 0x12u) & 1u) != 0);
                DP16(r, 0x12u) >>= 1;
                if (!(r->p & SOE_C)) {
                    SOE_AT(0x9DE7);
                    RAM16(SPRITE_TILE_STAGING_BUF_ADDR + 0x44u + r->x) = ABSI16(r, 0x0005u, r->y);
                    RAM16(SPRITE_TILE_STAGING_BUF_ADDR + 0x46u + r->x) = ABSI16(r, 0x0007u, r->y);
                    r->a = soe_adc16(r, r->y, 4u);
                    r->y = r->a;
                } else {
                    SOE_AT(0x9DC7);
                    RAM16(SPRITE_TILE_STAGING_BUF_ADDR + 0x44u + r->x) = ABSI16(r, 0x0005u, r->y);
                    RAM16(SPRITE_TILE_STAGING_BUF_ADDR + 0x46u + r->x) = r->d;
                    r->y += 2u;
                }
            } else {
                SOE_AT(0x9DB4);
                soe_carry(r, (DP16(r, 0x12u) & 1u) != 0);
                DP16(r, 0x12u) >>= 1;
                if (!(r->p & SOE_C)) {
                    SOE_AT(0x9DD7);
                    RAM16(SPRITE_TILE_STAGING_BUF_ADDR + 0x44u + r->x) = r->d;
                    RAM16(SPRITE_TILE_STAGING_BUF_ADDR + 0x46u + r->x) = ABSI16(r, 0x0005u, r->y);
                    r->y += 2u;
                } else {
                    SOE_AT(0x9DB8);
                    RAM16(SPRITE_TILE_STAGING_BUF_ADDR + 0x44u + r->x) = r->d;
                    RAM16(SPRITE_TILE_STAGING_BUF_ADDR + 0x46u + r->x) = r->d;
                }
            }
            SOE_AT(0x9DFA);
            soe_carry(r, (DP16(r, 0x12u) & 1u) != 0);
            DP16(r, 0x12u) >>= 1;
            if (!(r->p & SOE_C)) {
                SOE_AT(0x9E0D);
                soe_carry(r, (DP16(r, 0x12u) & 1u) != 0);
                DP16(r, 0x12u) >>= 1;
                if (!(r->p & SOE_C)) {
                    SOE_AT(0x9E31);
                    RAM16(SPRITE_TILE_STAGING_BUF_ADDR + 0x48u + r->x) = ABSI16(r, 0x0005u, r->y);
                    RAM16(SPRITE_TILE_STAGING_BUF_ADDR + 0x4Au + r->x) = ABSI16(r, 0x0007u, r->y);
                    r->a = soe_adc16(r, r->y, 4u);
                    r->y = r->a;
                } else {
                    SOE_AT(0x9E11);
                    RAM16(SPRITE_TILE_STAGING_BUF_ADDR + 0x48u + r->x) = ABSI16(r, 0x0005u, r->y);
                    RAM16(SPRITE_TILE_STAGING_BUF_ADDR + 0x4Au + r->x) = r->d;
                    r->y += 2u;
                }
            } else {
                SOE_AT(0x9DFE);
                soe_carry(r, (DP16(r, 0x12u) & 1u) != 0);
                DP16(r, 0x12u) >>= 1;
                if (!(r->p & SOE_C)) {
                    SOE_AT(0x9E21);
                    RAM16(SPRITE_TILE_STAGING_BUF_ADDR + 0x48u + r->x) = r->d;
                    RAM16(SPRITE_TILE_STAGING_BUF_ADDR + 0x4Au + r->x) = ABSI16(r, 0x0005u, r->y);
                    r->y += 2u;
                } else {
                    SOE_AT(0x9E02);
                    RAM16(SPRITE_TILE_STAGING_BUF_ADDR + 0x48u + r->x) = r->d;
                    RAM16(SPRITE_TILE_STAGING_BUF_ADDR + 0x4Au + r->x) = r->d;
                }
            }
            SOE_AT(0x9E44);
            soe_carry(r, (DP16(r, 0x12u) & 1u) != 0);
            DP16(r, 0x12u) >>= 1;
            if (!(r->p & SOE_C)) {
                SOE_AT(0x9E57);
                soe_carry(r, (DP16(r, 0x12u) & 1u) != 0);
                DP16(r, 0x12u) >>= 1;
                if (!(r->p & SOE_C)) {
                    SOE_AT(0x9E7B);
                    RAM16(SPRITE_TILE_STAGING_BUF_ADDR + 0x4Cu + r->x) = ABSI16(r, 0x0005u, r->y);
                    RAM16(SPRITE_TILE_STAGING_BUF_ADDR + 0x4Eu + r->x) = ABSI16(r, 0x0007u, r->y);
                    r->a = soe_adc16(r, r->y, 4u);
                    r->y = r->a;
                } else {
                    SOE_AT(0x9E5B);
                    RAM16(SPRITE_TILE_STAGING_BUF_ADDR + 0x4Cu + r->x) = ABSI16(r, 0x0005u, r->y);
                    RAM16(SPRITE_TILE_STAGING_BUF_ADDR + 0x4Eu + r->x) = r->d;
                    r->y += 2u;
                }
            } else {
                SOE_AT(0x9E48);
                soe_carry(r, (DP16(r, 0x12u) & 1u) != 0);
                DP16(r, 0x12u) >>= 1;
                if (!(r->p & SOE_C)) {
                    SOE_AT(0x9E6B);
                    RAM16(SPRITE_TILE_STAGING_BUF_ADDR + 0x4Cu + r->x) = r->d;
                    RAM16(SPRITE_TILE_STAGING_BUF_ADDR + 0x4Eu + r->x) = ABSI16(r, 0x0005u, r->y);
                    r->y += 2u;
                } else {
                    SOE_AT(0x9E4C);
                    RAM16(SPRITE_TILE_STAGING_BUF_ADDR + 0x4Cu + r->x) = r->d;
                    RAM16(SPRITE_TILE_STAGING_BUF_ADDR + 0x4Eu + r->x) = r->d;
                }
            }
        } else {
            SOE_AT(0x9D23);
            RAM16(SPRITE_TILE_STAGING_BUF_ADDR + 0x40u + r->x) = ABSI16(r, 0x0005u, r->y);
            RAM16(SPRITE_TILE_STAGING_BUF_ADDR + 0x42u + r->x) = ABSI16(r, 0x0007u, r->y);
            RAM16(SPRITE_TILE_STAGING_BUF_ADDR + 0x44u + r->x) = ABSI16(r, 0x0009u, r->y);
            RAM16(SPRITE_TILE_STAGING_BUF_ADDR + 0x46u + r->x) = ABSI16(r, 0x000Bu, r->y);
            RAM16(SPRITE_TILE_STAGING_BUF_ADDR + 0x48u + r->x) = ABSI16(r, 0x000Du, r->y);
            RAM16(SPRITE_TILE_STAGING_BUF_ADDR + 0x4Au + r->x) = ABSI16(r, 0x000Fu, r->y);
            RAM16(SPRITE_TILE_STAGING_BUF_ADDR + 0x4Cu + r->x) = ABSI16(r, 0x0011u, r->y);
            RAM16(SPRITE_TILE_STAGING_BUF_ADDR + 0x4Eu + r->x) = ABSI16(r, 0x0013u, r->y);
            soe_carry(r, false);
            r->a = soe_adc16(r, r->y, 0x0010u);
            r->y = r->a;
        }
        SOE_AT(0x9E8E);
        r->a = ABSI16(r, 0x0005u, r->y);
        if (r->a != 0) {
            SOE_AT(0x9ED4);
            DP16(r, 0x12u) = r->a;
            soe_carry(r, (DP16(r, 0x12u) & 1u) != 0);
            DP16(r, 0x12u) >>= 1;
            if (!(r->p & SOE_C)) {
                SOE_AT(0x9EE9);
                soe_carry(r, (DP16(r, 0x12u) & 1u) != 0);
                DP16(r, 0x12u) >>= 1;
                if (!(r->p & SOE_C)) {
                    SOE_AT(0x9F0D);
                    RAM16(LAVA_PALETTE_ROTATION_ADDR + r->x) = ABSI16(r, 0x0006u, r->y);
                    RAM16(LAVA_PALETTE_ROTATION_ADDR + 2u + r->x) = ABSI16(r, 0x0008u, r->y);
                    r->a = soe_adc16(r, r->y, 4u);
                    r->y = r->a;
                } else {
                    SOE_AT(0x9EED);
                    RAM16(LAVA_PALETTE_ROTATION_ADDR + r->x) = ABSI16(r, 0x0006u, r->y);
                    RAM16(LAVA_PALETTE_ROTATION_ADDR + 2u + r->x) = r->d;
                    r->y += 2u;
                }
            } else {
                SOE_AT(0x9EDA);
                soe_carry(r, (DP16(r, 0x12u) & 1u) != 0);
                DP16(r, 0x12u) >>= 1;
                if (!(r->p & SOE_C)) {
                    SOE_AT(0x9EFD);
                    RAM16(LAVA_PALETTE_ROTATION_ADDR + r->x) = r->d;
                    RAM16(LAVA_PALETTE_ROTATION_ADDR + 2u + r->x) = ABSI16(r, 0x0006u, r->y);
                    r->y += 2u;
                } else {
                    SOE_AT(0x9EDE);
                    RAM16(LAVA_PALETTE_ROTATION_ADDR + r->x) = r->d;
                    RAM16(LAVA_PALETTE_ROTATION_ADDR + 2u + r->x) = r->d;
                }
            }
            SOE_AT(0x9F20);
            soe_carry(r, (DP16(r, 0x12u) & 1u) != 0);
            DP16(r, 0x12u) >>= 1;
            if (!(r->p & SOE_C)) {
                SOE_AT(0x9F33);
                soe_carry(r, (DP16(r, 0x12u) & 1u) != 0);
                DP16(r, 0x12u) >>= 1;
                if (!(r->p & SOE_C)) {
                    SOE_AT(0x9F57);
                    RAM16(LAVA_PALETTE_ROTATION_ADDR + 4u + r->x) = ABSI16(r, 0x0006u, r->y);
                    RAM16(LAVA_PALETTE_ROTATION_ADDR + 6u + r->x) = ABSI16(r, 0x0008u, r->y);
                    r->a = soe_adc16(r, r->y, 4u);
                    r->y = r->a;
                } else {
                    SOE_AT(0x9F37);
                    RAM16(LAVA_PALETTE_ROTATION_ADDR + 4u + r->x) = ABSI16(r, 0x0006u, r->y);
                    RAM16(LAVA_PALETTE_ROTATION_ADDR + 6u + r->x) = r->d;
                    r->y += 2u;
                }
            } else {
                SOE_AT(0x9F24);
                soe_carry(r, (DP16(r, 0x12u) & 1u) != 0);
                DP16(r, 0x12u) >>= 1;
                if (!(r->p & SOE_C)) {
                    SOE_AT(0x9F47);
                    RAM16(LAVA_PALETTE_ROTATION_ADDR + 4u + r->x) = r->d;
                    RAM16(LAVA_PALETTE_ROTATION_ADDR + 6u + r->x) = ABSI16(r, 0x0006u, r->y);
                    r->y += 2u;
                } else {
                    SOE_AT(0x9F28);
                    RAM16(LAVA_PALETTE_ROTATION_ADDR + 4u + r->x) = r->d;
                    RAM16(LAVA_PALETTE_ROTATION_ADDR + 6u + r->x) = r->d;
                }
            }
            SOE_AT(0x9F6A);
            soe_carry(r, (DP16(r, 0x12u) & 1u) != 0);
            DP16(r, 0x12u) >>= 1;
            if (!(r->p & SOE_C)) {
                SOE_AT(0x9F7D);
                soe_carry(r, (DP16(r, 0x12u) & 1u) != 0);
                DP16(r, 0x12u) >>= 1;
                if (!(r->p & SOE_C)) {
                    SOE_AT(0x9FA1);
                    RAM16(LAVA_PALETTE_ROTATION_ADDR + 8u + r->x) = ABSI16(r, 0x0006u, r->y);
                    RAM16(LAVA_PALETTE_ROTATION_ADDR + 0x0Au + r->x) = ABSI16(r, 0x0008u, r->y);
                    r->a = soe_adc16(r, r->y, 4u);
                    r->y = r->a;
                } else {
                    SOE_AT(0x9F81);
                    RAM16(LAVA_PALETTE_ROTATION_ADDR + 8u + r->x) = ABSI16(r, 0x0006u, r->y);
                    RAM16(LAVA_PALETTE_ROTATION_ADDR + 0x0Au + r->x) = r->d;
                    r->y += 2u;
                }
            } else {
                SOE_AT(0x9F6E);
                soe_carry(r, (DP16(r, 0x12u) & 1u) != 0);
                DP16(r, 0x12u) >>= 1;
                if (!(r->p & SOE_C)) {
                    SOE_AT(0x9F91);
                    RAM16(LAVA_PALETTE_ROTATION_ADDR + 8u + r->x) = r->d;
                    RAM16(LAVA_PALETTE_ROTATION_ADDR + 0x0Au + r->x) = ABSI16(r, 0x0006u, r->y);
                    r->y += 2u;
                } else {
                    SOE_AT(0x9F72);
                    RAM16(LAVA_PALETTE_ROTATION_ADDR + 8u + r->x) = r->d;
                    RAM16(LAVA_PALETTE_ROTATION_ADDR + 0x0Au + r->x) = r->d;
                }
            }
            SOE_AT(0x9FB4);
            soe_carry(r, (DP16(r, 0x12u) & 1u) != 0);
            DP16(r, 0x12u) >>= 1;
            if (!(r->p & SOE_C)) {
                SOE_AT(0x9FC7);
                soe_carry(r, (DP16(r, 0x12u) & 1u) != 0);
                DP16(r, 0x12u) >>= 1;
                if (!(r->p & SOE_C)) {
                    SOE_AT(0x9FEB);
                    RAM16(LAVA_PALETTE_ROTATION_ADDR + 0x0Cu + r->x) = ABSI16(r, 0x0006u, r->y);
                    RAM16(LAVA_PALETTE_ROTATION_ADDR + 0x0Eu + r->x) = ABSI16(r, 0x0008u, r->y);
                    r->a = soe_adc16(r, r->y, 4u);
                    r->y = r->a;
                } else {
                    SOE_AT(0x9FCB);
                    RAM16(LAVA_PALETTE_ROTATION_ADDR + 0x0Cu + r->x) = ABSI16(r, 0x0006u, r->y);
                    RAM16(LAVA_PALETTE_ROTATION_ADDR + 0x0Eu + r->x) = r->d;
                    r->y += 2u;
                }
            } else {
                SOE_AT(0x9FB8);
                soe_carry(r, (DP16(r, 0x12u) & 1u) != 0);
                DP16(r, 0x12u) >>= 1;
                if (!(r->p & SOE_C)) {
                    SOE_AT(0x9FDB);
                    RAM16(LAVA_PALETTE_ROTATION_ADDR + 0x0Cu + r->x) = r->d;
                    RAM16(LAVA_PALETTE_ROTATION_ADDR + 0x0Eu + r->x) = ABSI16(r, 0x0006u, r->y);
                    r->y += 2u;
                } else {
                    SOE_AT(0x9FBC);
                    RAM16(LAVA_PALETTE_ROTATION_ADDR + 0x0Cu + r->x) = r->d;
                    RAM16(LAVA_PALETTE_ROTATION_ADDR + 0x0Eu + r->x) = r->d;
                }
            }
        } else {
            SOE_AT(0x9E93);
            RAM16(LAVA_PALETTE_ROTATION_ADDR + r->x) = ABSI16(r, 0x0006u, r->y);
            RAM16(LAVA_PALETTE_ROTATION_ADDR + 2u + r->x) = ABSI16(r, 0x0008u, r->y);
            RAM16(LAVA_PALETTE_ROTATION_ADDR + 4u + r->x) = ABSI16(r, 0x000Au, r->y);
            RAM16(LAVA_PALETTE_ROTATION_ADDR + 6u + r->x) = ABSI16(r, 0x000Cu, r->y);
            RAM16(LAVA_PALETTE_ROTATION_ADDR + 8u + r->x) = ABSI16(r, 0x000Eu, r->y);
            RAM16(LAVA_PALETTE_ROTATION_ADDR + 0x0Au + r->x) = ABSI16(r, 0x0010u, r->y);
            RAM16(LAVA_PALETTE_ROTATION_ADDR + 0x0Cu + r->x) = ABSI16(r, 0x0012u, r->y);
            RAM16(LAVA_PALETTE_ROTATION_ADDR + 0x0Eu + r->x) = ABSI16(r, 0x0014u, r->y);
            soe_carry(r, false);
            r->a = soe_adc16(r, r->y, 0x0010u);
            r->y = r->a;
        }
        SOE_AT(0x9FFE);
        r->a = ABSI16(r, 0x0006u, r->y);
        if (r->a != 0) {
            SOE_AT(0xA044);
            DP16(r, 0x12u) = r->a;
            soe_carry(r, (DP16(r, 0x12u) & 1u) != 0);
            DP16(r, 0x12u) >>= 1;
            if (!(r->p & SOE_C)) {
                SOE_AT(0xA059);
                soe_carry(r, (DP16(r, 0x12u) & 1u) != 0);
                DP16(r, 0x12u) >>= 1;
                if (!(r->p & SOE_C)) {
                    SOE_AT(0xA07D);
                    RAM16(CRYSTAL_PALETTE_CYCLE_ADDR + r->x) = ABSI16(r, 0x0007u, r->y);
                    RAM16(CRYSTAL_PALETTE_CYCLE_ADDR + 2u + r->x) = ABSI16(r, 0x0009u, r->y);
                    r->a = soe_adc16(r, r->y, 4u);
                    r->y = r->a;
                } else {
                    SOE_AT(0xA05D);
                    RAM16(CRYSTAL_PALETTE_CYCLE_ADDR + r->x) = ABSI16(r, 0x0007u, r->y);
                    RAM16(CRYSTAL_PALETTE_CYCLE_ADDR + 2u + r->x) = r->d;
                    r->y += 2u;
                }
            } else {
                SOE_AT(0xA04A);
                soe_carry(r, (DP16(r, 0x12u) & 1u) != 0);
                DP16(r, 0x12u) >>= 1;
                if (!(r->p & SOE_C)) {
                    SOE_AT(0xA06D);
                    RAM16(CRYSTAL_PALETTE_CYCLE_ADDR + r->x) = r->d;
                    RAM16(CRYSTAL_PALETTE_CYCLE_ADDR + 2u + r->x) = ABSI16(r, 0x0007u, r->y);
                    r->y += 2u;
                } else {
                    SOE_AT(0xA04E);
                    RAM16(CRYSTAL_PALETTE_CYCLE_ADDR + r->x) = r->d;
                    RAM16(CRYSTAL_PALETTE_CYCLE_ADDR + 2u + r->x) = r->d;
                }
            }
            SOE_AT(0xA090);
            soe_carry(r, (DP16(r, 0x12u) & 1u) != 0);
            DP16(r, 0x12u) >>= 1;
            if (!(r->p & SOE_C)) {
                SOE_AT(0xA0A3);
                soe_carry(r, (DP16(r, 0x12u) & 1u) != 0);
                DP16(r, 0x12u) >>= 1;
                if (!(r->p & SOE_C)) {
                    SOE_AT(0xA0C7);
                    RAM16(CRYSTAL_PALETTE_CYCLE_ADDR + 4u + r->x) = ABSI16(r, 0x0007u, r->y);
                    RAM16(CRYSTAL_PALETTE_CYCLE_ADDR + 6u + r->x) = ABSI16(r, 0x0009u, r->y);
                    r->a = soe_adc16(r, r->y, 4u);
                    r->y = r->a;
                } else {
                    SOE_AT(0xA0A7);
                    RAM16(CRYSTAL_PALETTE_CYCLE_ADDR + 4u + r->x) = ABSI16(r, 0x0007u, r->y);
                    RAM16(CRYSTAL_PALETTE_CYCLE_ADDR + 6u + r->x) = r->d;
                    r->y += 2u;
                }
            } else {
                SOE_AT(0xA094);
                soe_carry(r, (DP16(r, 0x12u) & 1u) != 0);
                DP16(r, 0x12u) >>= 1;
                if (!(r->p & SOE_C)) {
                    SOE_AT(0xA0B7);
                    RAM16(CRYSTAL_PALETTE_CYCLE_ADDR + 4u + r->x) = r->d;
                    RAM16(CRYSTAL_PALETTE_CYCLE_ADDR + 6u + r->x) = ABSI16(r, 0x0007u, r->y);
                    r->y += 2u;
                } else {
                    SOE_AT(0xA098);
                    RAM16(CRYSTAL_PALETTE_CYCLE_ADDR + 4u + r->x) = r->d;
                    RAM16(CRYSTAL_PALETTE_CYCLE_ADDR + 6u + r->x) = r->d;
                }
            }
            SOE_AT(0xA0DA);
            soe_carry(r, (DP16(r, 0x12u) & 1u) != 0);
            DP16(r, 0x12u) >>= 1;
            if (!(r->p & SOE_C)) {
                SOE_AT(0xA0ED);
                soe_carry(r, (DP16(r, 0x12u) & 1u) != 0);
                DP16(r, 0x12u) >>= 1;
                if (!(r->p & SOE_C)) {
                    SOE_AT(0xA111);
                    RAM16(CRYSTAL_PALETTE_CYCLE_ADDR + 8u + r->x) = ABSI16(r, 0x0007u, r->y);
                    RAM16(CRYSTAL_PALETTE_CYCLE_ADDR + 0x0Au + r->x) = ABSI16(r, 0x0009u, r->y);
                    r->a = soe_adc16(r, r->y, 4u);
                    r->y = r->a;
                } else {
                    SOE_AT(0xA0F1);
                    RAM16(CRYSTAL_PALETTE_CYCLE_ADDR + 8u + r->x) = ABSI16(r, 0x0007u, r->y);
                    RAM16(CRYSTAL_PALETTE_CYCLE_ADDR + 0x0Au + r->x) = r->d;
                    r->y += 2u;
                }
            } else {
                SOE_AT(0xA0DE);
                soe_carry(r, (DP16(r, 0x12u) & 1u) != 0);
                DP16(r, 0x12u) >>= 1;
                if (!(r->p & SOE_C)) {
                    SOE_AT(0xA101);
                    RAM16(CRYSTAL_PALETTE_CYCLE_ADDR + 8u + r->x) = r->d;
                    RAM16(CRYSTAL_PALETTE_CYCLE_ADDR + 0x0Au + r->x) = ABSI16(r, 0x0007u, r->y);
                    r->y += 2u;
                } else {
                    SOE_AT(0xA0E2);
                    RAM16(CRYSTAL_PALETTE_CYCLE_ADDR + 8u + r->x) = r->d;
                    RAM16(CRYSTAL_PALETTE_CYCLE_ADDR + 0x0Au + r->x) = r->d;
                }
            }
            SOE_AT(0xA124);
            soe_carry(r, (DP16(r, 0x12u) & 1u) != 0);
            DP16(r, 0x12u) >>= 1;
            if (!(r->p & SOE_C)) {
                SOE_AT(0xA137);
                soe_carry(r, (DP16(r, 0x12u) & 1u) != 0);
                DP16(r, 0x12u) >>= 1;
                if (!(r->p & SOE_C)) {
                    SOE_AT(0xA15B);
                    RAM16(CRYSTAL_PALETTE_CYCLE_ADDR + 0x0Cu + r->x) = ABSI16(r, 0x0007u, r->y);
                    RAM16(CRYSTAL_PALETTE_CYCLE_ADDR + 0x0Eu + r->x) = ABSI16(r, 0x0009u, r->y);
                    r->a = soe_adc16(r, r->y, 4u);
                    r->y = r->a;
                } else {
                    SOE_AT(0xA13B);
                    RAM16(CRYSTAL_PALETTE_CYCLE_ADDR + 0x0Cu + r->x) = ABSI16(r, 0x0007u, r->y);
                    RAM16(CRYSTAL_PALETTE_CYCLE_ADDR + 0x0Eu + r->x) = r->d;
                    r->y += 2u;
                }
            } else {
                SOE_AT(0xA128);
                soe_carry(r, (DP16(r, 0x12u) & 1u) != 0);
                DP16(r, 0x12u) >>= 1;
                if (!(r->p & SOE_C)) {
                    SOE_AT(0xA14B);
                    RAM16(CRYSTAL_PALETTE_CYCLE_ADDR + 0x0Cu + r->x) = r->d;
                    RAM16(CRYSTAL_PALETTE_CYCLE_ADDR + 0x0Eu + r->x) = ABSI16(r, 0x0007u, r->y);
                    r->y += 2u;
                } else {
                    SOE_AT(0xA12C);
                    RAM16(CRYSTAL_PALETTE_CYCLE_ADDR + 0x0Cu + r->x) = r->d;
                    RAM16(CRYSTAL_PALETTE_CYCLE_ADDR + 0x0Eu + r->x) = r->d;
                }
            }
        } else {
            SOE_AT(0xA003);
            RAM16(CRYSTAL_PALETTE_CYCLE_ADDR + r->x) = ABSI16(r, 0x0007u, r->y);
            RAM16(CRYSTAL_PALETTE_CYCLE_ADDR + 2u + r->x) = ABSI16(r, 0x0009u, r->y);
            RAM16(CRYSTAL_PALETTE_CYCLE_ADDR + 4u + r->x) = ABSI16(r, 0x000Bu, r->y);
            RAM16(CRYSTAL_PALETTE_CYCLE_ADDR + 6u + r->x) = ABSI16(r, 0x000Du, r->y);
            RAM16(CRYSTAL_PALETTE_CYCLE_ADDR + 8u + r->x) = ABSI16(r, 0x000Fu, r->y);
            RAM16(CRYSTAL_PALETTE_CYCLE_ADDR + 0x0Au + r->x) = ABSI16(r, 0x0011u, r->y);
            RAM16(CRYSTAL_PALETTE_CYCLE_ADDR + 0x0Cu + r->x) = ABSI16(r, 0x0013u, r->y);
            RAM16(CRYSTAL_PALETTE_CYCLE_ADDR + 0x0Eu + r->x) = ABSI16(r, 0x0015u, r->y);
            soe_carry(r, false);
            r->a = soe_adc16(r, r->y, 0x0010u);
            r->y = r->a;
        }
        SOE_AT(0xA16E);
        r->a = ABSI16(r, 0x0007u, r->y);
        if (r->a != 0) {
            SOE_AT(0xA1B4);
            DP16(r, 0x12u) = r->a;
            soe_carry(r, (DP16(r, 0x12u) & 1u) != 0);
            DP16(r, 0x12u) >>= 1;
            if (!(r->p & SOE_C)) {
                SOE_AT(0xA1C9);
                soe_carry(r, (DP16(r, 0x12u) & 1u) != 0);
                DP16(r, 0x12u) >>= 1;
                if (!(r->p & SOE_C)) {
                    SOE_AT(0xA1ED);
                    RAM16(HDMA_SKY_GRADIENT_TABLE_ADDR + r->x) = ABSI16(r, 0x0008u, r->y);
                    RAM16(HDMA_SKY_GRADIENT_TABLE_ADDR + 2u + r->x) = ABSI16(r, 0x000Au, r->y);
                    r->a = soe_adc16(r, r->y, 4u);
                    r->y = r->a;
                } else {
                    SOE_AT(0xA1CD);
                    RAM16(HDMA_SKY_GRADIENT_TABLE_ADDR + r->x) = ABSI16(r, 0x0008u, r->y);
                    RAM16(HDMA_SKY_GRADIENT_TABLE_ADDR + 2u + r->x) = r->d;
                    r->y += 2u;
                }
            } else {
                SOE_AT(0xA1BA);
                soe_carry(r, (DP16(r, 0x12u) & 1u) != 0);
                DP16(r, 0x12u) >>= 1;
                if (!(r->p & SOE_C)) {
                    SOE_AT(0xA1DD);
                    RAM16(HDMA_SKY_GRADIENT_TABLE_ADDR + r->x) = r->d;
                    RAM16(HDMA_SKY_GRADIENT_TABLE_ADDR + 2u + r->x) = ABSI16(r, 0x0008u, r->y);
                    r->y += 2u;
                } else {
                    SOE_AT(0xA1BE);
                    RAM16(HDMA_SKY_GRADIENT_TABLE_ADDR + r->x) = r->d;
                    RAM16(HDMA_SKY_GRADIENT_TABLE_ADDR + 2u + r->x) = r->d;
                }
            }
            SOE_AT(0xA200);
            soe_carry(r, (DP16(r, 0x12u) & 1u) != 0);
            DP16(r, 0x12u) >>= 1;
            if (!(r->p & SOE_C)) {
                SOE_AT(0xA213);
                soe_carry(r, (DP16(r, 0x12u) & 1u) != 0);
                DP16(r, 0x12u) >>= 1;
                if (!(r->p & SOE_C)) {
                    SOE_AT(0xA237);
                    RAM16(HDMA_SKY_GRADIENT_TABLE_ADDR + 4u + r->x) = ABSI16(r, 0x0008u, r->y);
                    RAM16(HDMA_SKY_GRADIENT_TABLE_ADDR + 6u + r->x) = ABSI16(r, 0x000Au, r->y);
                    r->a = soe_adc16(r, r->y, 4u);
                    r->y = r->a;
                } else {
                    SOE_AT(0xA217);
                    RAM16(HDMA_SKY_GRADIENT_TABLE_ADDR + 4u + r->x) = ABSI16(r, 0x0008u, r->y);
                    RAM16(HDMA_SKY_GRADIENT_TABLE_ADDR + 6u + r->x) = r->d;
                    r->y += 2u;
                }
            } else {
                SOE_AT(0xA204);
                soe_carry(r, (DP16(r, 0x12u) & 1u) != 0);
                DP16(r, 0x12u) >>= 1;
                if (!(r->p & SOE_C)) {
                    SOE_AT(0xA227);
                    RAM16(HDMA_SKY_GRADIENT_TABLE_ADDR + 4u + r->x) = r->d;
                    RAM16(HDMA_SKY_GRADIENT_TABLE_ADDR + 6u + r->x) = ABSI16(r, 0x0008u, r->y);
                    r->y += 2u;
                } else {
                    SOE_AT(0xA208);
                    RAM16(HDMA_SKY_GRADIENT_TABLE_ADDR + 4u + r->x) = r->d;
                    RAM16(HDMA_SKY_GRADIENT_TABLE_ADDR + 6u + r->x) = r->d;
                }
            }
            SOE_AT(0xA24A);
            soe_carry(r, (DP16(r, 0x12u) & 1u) != 0);
            DP16(r, 0x12u) >>= 1;
            if (!(r->p & SOE_C)) {
                SOE_AT(0xA25D);
                soe_carry(r, (DP16(r, 0x12u) & 1u) != 0);
                DP16(r, 0x12u) >>= 1;
                if (!(r->p & SOE_C)) {
                    SOE_AT(0xA281);
                    RAM16(HDMA_SKY_GRADIENT_TABLE_ADDR + 8u + r->x) = ABSI16(r, 0x0008u, r->y);
                    RAM16(HDMA_SKY_GRADIENT_TABLE_ADDR + 0x0Au + r->x) = ABSI16(r, 0x000Au, r->y);
                    r->a = soe_adc16(r, r->y, 4u);
                    r->y = r->a;
                } else {
                    SOE_AT(0xA261);
                    RAM16(HDMA_SKY_GRADIENT_TABLE_ADDR + 8u + r->x) = ABSI16(r, 0x0008u, r->y);
                    RAM16(HDMA_SKY_GRADIENT_TABLE_ADDR + 0x0Au + r->x) = r->d;
                    r->y += 2u;
                }
            } else {
                SOE_AT(0xA24E);
                soe_carry(r, (DP16(r, 0x12u) & 1u) != 0);
                DP16(r, 0x12u) >>= 1;
                if (!(r->p & SOE_C)) {
                    SOE_AT(0xA271);
                    RAM16(HDMA_SKY_GRADIENT_TABLE_ADDR + 8u + r->x) = r->d;
                    RAM16(HDMA_SKY_GRADIENT_TABLE_ADDR + 0x0Au + r->x) = ABSI16(r, 0x0008u, r->y);
                    r->y += 2u;
                } else {
                    SOE_AT(0xA252);
                    RAM16(HDMA_SKY_GRADIENT_TABLE_ADDR + 8u + r->x) = r->d;
                    RAM16(HDMA_SKY_GRADIENT_TABLE_ADDR + 0x0Au + r->x) = r->d;
                }
            }
            SOE_AT(0xA294);
            soe_carry(r, (DP16(r, 0x12u) & 1u) != 0);
            DP16(r, 0x12u) >>= 1;
            if (!(r->p & SOE_C)) {
                SOE_AT(0xA2A7);
                soe_carry(r, (DP16(r, 0x12u) & 1u) != 0);
                DP16(r, 0x12u) >>= 1;
                if (!(r->p & SOE_C)) {
                    SOE_AT(0xA2CB);
                    RAM16(HDMA_SKY_GRADIENT_TABLE_ADDR + 0x0Cu + r->x) = ABSI16(r, 0x0008u, r->y);
                    RAM16(HDMA_SKY_GRADIENT_TABLE_ADDR + 0x0Eu + r->x) = ABSI16(r, 0x000Au, r->y);
                    r->a = soe_adc16(r, r->y, 4u);
                    r->y = r->a;
                    SOE_AT(0xA2DE);
                    r->db = caller_db;
                    soe_nz8(r, caller_db);
                    r->p &= (uint8_t)~(SOE_M | SOE_X);
                    return;
                }
                SOE_AT(0xA2AB);
                RAM16(HDMA_SKY_GRADIENT_TABLE_ADDR + 0x0Cu + r->x) = ABSI16(r, 0x0008u, r->y);
                RAM16(HDMA_SKY_GRADIENT_TABLE_ADDR + 0x0Eu + r->x) = r->d;
                r->a = r->d;
                r->y += 2u;
                SOE_AT(0xA2DE);
                r->db = caller_db;
                soe_nz8(r, caller_db);
                r->p &= (uint8_t)~(SOE_M | SOE_X);
                return;
            }
            SOE_AT(0xA298);
            soe_carry(r, (DP16(r, 0x12u) & 1u) != 0);
            DP16(r, 0x12u) >>= 1;
            if (!(r->p & SOE_C)) {
                SOE_AT(0xA2BB);
                RAM16(HDMA_SKY_GRADIENT_TABLE_ADDR + 0x0Cu + r->x) = r->d;
                r->a = ABSI16(r, 0x0008u, r->y);
                RAM16(HDMA_SKY_GRADIENT_TABLE_ADDR + 0x0Eu + r->x) = r->a;
                r->y += 2u;
                SOE_AT(0xA2DE);
                r->db = caller_db;
                soe_nz8(r, caller_db);
                r->p &= (uint8_t)~(SOE_M | SOE_X);
                return;
            }
            SOE_AT(0xA29C);
            RAM16(HDMA_SKY_GRADIENT_TABLE_ADDR + 0x0Cu + r->x) = r->d;
            RAM16(HDMA_SKY_GRADIENT_TABLE_ADDR + 0x0Eu + r->x) = r->d;
            r->a = r->d;
            SOE_AT(0xA2DE);
            r->db = caller_db;
            soe_nz8(r, caller_db);
            r->p &= (uint8_t)~(SOE_M | SOE_X);
            return;
        }
        SOE_AT(0xA173);
        RAM16(HDMA_SKY_GRADIENT_TABLE_ADDR + r->x) = ABSI16(r, 0x0008u, r->y);
        RAM16(HDMA_SKY_GRADIENT_TABLE_ADDR + 2u + r->x) = ABSI16(r, 0x000Au, r->y);
        RAM16(HDMA_SKY_GRADIENT_TABLE_ADDR + 4u + r->x) = ABSI16(r, 0x000Cu, r->y);
        RAM16(HDMA_SKY_GRADIENT_TABLE_ADDR + 6u + r->x) = ABSI16(r, 0x000Eu, r->y);
        RAM16(HDMA_SKY_GRADIENT_TABLE_ADDR + 8u + r->x) = ABSI16(r, 0x0010u, r->y);
        RAM16(HDMA_SKY_GRADIENT_TABLE_ADDR + 0x0Au + r->x) = ABSI16(r, 0x0012u, r->y);
        RAM16(HDMA_SKY_GRADIENT_TABLE_ADDR + 0x0Cu + r->x) = ABSI16(r, 0x0014u, r->y);
        RAM16(HDMA_SKY_GRADIENT_TABLE_ADDR + 0x0Eu + r->x) = ABSI16(r, 0x0016u, r->y);
        soe_carry(r, false);
        r->a = soe_adc16(r, r->y, 0x0010u);
        r->y = r->a;
        SOE_AT(0xA2DE);
        r->db = caller_db;
        soe_nz8(r, caller_db);
        r->p &= (uint8_t)~(SOE_M | SOE_X);
        return;
    }
    SOE_AT(0x9748);
    SOE_AT(0xA2E0);
    r->a = soe_adc16(r, r->a, 0xD900u);
    saved_a_2 = r->a;
    SOE_PUSH(0xA2E3, saved_a_2);
    r->db = (uint8_t)saved_a_2;
    r->db = (uint8_t)(saved_a_2 >> 8);
    r->a = DP16(r, 0xD1u);
    r->y = ROM16(0xEC0000u + r->x);
    r->x = r->a;
    SOE_LOAD(0xA2ED, r->x);
    r->a = soe_adc16(r, r->a, 0x0080u);
    DP16(r, 0xD1u) = r->a;
    RAM16(SPRITE_TILE_STAGING_BUF_ADDR + r->x) = ABSI16(r, DIRECT_PAGE_BLOCK_ADDR, r->y);
    RAM16(SPRITE_TILE_STAGING_BUF_ADDR + 2u + r->x) = ABSI16(r, 0x0002u, r->y);
    RAM16(SPRITE_TILE_STAGING_BUF_ADDR + 4u + r->x) = ABSI16(r, 0x0004u, r->y);
    RAM16(SPRITE_TILE_STAGING_BUF_ADDR + 6u + r->x) = ABSI16(r, 0x0006u, r->y);
    RAM16(SPRITE_TILE_STAGING_BUF_ADDR + 8u + r->x) = ABSI16(r, 0x0008u, r->y);
    RAM16(SPRITE_TILE_STAGING_BUF_ADDR + 0x0Au + r->x) = ABSI16(r, 0x000Au, r->y);
    RAM16(SPRITE_TILE_STAGING_BUF_ADDR + 0x0Cu + r->x) = ABSI16(r, 0x000Cu, r->y);
    RAM16(SPRITE_TILE_STAGING_BUF_ADDR + 0x0Eu + r->x) = ABSI16(r, 0x000Eu, r->y);
    RAM16(SPRITE_TILE_STAGING_BUF_ADDR + 0x10u + r->x) = ABSI16(r, 0x0010u, r->y);
    RAM16(SPRITE_TILE_STAGING_BUF_ADDR + 0x12u + r->x) = ABSI16(r, 0x0012u, r->y);
    RAM16(SPRITE_TILE_STAGING_BUF_ADDR + 0x14u + r->x) = ABSI16(r, 0x0014u, r->y);
    RAM16(SPRITE_TILE_STAGING_BUF_ADDR + 0x16u + r->x) = ABSI16(r, 0x0016u, r->y);
    RAM16(SPRITE_TILE_STAGING_BUF_ADDR + 0x18u + r->x) = ABSI16(r, 0x0018u, r->y);
    RAM16(SPRITE_TILE_STAGING_BUF_ADDR + 0x1Au + r->x) = ABSI16(r, 0x001Au, r->y);
    RAM16(SPRITE_TILE_STAGING_BUF_ADDR + 0x1Cu + r->x) = ABSI16(r, 0x001Cu, r->y);
    RAM16(SPRITE_TILE_STAGING_BUF_ADDR + 0x1Eu + r->x) = ABSI16(r, 0x001Eu, r->y);
    RAM16(SPRITE_TILE_STAGING_BUF_ADDR + 0x20u + r->x) = ABSI16(r, 0x0020u, r->y);
    RAM16(SPRITE_TILE_STAGING_BUF_ADDR + 0x22u + r->x) = ABSI16(r, 0x0022u, r->y);
    RAM16(SPRITE_TILE_STAGING_BUF_ADDR + 0x24u + r->x) = ABSI16(r, 0x0024u, r->y);
    RAM16(SPRITE_TILE_STAGING_BUF_ADDR + 0x26u + r->x) = ABSI16(r, 0x0026u, r->y);
    RAM16(SPRITE_TILE_STAGING_BUF_ADDR + 0x28u + r->x) = ABSI16(r, 0x0028u, r->y);
    RAM16(SPRITE_TILE_STAGING_BUF_ADDR + 0x2Au + r->x) = ABSI16(r, 0x002Au, r->y);
    RAM16(SPRITE_TILE_STAGING_BUF_ADDR + 0x2Cu + r->x) = ABSI16(r, 0x002Cu, r->y);
    RAM16(SPRITE_TILE_STAGING_BUF_ADDR + 0x2Eu + r->x) = ABSI16(r, 0x002Eu, r->y);
    RAM16(SPRITE_TILE_STAGING_BUF_ADDR + 0x30u + r->x) = ABSI16(r, 0x0030u, r->y);
    RAM16(SPRITE_TILE_STAGING_BUF_ADDR + 0x32u + r->x) = ABSI16(r, 0x0032u, r->y);
    RAM16(SPRITE_TILE_STAGING_BUF_ADDR + 0x34u + r->x) = ABSI16(r, 0x0034u, r->y);
    RAM16(SPRITE_TILE_STAGING_BUF_ADDR + 0x36u + r->x) = ABSI16(r, 0x0036u, r->y);
    RAM16(SPRITE_TILE_STAGING_BUF_ADDR + 0x38u + r->x) = ABSI16(r, 0x0038u, r->y);
    RAM16(SPRITE_TILE_STAGING_BUF_ADDR + 0x3Au + r->x) = ABSI16(r, 0x003Au, r->y);
    RAM16(SPRITE_TILE_STAGING_BUF_ADDR + 0x3Cu + r->x) = ABSI16(r, 0x003Cu, r->y);
    RAM16(SPRITE_TILE_STAGING_BUF_ADDR + 0x3Eu + r->x) = ABSI16(r, 0x003Eu, r->y);
    RAM16(SPRITE_TILE_STAGING_BUF_ADDR + 0x40u + r->x) = ABSI16(r, 0x0040u, r->y);
    RAM16(SPRITE_TILE_STAGING_BUF_ADDR + 0x42u + r->x) = ABSI16(r, 0x0042u, r->y);
    RAM16(SPRITE_TILE_STAGING_BUF_ADDR + 0x44u + r->x) = ABSI16(r, 0x0044u, r->y);
    RAM16(SPRITE_TILE_STAGING_BUF_ADDR + 0x46u + r->x) = ABSI16(r, 0x0046u, r->y);
    RAM16(SPRITE_TILE_STAGING_BUF_ADDR + 0x48u + r->x) = ABSI16(r, 0x0048u, r->y);
    RAM16(SPRITE_TILE_STAGING_BUF_ADDR + 0x4Au + r->x) = ABSI16(r, 0x004Au, r->y);
    RAM16(SPRITE_TILE_STAGING_BUF_ADDR + 0x4Cu + r->x) = ABSI16(r, 0x004Cu, r->y);
    RAM16(SPRITE_TILE_STAGING_BUF_ADDR + 0x4Eu + r->x) = ABSI16(r, 0x004Eu, r->y);
    RAM16(LAVA_PALETTE_ROTATION_ADDR + r->x) = ABSI16(r, 0x0050u, r->y);
    RAM16(LAVA_PALETTE_ROTATION_ADDR + 2u + r->x) = ABSI16(r, 0x0052u, r->y);
    RAM16(LAVA_PALETTE_ROTATION_ADDR + 4u + r->x) = ABSI16(r, 0x0054u, r->y);
    RAM16(LAVA_PALETTE_ROTATION_ADDR + 6u + r->x) = ABSI16(r, 0x0056u, r->y);
    RAM16(LAVA_PALETTE_ROTATION_ADDR + 8u + r->x) = ABSI16(r, 0x0058u, r->y);
    RAM16(LAVA_PALETTE_ROTATION_ADDR + 0x0Au + r->x) = ABSI16(r, 0x005Au, r->y);
    RAM16(LAVA_PALETTE_ROTATION_ADDR + 0x0Cu + r->x) = ABSI16(r, 0x005Cu, r->y);
    RAM16(LAVA_PALETTE_ROTATION_ADDR + 0x0Eu + r->x) = ABSI16(r, 0x005Eu, r->y);
    RAM16(CRYSTAL_PALETTE_CYCLE_ADDR + r->x) = ABSI16(r, 0x0060u, r->y);
    RAM16(CRYSTAL_PALETTE_CYCLE_ADDR + 2u + r->x) = ABSI16(r, 0x0062u, r->y);
    RAM16(CRYSTAL_PALETTE_CYCLE_ADDR + 4u + r->x) = ABSI16(r, 0x0064u, r->y);
    RAM16(CRYSTAL_PALETTE_CYCLE_ADDR + 6u + r->x) = ABSI16(r, 0x0066u, r->y);
    RAM16(CRYSTAL_PALETTE_CYCLE_ADDR + 8u + r->x) = ABSI16(r, 0x0068u, r->y);
    RAM16(CRYSTAL_PALETTE_CYCLE_ADDR + 0x0Au + r->x) = ABSI16(r, 0x006Au, r->y);
    RAM16(CRYSTAL_PALETTE_CYCLE_ADDR + 0x0Cu + r->x) = ABSI16(r, 0x006Cu, r->y);
    RAM16(CRYSTAL_PALETTE_CYCLE_ADDR + 0x0Eu + r->x) = ABSI16(r, 0x006Eu, r->y);
    RAM16(HDMA_SKY_GRADIENT_TABLE_ADDR + r->x) = ABSI16(r, 0x0070u, r->y);
    RAM16(HDMA_SKY_GRADIENT_TABLE_ADDR + 2u + r->x) = ABSI16(r, 0x0072u, r->y);
    RAM16(HDMA_SKY_GRADIENT_TABLE_ADDR + 4u + r->x) = ABSI16(r, 0x0074u, r->y);
    RAM16(HDMA_SKY_GRADIENT_TABLE_ADDR + 6u + r->x) = ABSI16(r, 0x0076u, r->y);
    RAM16(HDMA_SKY_GRADIENT_TABLE_ADDR + 8u + r->x) = ABSI16(r, 0x0078u, r->y);
    RAM16(HDMA_SKY_GRADIENT_TABLE_ADDR + 0x0Au + r->x) = ABSI16(r, 0x007Au, r->y);
    RAM16(HDMA_SKY_GRADIENT_TABLE_ADDR + 0x0Cu + r->x) = ABSI16(r, 0x007Cu, r->y);
    r->a = ABSI16(r, 0x007Eu, r->y);
    RAM16(HDMA_SKY_GRADIENT_TABLE_ADDR + 0x0Eu + r->x) = r->a;
    r->db = caller_db;
    soe_nz8(r, caller_db);
    r->p &= (uint8_t)~(SOE_M | SOE_X);
}
