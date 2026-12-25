/*
 * $80:D7B0 mode7_sky_color_gradient_and_fade_cgram_dma, RTS, 16-bit A, 16-bit X and Y.
 * Pulses CGRAM color $C1 and renders the 11-sprite Mode 7 minimap and rotating compass HUD.
 *
 * Updates the Mode 7 overworld flight minimap and compass rose HUD sprites in Low OAM slots `45..55`
 * (`$7E:AC92..$7E:ACBD`) and pulses CGRAM palette entry `$C1` for the blinking map marker.
 *
 * Drafted from the asm by tools/c-to-rom/draft.mts; the description is the knowledge entry's (confirmed).
 */
#include "soe.h"
#include "soe_ram.h"

void cgram_palette_dma_enqueue_or_immediate_bind(soe_regs r);   /* $80:85FA */

SOE_OWN_DB(mode7_sky_color_gradient_and_fade_cgram_dma, 0x8085FA)

SOE_BIND(mode7_sky_color_gradient_and_fade_cgram_dma, 0x80D7B0, RTS)
{
    uint8_t caller_db;
    bool kept;

    SOE_AT(0xD7B0);
    r->a = ABS16(r, PPU_FRAME_COUNTER_LOW_ADDR) & 0x003Fu;
    if ((r->a & 0x0020u) != 0) {
        SOE_AT(0xD7BB);
        r->a ^= 0x003Fu;
    }
    SOE_AT(0xD7BE);
    ABS16(r, WINDOW_FRAME_SPRITE_MASK_ADDR) = r->a;
    ABS16(r, WINDOW_FRAME_SPRITE_MASK_ADDR) = (uint16_t)((r->a << 5) | ABS16(r, WINDOW_FRAME_SPRITE_MASK_ADDR));
    DP16(r, 0x26u) = 0x0E7Eu;
    DP16(r, 0x28u) = 0u;
    DP16(r, 0x2Eu) = 0x00C1u;
    DP16(r, 0x30u) = 0u;
    r->x = 2u;
    kept = ((r->a << 4) & 0x8000u) != 0;
    r->a = 0u;
    soe_nz16(r, r->x);
    soe_carry(r, kept);
    cgram_palette_dma_enqueue_or_immediate_bind(soe_pass(r));
    caller_db = r->db;
    r->db = 0x7Eu;
    r->x = 0u;
    r->y = 0xAC92u;
    soe_nz16(r, r->x);
    do {
        SOE_AT_LOOP(0xD7F3, r);
        r->a = ROM16(0x80E163u + r->x);
        RAM16(r->y) = r->a;
        r->x += 2u;
        r->y += 2u;
        soe_cmp16(r, r->x, 0x002Cu);
    } while (r->x != 0x002Cu);
    SOE_AT(0xD803);
    RAM16(0xADE9u) = 0xAAAAu;
    RAM16(0x0002u + 0xADE9u) = 0xAAAAu;
    r->a = (uint16_t)((((uint16_t)((RAM16(MODE7_CAMERA_WORLD_X_ADDR) >> 1) + RAM16(MODE7_CAMERA_WORLD_X_ADDR)) >> 1) >> 5) + 4u);
    r->y = 0xAC92u;
    if ((int16_t)(r->a - 0x0030u) >= 0) {
        SOE_AT(0xD829);
        r->a = (uint16_t)(r->a - 0x0030u);
    }
    SOE_AT(0xD82D);
    r->a += 7u;
    DP16(r, 0x02u) = r->a;
    r->p |= SOE_M;
    RAM8(r->y) = SOE_A8(r);
    r->p &= (uint8_t)~SOE_M;
    r->a = (uint16_t)((((uint16_t)((RAM16(MODE7_CAMERA_WORLD_Y_ADDR) >> 1) + RAM16(MODE7_CAMERA_WORLD_Y_ADDR)) >> 1) >> 5) +
        0x000Du);
    if ((int16_t)(r->a - 0x0030u) >= 0) {
        SOE_AT(0xD851);
        r->a = (uint16_t)(r->a - 0x0030u);
    }
    SOE_AT(0xD855);
    r->a += 0x009Fu;
    DP16(r, 0x04u) = r->a;
    r->p |= SOE_M;
    RAM8(0x0001u + r->y) = SOE_A8(r);
    r->p &= (uint8_t)~SOE_M;
    r->x = (uint16_t)(DP16(r, 0xBDu) << 1);
    SOE_LOAD(0xD865, r->x);
    r->a = ROM16(0x8088A3u + r->x) >> 5;
    if ((r->a & 0x0400u) != 0) {
        SOE_AT(0xD874);
        r->a |= 0xF800u;
    }
    SOE_AT(0xD877);
    DP16(r, 0x16u) = r->a;
    r->p |= SOE_M;
    r->a = (uint16_t)(DP16(r, 0x02u) - DP16(r, 0x16u));
    RAM8(0x0004u + r->y) = (uint8_t)(DP16(r, 0x02u) - DP16(r, 0x16u));
    r->p &= (uint8_t)~SOE_M;
    r->x = (uint16_t)(DP16(r, 0xBDu) << 1);
    SOE_LOAD(0xD888, r->x);
    r->a = ROM16(0x808923u + r->x) >> 5;
    if ((r->a & 0x0400u) != 0) {
        SOE_AT(0xD897);
        r->a |= 0xF800u;
    }
    SOE_AT(0xD89A);
    DP16(r, 0x1Au) = r->a;
    soe_carry(r, true);
    r->a = soe_sbc16(r, DP16(r, 0x04u), DP16(r, 0x1Au));
    r->p |= SOE_M;
    RAM8(0x0005u + r->y) = SOE_A8(r);
    r->p &= (uint8_t)~SOE_M;
    r->db = caller_db;
    soe_nz8(r, caller_db);
}
