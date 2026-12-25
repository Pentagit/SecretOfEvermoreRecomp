/*
 * $91:C899 collision_tilemap_spatial_raycast_and_barrier_test, RTL, 8-bit A, 16-bit X and Y.
 * Raycasts projectile and spell trajectories across room tilemap collision masks to detect terrain impacts.
 *
 * Low confidence — Raycasts projectile and spell trajectories across room tilemap collision masks to detect terrain
 * impacts.
 *
 * Drafted from the asm by tools/c-to-rom/draft.mts; the description is the knowledge entry's (guess).
 */
#include "soe.h"
#include "soe_ram.h"

SOE_OWN_DB(collision_tilemap_spatial_raycast_and_barrier_test)

SOE_BIND(collision_tilemap_spatial_raycast_and_barrier_test, 0x91C899, RTL)
{
    uint8_t caller_db;

    SOE_AT(0xC899);
    caller_db = r->db;
    r->db = 0x7Eu;
    r->p &= (uint8_t)~SOE_M;
    r->a = RAM16(HDMA_WINDOW_ACTIVE_BUFFER_PTR_ADDR) ^ RAM16(HDMA_WINDOW_BUFFER_XOR_MASK_ADDR);
    RAM16(HDMA_WINDOW_ACTIVE_BUFFER_PTR_ADDR) = r->a;
    RAM16(HDMA_WINDOW_ACTIVE_BUFFER_END_ADDR) = (uint16_t)(r->a + 0x0200u);
    r->x = RAM16(HDMA_WINDOW_ACTIVE_BUFFER_PTR_ADDR);
    if (RAM16(BARRIER_WINDOW_MODE_ADDR) == 0) {
        SOE_AT(0xC8BD);
        r->x = RAM16(HDMA_WINDOW_ACTIVE_BUFFER_PTR_ADDR);
        RAM16(r->x) = 1u;
        RAM16(0x0002u + r->x) = 1u;
        RAM16(0x0004u + r->x) = 1u;
        RAM16(0x0006u + r->x) = 1u;
        RAM16(0x0008u + r->x) = 1u;
        r->a = RAM16(BARRIER_RADIUS_ADDR);
        if (r->a < 0x00C0u) {
            SOE_AT(0xC8DC);
            r->a = (uint16_t)(r->a << 1);
            DP16(r, 0x0Au) = r->a;
            r->a = (uint16_t)(r->a + RAM16(BARRIER_SCANLINE_OFFSET_ADDR) + RAM16(HDMA_WINDOW_ACTIVE_BUFFER_PTR_ADDR) - 0xFFFFu);
            if (r->a < RAM16(HDMA_WINDOW_ACTIVE_BUFFER_END_ADDR)) {
                SOE_AT(0xC8F0);
                RAM16(r->a) = 0x0100u;
                RAM16(0x0002u + r->a) = 0x0100u;
                RAM16(0x0004u + r->a) = 0x0100u;
                RAM16(0x0006u + r->a) = 0x0100u;
                RAM16(0x0008u + r->a) = 0x0100u;
                RAM16(0x000Au + r->a) = 0x0100u;
                RAM16(0x000Cu + r->a) = 0x0100u;
                r->x = r->a;
            }
            SOE_AT(0xC909);
            r->a = (uint16_t)(RAM16(BARRIER_SCANLINE_OFFSET_ADDR) - DP16(r, 0x0Au) + RAM16(HDMA_WINDOW_ACTIVE_BUFFER_PTR_ADDR));
            r->a -= 0x0010u;
            if (r->a >= RAM16(HDMA_WINDOW_ACTIVE_BUFFER_PTR_ADDR)) {
                SOE_AT(0xC91C);
                RAM16(r->a) = 1u;
                RAM16(0x0002u + r->a) = 1u;
                RAM16(0x0004u + r->a) = 1u;
                RAM16(0x0006u + r->a) = 1u;
                RAM16(0x0008u + r->a) = 1u;
                RAM16(0x000Au + r->a) = 1u;
                RAM16(0x000Cu + r->a) = 1u;
                r->x = r->a;
            }
        }
    } else {
        SOE_AT(0xC8BA);
    }
    SOE_AT(0xC935);
    RAM16(BARRIER_APERTURE_RADIUS_X_ADDR) = 0u;
    RAM16(BARRIER_APERTURE_RADIUS_Y_ADDR) = RAM16(BARRIER_RADIUS_ADDR);
    RAM16(BARRIER_BRESENHAM_ERR_ADDR) = (uint16_t)(1u - RAM16(BARRIER_RADIUS_ADDR));
    RAM16(BARRIER_BRESENHAM_DX_ADDR) = 3u;
    soe_carry(r, false);
    r->a = soe_adc16(r, (uint16_t)((RAM16(BARRIER_RADIUS_ADDR) << 1) ^ 0xFFFFu), 6u);
    RAM16(BARRIER_BRESENHAM_DY_ADDR) = r->a;
    r->y = 0u;
    for (;;) {
        SOE_AT_LOOP(0xC9B9, r);
        r->a = (uint16_t)((RAM16(BARRIER_APERTURE_RADIUS_X_ADDR) << 1) + RAM16(BARRIER_SCANLINE_OFFSET_ADDR));
        if (r->a >= 0x01C0u) {
            SOE_AT(0xC9C6);
            r->a = 0x01C0u;
        }
        SOE_AT(0xC9C9);
        RAM16(BARRIER_WINDOW_QUADRANT_3_X_ADDR) = r->a;
        soe_carry(r, false);
        r->a = soe_adc16(r, (uint16_t)((RAM16(BARRIER_APERTURE_RADIUS_X_ADDR) ^ 0xFFFFu) << 1),
            RAM16(BARRIER_SCANLINE_OFFSET_ADDR));
        if (!(r->p & SOE_C)) {
            SOE_AT(0xC9D9);
            r->a = 0x01FEu;
        }
        SOE_AT(0xC9DC);
        RAM16(BARRIER_WINDOW_QUADRANT_1_X_ADDR) = r->a & 0x01FFu;
        r->a = (uint16_t)((RAM16(BARRIER_APERTURE_RADIUS_Y_ADDR) << 1) + RAM16(BARRIER_SCANLINE_OFFSET_ADDR));
        if (r->a >= 0x01C0u) {
            SOE_AT(0xC9EF);
            r->a = 0x01C0u;
        }
        SOE_AT(0xC9F2);
        RAM16(BARRIER_WINDOW_QUADRANT_4_X_ADDR) = r->a;
        soe_carry(r, false);
        r->a = soe_adc16(r, (uint16_t)((RAM16(BARRIER_APERTURE_RADIUS_Y_ADDR) ^ 0xFFFFu) << 1),
            RAM16(BARRIER_SCANLINE_OFFSET_ADDR));
        if (!(r->p & SOE_C)) {
            SOE_AT(0xCA02);
            r->a = 0x01FEu;
        }
        SOE_AT(0xCA05);
        RAM16(BARRIER_WINDOW_QUADRANT_2_X_ADDR) = r->a & 0x01FFu;
        r->p |= SOE_M;
        soe_carry(r, false);
        soe_set_a8(r, soe_adc8(r, RAM8(BARRIER_APERTURE_RADIUS_X_ADDR), RAM8(BARRIER_WINDOW_CENTER_X_ADDR)));
        r->x = (uint16_t)(RAM16(BARRIER_WINDOW_QUADRANT_4_X_ADDR) + RAM16(HDMA_WINDOW_ACTIVE_BUFFER_PTR_ADDR));
        if (r->p & SOE_C) {
            SOE_AT(0xCA1E);
            soe_set_a8(r, 0xFFu);
        }
        SOE_AT(0xCA20);
        RAM8(0x0001u + r->x) = SOE_A8(r);
        soe_carry(r, false);
        soe_set_a8(r, soe_adc8(r, RAM8(BARRIER_APERTURE_RADIUS_X_ADDR) ^ 0xFFu, RAM8(BARRIER_WINDOW_CENTER_X_ADDR)));
        if (!(r->p & SOE_C)) {
            SOE_AT(0xCA2E);
            soe_set_a8(r, 1u);
        }
        SOE_AT(0xCA30);
        RAM8(r->x) = SOE_A8(r);
        r->p &= (uint8_t)~SOE_M;
        r->p |= SOE_M;
        soe_carry(r, false);
        soe_set_a8(r, soe_adc8(r, RAM8(BARRIER_APERTURE_RADIUS_Y_ADDR), RAM8(BARRIER_WINDOW_CENTER_X_ADDR)));
        r->x = (uint16_t)(RAM16(BARRIER_WINDOW_QUADRANT_3_X_ADDR) + RAM16(HDMA_WINDOW_ACTIVE_BUFFER_PTR_ADDR));
        if (r->p & SOE_C) {
            SOE_AT(0xCA48);
            soe_set_a8(r, 0xFFu);
        }
        SOE_AT(0xCA4A);
        RAM8(0x0001u + r->x) = SOE_A8(r);
        soe_carry(r, false);
        soe_set_a8(r, soe_adc8(r, RAM8(BARRIER_APERTURE_RADIUS_Y_ADDR) ^ 0xFFu, RAM8(BARRIER_WINDOW_CENTER_X_ADDR)));
        if (!(r->p & SOE_C)) {
            SOE_AT(0xCA58);
            soe_set_a8(r, 1u);
        }
        SOE_AT(0xCA5A);
        RAM8(r->x) = SOE_A8(r);
        r->p &= (uint8_t)~SOE_M;
        r->p |= SOE_M;
        soe_carry(r, false);
        soe_set_a8(r, soe_adc8(r, RAM8(BARRIER_APERTURE_RADIUS_Y_ADDR), RAM8(BARRIER_WINDOW_CENTER_X_ADDR)));
        r->x = (uint16_t)(RAM16(BARRIER_WINDOW_QUADRANT_1_X_ADDR) + RAM16(HDMA_WINDOW_ACTIVE_BUFFER_PTR_ADDR));
        if (r->p & SOE_C) {
            SOE_AT(0xCA72);
            soe_set_a8(r, 0xFFu);
        }
        SOE_AT(0xCA74);
        RAM8(0x0001u + r->x) = SOE_A8(r);
        soe_carry(r, false);
        soe_set_a8(r, soe_adc8(r, RAM8(BARRIER_APERTURE_RADIUS_Y_ADDR) ^ 0xFFu, RAM8(BARRIER_WINDOW_CENTER_X_ADDR)));
        if (!(r->p & SOE_C)) {
            SOE_AT(0xCA82);
            soe_set_a8(r, 1u);
        }
        SOE_AT(0xCA84);
        RAM8(r->x) = SOE_A8(r);
        r->p &= (uint8_t)~SOE_M;
        r->p |= SOE_M;
        soe_carry(r, false);
        soe_set_a8(r, soe_adc8(r, RAM8(BARRIER_APERTURE_RADIUS_X_ADDR), RAM8(BARRIER_WINDOW_CENTER_X_ADDR)));
        r->x = (uint16_t)(RAM16(BARRIER_WINDOW_QUADRANT_2_X_ADDR) + RAM16(HDMA_WINDOW_ACTIVE_BUFFER_PTR_ADDR));
        if (r->p & SOE_C) {
            SOE_AT(0xCA9C);
            soe_set_a8(r, 0xFFu);
        }
        SOE_AT(0xCA9E);
        RAM8(0x0001u + r->x) = SOE_A8(r);
        soe_carry(r, false);
        soe_set_a8(r, soe_adc8(r, RAM8(BARRIER_APERTURE_RADIUS_X_ADDR) ^ 0xFFu, RAM8(BARRIER_WINDOW_CENTER_X_ADDR)));
        if (!(r->p & SOE_C)) {
            SOE_AT(0xCAAC);
            soe_set_a8(r, 1u);
        }
        SOE_AT(0xCAAE);
        RAM8(r->x) = SOE_A8(r);
        SOE_AT(0xC964);
        r->p &= (uint8_t)~SOE_M;
        r->a = RAM16(BARRIER_APERTURE_RADIUS_Y_ADDR);
        soe_cmp16(r, r->a, RAM16(BARRIER_APERTURE_RADIUS_X_ADDR));
        if (r->a == RAM16(BARRIER_APERTURE_RADIUS_X_ADDR)) {
            break;
        }
        SOE_AT(0xC96E);
        if (!(r->p & SOE_C)) {
            break;
        }
        SOE_AT(0xC973);
        if ((int16_t)RAM16(BARRIER_BRESENHAM_ERR_ADDR) >= 0) {
            SOE_AT(0xC997);
            RAM16(BARRIER_BRESENHAM_ERR_ADDR) += RAM16(BARRIER_BRESENHAM_DY_ADDR);
            RAM16(BARRIER_BRESENHAM_DX_ADDR) += 2u;
            soe_carry(r, false);
            r->a = soe_adc16(r, RAM16(BARRIER_BRESENHAM_DY_ADDR), 4u);
            RAM16(BARRIER_BRESENHAM_DY_ADDR) = r->a;
            RAM16(BARRIER_APERTURE_RADIUS_X_ADDR)++;
            RAM16(BARRIER_APERTURE_RADIUS_Y_ADDR)--;
            soe_nz16(r, RAM16(BARRIER_APERTURE_RADIUS_Y_ADDR));
        } else {
            SOE_AT(0xC978);
            soe_carry(r, false);
            r->a = soe_adc16(r, RAM16(BARRIER_BRESENHAM_ERR_ADDR), RAM16(BARRIER_BRESENHAM_DX_ADDR));
            RAM16(BARRIER_BRESENHAM_ERR_ADDR) = r->a;
            RAM16(BARRIER_BRESENHAM_DX_ADDR) += 2u;
            r->a = (uint16_t)(RAM16(BARRIER_BRESENHAM_DY_ADDR) + 2u);
            RAM16(BARRIER_BRESENHAM_DY_ADDR) = r->a;
            RAM16(BARRIER_APERTURE_RADIUS_X_ADDR)++;
            soe_nz16(r, RAM16(BARRIER_APERTURE_RADIUS_X_ADDR));
        }
    }
    SOE_AT(0xC970);
    SOE_AT(0xCAB4);
    r->a = RAM16(BARRIER_RADIUS_ADDR);
    r->x = RAM16(BARRIER_WINDOW_MODE_ADDR);
    if (r->x == 0) {
        SOE_AT(0xCAC6);
        soe_cmp16(r, r->a, 2u);
        if (r->a >= 2u) {
            goto at_CB14;
        }
    } else {
        SOE_AT(0xCABF);
        soe_cmp16(r, r->a, 0x00FFu);
        if (r->a < 0x00FFu) {
            goto at_CB14;
        }
        SOE_AT(0xCAC4);
    }
    SOE_AT(0xCACB);
    if (RAM16(BARRIER_STATE_OR_LIFETIME_ADDR) == 0) {
        SOE_AT(0xCAFA);
        RAM16(PPU_SHADOW_W12SEL_ADDR) = r->d;
        RAM16(BARRIER_STATE_OR_LIFETIME_ADDR) = r->d;
        r->a = r->d;
        r->p |= SOE_M;
        RAM8(PPU_SHADOW_WOBJSEL_ADDR) = SOE_A8(r);
        soe_set_a8(r, DP8(r, 0x72u) & 0xDFu);
        DP8(r, 0x72u) = SOE_A8(r);
        r->p &= (uint8_t)~SOE_M;
        RAM16(PPU_WINDOW_LOGIC_FLAG_ADDR) = 0u;
        SOE_AT(0xCB3A);
        r->db = caller_db;
        soe_nz8(r, caller_db);
        return;
    }
    SOE_AT(0xCAD1);
    RAM16(BARRIER_STATE_OR_LIFETIME_ADDR) = 0x0012u;
    r->a = 1u;
    r->x = RAM16(HDMA_WINDOW_ACTIVE_BUFFER_PTR_ADDR) ^ RAM16(HDMA_WINDOW_BUFFER_XOR_MASK_ADDR);
    r->y = 0x0038u;
    soe_nz16(r, r->a);
    do {
        SOE_AT_LOOP(0xCAE5, r);
        RAM16(r->x) = r->a;
        RAM16(0x0038u + r->x) = r->a;
        RAM16(0x0070u + r->x) = r->a;
        RAM16(0x00A8u + r->x) = r->a;
        r->x += 2u;
        r->y--;
        soe_nz16(r, r->y);
    } while (r->y != 0);
    SOE_AT(0xCAF6);
    r->db = caller_db;
    soe_nz8(r, caller_db);
    return;
at_CB14:
    SOE_AT(0xCB14);
    r->a = RAM16(HDMA_WINDOW_ACTIVE_BUFFER_PTR_ADDR);
    RAM16(HDMA_WINDOW_INDIRECT_TABLE_ADDR + 1u) = r->a;
    RAM16(HDMA_WINDOW_INDIRECT_TABLE_ADDR + 4u) = (uint16_t)(r->a + 0x00FEu);
    r->a = RAM16(BARRIER_RADIUS_ADDR);
    r->x = RAM16(BARRIER_WINDOW_MODE_ADDR);
    if (r->x == 0) {
        SOE_AT(0xCB32);
        soe_carry(r, true);
        r->a = soe_sbc16(r, r->a, RAM16(BARRIER_WINDOW_ALIGN_PAD_ADDR));
    } else {
        SOE_AT(0xCB2C);
        soe_carry(r, false);
        r->a = soe_adc16(r, r->a, RAM16(BARRIER_WINDOW_EXPANSION_RATE_ADDR));
    }
    SOE_AT(0xCB36);
    RAM16(BARRIER_RADIUS_ADDR) = r->a;
    SOE_AT(0xCB3A);
    r->db = caller_db;
    soe_nz8(r, caller_db);
}
