/*
 * $80:BE30 mode7_flight_scene_load_assets_and_dma_init, RTS, 16-bit A, 16-bit X and Y.
 * Mode 7 flight scene graphics DMA and VRAM asset loader.
 *
 * Loads Mode 7 flight overworld assets into video memory. Enqueues background tile planes and aircraft sprites via
 * hardware DMA, initializes color palette cycles, and kicks off the Mode 7 projection matrix state machine.
 *
 * Drafted from the asm by tools/c-to-rom/draft.mts; the description is the knowledge entry's (confirmed).
 */
#include "soe.h"
#include "soe_ram.h"

#define CGADD       0x2121u
#define MDMAEN      0x420Bu

void vram_dma_upload_tile_block_bind(soe_regs r);   /* $80:8650 */
void cgram_palette_dma_enqueue_or_immediate_bind(soe_regs r);   /* $80:85FA */
void sprite_tile_vram_dma_enqueue_bind(soe_regs r);   /* $90:CFB8 */
void palette_cycle_setup_bind(soe_regs r);   /* $90:D50F */

SOE_ENTRY_DB(mode7_flight_scene_load_assets_and_dma_init, 0x80C0D0, 0x8085FA)

SOE_BIND(mode7_flight_scene_load_assets_and_dma_init, 0x80BE30, RTS)
{
    uint16_t before;
    uint16_t before_2;
    uint16_t before_3;

    SOE_AT(0xBE30);
    soe_call_rts(0x80C0D0u, r);   /* mode7_scene_subsystems_init_and_map_load */
    r->p |= SOE_M;
    DP16(r, 0x26u) = ABS16(r, MODE7_DEPARTURE_MAP_OFFSET_X_ADDR);
    soe_set_a8(r, ABS8(r, MODE7_DEPARTURE_MAP_OFFSET_Y_ADDR));
    DP8(r, 0x28u) = SOE_A8(r);
    DP16(r, 0x2Eu) = 0x4000u;
    r->p &= (uint8_t)~SOE_M;
    r->x = 0x2000u;
    soe_nz16(r, r->x);
    vram_dma_upload_tile_block_bind(soe_pass(r));
    r->p |= SOE_M;
    DP16(r, 0x26u) = ABS16(r, MODE7_ARRIVAL_MAP_OFFSET_X_ADDR);
    soe_set_a8(r, ABS8(r, MODE7_ARRIVAL_MAP_OFFSET_Y_ADDR));
    DP8(r, 0x28u) = SOE_A8(r);
    DP16(r, 0x2Eu) = 0x6000u;
    r->p &= (uint8_t)~SOE_M;
    r->x = 0x0200u;
    soe_nz16(r, r->x);
    vram_dma_upload_tile_block_bind(soe_pass(r));
    r->p |= SOE_M;
    DP16(r, 0x26u) = ABS16(r, MODE7_CAMERA_WAYPOINT_X_ADDR);
    soe_set_a8(r, ABS8(r, MODE7_CAMERA_WAYPOINT_Y_ADDR));
    DP8(r, 0x28u) = SOE_A8(r);
    DP16(r, 0x2Eu) = 0x0010u;
    r->p &= (uint8_t)~SOE_M;
    r->x = 0x0020u;
    soe_nz16(r, r->x);
    cgram_palette_dma_enqueue_or_immediate_bind(soe_pass(r));
    r->p |= SOE_M;
    DP16(r, 0x26u) = 0x6BBBu;
    DP8(r, 0x28u) = 0xC5u;
    DP16(r, 0x2Eu) = 0x6800u;
    soe_set_a8(r, 0xC5u);
    r->p &= (uint8_t)~SOE_M;
    r->x = 0x0800u;
    soe_nz16(r, r->x);
    vram_dma_upload_tile_block_bind(soe_pass(r));
    r->p |= SOE_M;
    DP16(r, 0x26u) = 0x781Du;
    DP8(r, 0x28u) = 0xC4u;
    DP16(r, 0x2Eu) = 0x00B0u;
    soe_set_a8(r, 0xC4u);
    r->p &= (uint8_t)~SOE_M;
    r->x = 0x0040u;
    soe_nz16(r, r->x);
    cgram_palette_dma_enqueue_or_immediate_bind(soe_pass(r));
    r->p |= SOE_M;
    DP16(r, 0x26u) = 0x6FBBu;
    DP8(r, 0x28u) = 0xC5u;
    DP16(r, 0x2Eu) = 0x6C00u;
    soe_set_a8(r, 0xC5u);
    r->p &= (uint8_t)~SOE_M;
    r->x = 0x0800u;
    soe_nz16(r, r->x);
    vram_dma_upload_tile_block_bind(soe_pass(r));
    r->a = ABS16(r, MODE7_FLIGHT_STATE_ADDR);
    soe_cmp16(r, r->a, 2u);
    if ((int16_t)(r->a - 2u) >= 0) {
        SOE_AT(0xBED6);
        soe_cmp16(r, r->a, 4u);
        if (r->a == 4u) {
            goto at_BF40;
        }
        SOE_AT(0xBEDB);
        soe_cmp16(r, r->a, 5u);
        if (r->a == 5u) {
            goto at_BF40;
        }
        SOE_AT(0xBEE0);
        soe_cmp16(r, r->a, 0x0014u);
        if ((int16_t)(r->a - 0x0014u) < 0) {
            SOE_AT(0xBEED);
            soe_cmp16(r, r->a, 0x000Au);
            if ((int16_t)(r->a - 0x000Au) >= 0) {
                goto at_BF5B;
            }
            SOE_AT(0xBEF2);
            r->a = 0xAD0Bu;
            r->x = 0u;
            soe_nz16(r, r->x);
            sprite_tile_vram_dma_enqueue_bind(soe_pass(r));
            r->x = RAM16(DOG_FORM_INDEX_ADDR);
            SOE_LOAD(0xBF00, r->x);
            r->a = ROM16(0x80BF0Eu + r->x);
            r->x = 2u;
            soe_nz16(r, r->x);
            sprite_tile_vram_dma_enqueue_bind(soe_pass(r));
            goto at_BF5B;
        }
        SOE_AT(0xBEE5);
        if (RAM16(INTRO_CREDITS_LINE_MODE_ADDR) != 0) {
            SOE_AT(0xBEEB);
            goto at_BF40;
        }
    }
    SOE_AT(0xBF1A);
    if (RAM16(INTRO_CREDITS_LINE_MODE_ADDR) == 0) {
        SOE_AT(0xBF20);
        r->a = 0xC8ABu;
        r->x = 0u;
        soe_nz16(r, r->x);
        sprite_tile_vram_dma_enqueue_bind(soe_pass(r));
        r->a = 0xC8EBu;
        r->x = 2u;
        soe_nz16(r, r->x);
        sprite_tile_vram_dma_enqueue_bind(soe_pass(r));
        r->a = 0xC8CBu;
        r->x = 4u;
        soe_nz16(r, r->x);
        sprite_tile_vram_dma_enqueue_bind(soe_pass(r));
        goto at_BF5B;
    }
at_BF40:
    SOE_AT(0xBF40);
    RAM16(INTRO_CREDITS_LINE_MODE_ADDR) = 1u;
    r->a = 0xBB8Bu;
    r->x = 0u;
    soe_nz16(r, r->x);
    sprite_tile_vram_dma_enqueue_bind(soe_pass(r));
    r->a = 0xBBABu;
    r->x = 2u;
    soe_nz16(r, r->x);
    sprite_tile_vram_dma_enqueue_bind(soe_pass(r));
at_BF5B:
    SOE_AT(0xBF5B);
    r->p |= SOE_M;
    ABS8(r, CGRAM_DMA_LOCK_ADDR)++;
    soe_db_write8(r, CGADD, 0u);
    soe_db_write16(r, 0x4315u, 0x0200u);
    soe_db_write16(r, 0x4312u, 0x6187u);
    soe_db_write8(r, 0x4314u, 0x7Eu);
    soe_db_write16(r, 0x4310u, 0x3B80u);
    soe_db_write8(r, MDMAEN, 2u);
    ABS8(r, CGRAM_DMA_LOCK_ADDR)--;
    soe_set_a8(r, 2u);
    r->p &= (uint8_t)~SOE_M;
    r->a = ABS16(r, MODE7_FLIGHT_STATE_ADDR);
    r->x = 0x3B80u;
    if ((int16_t)(r->a - 0x0014u) >= 0) {
        SOE_AT(0xBF8C);
        soe_cmp16(r, r->a, 0x0016u);
        if ((int16_t)(r->a - 0x0016u) < 0) {
            SOE_AT(0xBF91);
            r->x = 0x01FEu;
            soe_nz16(r, r->x);
            do {
                SOE_AT_LOOP(0xBF94, r);
                r->a = RAM16(SPRITE_CGRAM_SHADOW_ADDR + r->x);
                DP16(r, 0x02u) = r->a;
                DP16(r, 0x04u) = r->a & 0x001Fu;
                r->a = (DP16(r, 0x02u) >> 1) & 0x01E0u;
                DP16(r, 0x06u) = r->a;
                soe_carry(r, false);
                r->a = soe_adc16(r, (r->a >> 1) & 0x00E0u, DP16(r, 0x06u));
                DP16(r, 0x04u) = r->a | DP16(r, 0x04u);
                r->a = DP16(r, 0x02u);
                before = r->a;
                r->a = ((before >> 1) & 0x3C00u) | DP16(r, 0x04u);
                RAM16(SPRITE_CGRAM_SHADOW_ADDR + r->x) = r->a;
                r->x -= 2u;
                soe_nz16(r, r->x);
                soe_carry(r, (before & 1u) != 0);
            } while ((int16_t)r->x >= 0);
            SOE_AT(0xBFC2);
            goto at_C052;
        }
    }
    SOE_AT(0xBFC5);
    soe_cmp16(r, r->a, 0x0016u);
    if (r->a != 0x0016u) {
        SOE_AT(0xC01B);
        soe_cmp16(r, r->a, 0x0017u);
        if (r->a != 0x0017u) {
            goto at_C06D;
        }
        SOE_AT(0xC020);
        r->x = 0x01FEu;
        soe_nz16(r, r->x);
        do {
            SOE_AT_LOOP(0xC023, r);
            r->a = RAM16(SPRITE_CGRAM_SHADOW_ADDR + r->x);
            DP16(r, 0x02u) = r->a;
            DP16(r, 0x04u) = r->a & 0x001Fu;
            r->a = (DP16(r, 0x02u) >> 1) & 0x3C00u;
            DP16(r, 0x06u) = r->a;
            soe_carry(r, false);
            r->a = soe_adc16(r, (r->a >> 1) & 0x1C00u, DP16(r, 0x06u));
            DP16(r, 0x04u) = r->a | DP16(r, 0x04u);
            r->a = DP16(r, 0x02u) >> 1;
            before_3 = r->a;
            r->a = ((before_3 >> 1) & 0x00E0u) | DP16(r, 0x04u);
            RAM16(SPRITE_CGRAM_SHADOW_ADDR + r->x) = r->a;
            r->x -= 2u;
            soe_nz16(r, r->x);
            soe_carry(r, (before_3 & 1u) != 0);
        } while ((int16_t)r->x >= 0);
    } else {
        SOE_AT(0xBFCA);
        DP16(r, 0x26u) = 0x6187u;
        DP16(r, 0x28u) = 0x007Eu;
        DP16(r, 0x2Eu) = 0u;
        DP16(r, 0x30u) = 0u;
        r->a = 0u;
        r->x = 0x0200u;
        soe_nz16(r, r->x);
        cgram_palette_dma_enqueue_or_immediate_bind(soe_pass(r));
        r->x = 0x01FEu;
        soe_nz16(r, r->x);
        do {
            SOE_AT_LOOP(0xBFE8, r);
            r->a = RAM16(SPRITE_CGRAM_SHADOW_ADDR + r->x);
            DP16(r, 0x02u) = r->a;
            DP16(r, 0x04u) = r->a & 0x001Fu;
            r->a = (DP16(r, 0x02u) >> 1) & 0x01E0u;
            DP16(r, 0x06u) = r->a;
            soe_carry(r, false);
            r->a = soe_adc16(r, (r->a >> 2) & 0x00E0u, DP16(r, 0x06u));
            DP16(r, 0x04u) = r->a | DP16(r, 0x04u);
            r->a = DP16(r, 0x02u) >> 1;
            before_2 = r->a;
            r->a = ((before_2 >> 1) & 0x1C00u) | DP16(r, 0x04u);
            RAM16(SPRITE_CGRAM_SHADOW_ADDR + r->x) = r->a;
            r->x -= 2u;
            soe_nz16(r, r->x);
            soe_carry(r, (before_2 & 1u) != 0);
        } while ((int16_t)r->x >= 0);
        SOE_AT(0xC018);
    }
at_C052:
    SOE_AT(0xC052);
    DP16(r, 0x26u) = 0x6187u;
    DP16(r, 0x28u) = 0x007Eu;
    DP16(r, 0x2Eu) = 0u;
    DP16(r, 0x30u) = 0u;
    r->a = 0u;
    r->x = 0x0200u;
    soe_nz16(r, r->x);
    cgram_palette_dma_enqueue_or_immediate_bind(soe_pass(r));
at_C06D:
    SOE_AT(0xC06D);
    r->a = ABS16(r, MODE7_FLIGHT_STATE_ADDR);
    soe_cmp16(r, r->a, 0x000Au);
    if (r->a == 0x000Au) {
        SOE_AT(0xC0B4);
        return;
    }
    SOE_AT(0xC075);
    DP16(r, 0x02u) = 0x000Cu;
    DP16(r, 0x04u) = 0x000Du;
    DP16(r, 0x06u) = 3u;
    DP16(r, 0x08u) = 8u;
    r->a = 8u;
    soe_nz16(r, r->a);
    palette_cycle_setup_bind(soe_pass(r));
    DP16(r, 0x04u) = 8u;
    DP16(r, 0x06u) = 3u;
    DP16(r, 0x08u) = 0x000Au;
    r->a = 0x000Au;
    soe_nz16(r, r->a);
    palette_cycle_setup_bind(soe_pass(r));
    DP16(r, 0x04u) = 5u;
    DP16(r, 0x06u) = 3u;
    DP16(r, 0x08u) = 0x000Fu;
    r->a = 0x000Fu;
    soe_nz16(r, r->a);
    palette_cycle_setup_bind(soe_pass(r));
}
