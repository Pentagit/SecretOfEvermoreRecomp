/*
 * $90:9ACF room_lighting_torchlight_flicker_rng_jitter, RTS, 16-bit A, 16-bit X and Y.
 * Computes pseudo-random jitter offsets for room torchlight, fireplace, and lantern window masks.
 *
 * Low confidence — Computes pseudo-random jitter offsets for room torchlight, fireplace, and lantern window masks.
 *
 * Drafted from the asm by tools/c-to-rom/draft.mts; the description is the knowledge entry's (guess).
 */
#include "soe.h"
#include "soe_ram.h"

#define MOSAIC      0x2106u

void random_number_generator_bind(soe_regs r);   /* $80:859B */

SOE_BIND(room_lighting_torchlight_flicker_rng_jitter, 0x909ACF, RTS)
{
    SOE_AT(0x9ACF);
    r->a = DP16(r, 0x59u);
    ABS16(r, PPU_SHADOW_BG2HOFS_ADDR) = r->a;
    r->x = ABS16(r, CAMERA_TARGET_ACTOR_PTR_ADDR);
    SOE_LOAD(0x9AD9, r->x);
    r->a = (uint16_t)(r->a - RAM16(CAMERA_WORLD_ORIGIN_X_ADDR) - RAM16(0x001Au + r->x));
    if ((int16_t)r->a < 0) {
        SOE_AT(0x9AE3);
        r->a = r->d;
    }
    SOE_AT(0x9AE4);
    r->a += 0x0100u;
    if ((int16_t)(r->a - ABS16(r, ROOM_PIXEL_WIDTH_ADDR)) >= 0) {
        SOE_AT(0x9AED);
        r->a = ABS16(r, ROOM_PIXEL_WIDTH_ADDR);
    }
    SOE_AT(0x9AF0);
    ABS16(r, PPU_SHADOW_BG1HOFS_ADDR) = (uint16_t)(r->a + 0xFF00u);
    r->a = (uint16_t)(DP16(r, 0x5Bu) - 1u);
    ABS16(r, PPU_SHADOW_BG2VOFS_ADDR) = r->a;
    r->x = ABS16(r, CAMERA_TARGET_ACTOR_PTR_ADDR);
    SOE_LOAD(0x9B03, r->x);
    r->a = (uint16_t)(r->a + 1u - RAM16(CAMERA_WORLD_ORIGIN_Y_ADDR) - RAM16(0x001Cu + r->x));
    if ((int16_t)r->a < 0) {
        SOE_AT(0x9B0D);
        r->a = r->d;
    }
    SOE_AT(0x9B0E);
    r->a += 0x00E0u;
    if ((int16_t)(r->a - ABS16(r, ROOM_PIXEL_HEIGHT_ADDR)) >= 0) {
        SOE_AT(0x9B17);
        r->a = ABS16(r, ROOM_PIXEL_HEIGHT_ADDR);
    }
    SOE_AT(0x9B1A);
    soe_carry(r, false);
    r->a = soe_adc16(r, r->a, 0xFF1Fu);
    ABS16(r, PPU_SHADOW_BG1VOFS_ADDR) = r->a;
    random_number_generator_bind(soe_pass(r));
    soe_set_a8(r, SOE_A8(r) & 0x30u);
    soe_cmp8(r, SOE_A8(r), ABS8(r, MOSAIC_TRANSITION_STEP_ADDR));
    if (SOE_A8(r) != ABS8(r, MOSAIC_TRANSITION_STEP_ADDR)) {
        SOE_AT(0x9B30);
        ABS8(r, MOSAIC_TRANSITION_STEP_ADDR) = SOE_A8(r);
        soe_set_a8(r, SOE_A8(r) | 1u);
        soe_db_write8(r, MOSAIC, SOE_A8(r));
        soe_nz8(r, SOE_A8(r));
        return;
    }
    SOE_AT(0x9B2E);
    soe_set_a8(r, SOE_A8(r) ^ 0x20u);
    SOE_AT(0x9B30);
    ABS8(r, MOSAIC_TRANSITION_STEP_ADDR) = SOE_A8(r);
    soe_set_a8(r, SOE_A8(r) | 1u);
    soe_db_write8(r, MOSAIC, SOE_A8(r));
    soe_nz8(r, SOE_A8(r));
}
