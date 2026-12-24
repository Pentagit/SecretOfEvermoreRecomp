/*
 * $90:9D45 room_effect_heat_shimmer_hdma_wave_generator, RTS, 16-bit A, 16-bit X and Y.
 * Heat shimmer and desert mirage HDMA scanline wave displacement generator.
 *
 * Room environmental effect handler for heat-shimmer / desert mirage distortion (effect index 5). Synchronizes
 * background 1 and 2 scroll shadows ($010E-$0114) from camera position ($59, $5B - 1), selects between double-buffered
 * HDMA scroll tables ($7E:151A and $7E:153E via pointer $7E:1518), computes 1024-step angular phase from oscillation
 * counter $7E:0B19 + camera X, projects sinusoidal displacements through fixed-point trigonometry routine $80:AD28,
 * clamps scanline height bands against camera Y and 224-line screen height, and terminates the table with $FFFF. Full
 * disassembly and clean C reconstruction: `docs/disassembly/maps/heat-shimmer.md`.
 *
 * Drafted from the asm by tools/c-to-rom/draft.mts; the description is the knowledge entry's (confirmed).
 */
#include "soe.h"
#include "soe_ram.h"

void trig_sine_fixed_point_scale_bind(soe_regs r);   /* $80:AD28 */

SOE_ENTRY_DB(room_effect_heat_shimmer_hdma_wave_generator, 0x80AD28)

SOE_BIND(room_effect_heat_shimmer_hdma_wave_generator, 0x909D45, RTS)
{
    uint16_t saved_y;

    SOE_AT(0x9D45);
    r->a = (uint16_t)(DP16(r, 0x5Bu) - 1u);
    ABS16(r, PPU_SHADOW_BG1VOFS_ADDR) = r->a;
    ABS16(r, PPU_SHADOW_BG2VOFS_ADDR) = r->a;
    r->a = DP16(r, 0x59u);
    ABS16(r, PPU_SHADOW_BG1HOFS_ADDR) = r->a;
    ABS16(r, PPU_SHADOW_BG2HOFS_ADDR) = r->a;
    r->a = 0x151Au;
    if (0x151Au == ABS16(r, HDMA_ACTIVE_BANK_PTR_ADDR)) {
        SOE_AT(0x9D5E);
        r->a = 0x153Eu;
    }
    SOE_AT(0x9D61);
    DP16(r, 0x0Cu) = r->a;
    soe_carry(r, false);
    r->a = soe_adc16(r, ABS16(r, FIELD_FRAME_COUNTER_ADDR), DP16(r, 0x59u));
    DP16(r, 0x0Au) = r->a & 0x03FFu;
    r->a = (uint16_t)(DP16(r, 0x0Cu) + 2u);
    saved_y = r->a;
    SOE_PUSH(0x9D73, saved_y);
    r->x = 2u;
    r->y = r->a;
    soe_nz16(r, r->x);
    for (;;) {
        SOE_AT_LOOP(0x9D77, r);
        DP16(r, 0x06u) = DP16(r, 0x0Au);
        r->a = ROM16(0x909DCFu + r->x);
        soe_nz16(r, r->a);
        if ((int16_t)r->a < 0) {
            break;
        }
        SOE_AT(0x9D81);
        trig_sine_fixed_point_scale_bind(soe_pass(r));
        ABSI16(r, 0x000Cu, r->y) = DP16(r, 0x03u);
        DP16(r, 0x06u) = DP16(r, 0x0Au);
        r->a = ROM16(0x909DD9u + r->x);
        soe_nz16(r, r->a);
        trig_sine_fixed_point_scale_bind(soe_pass(r));
        r->a = DP16(r, 0x03u);
        ABSI16(r, 0x0018u, r->y) = r->a;
        r->x += 2u;
        r->y += 2u;
        soe_nz16(r, r->y);
    }
    SOE_AT(0x9DA1);
    r->x = 2u;
    r->y = saved_y;
    soe_nz16(r, r->y);
    for (;;) {
        SOE_AT_LOOP(0x9DA5, r);
        r->a = ROM16(0x909DC5u + r->x);
        if ((int16_t)r->a < 0) {
            SOE_AT(0x9DBE);
            ABSI16(r, DIRECT_PAGE_BLOCK_ADDR, r->y) = 0xFFFFu;
            r->a = 0xFFFFu;
            soe_nz16(r, r->a);
            return;
        }
        SOE_AT(0x9DAB);
        soe_carry(r, true);
        r->a = soe_sbc16(r, r->a, DP16(r, 0x5Bu));
        if (r->p & SOE_N) {
            SOE_AT(0x9DBE);
            ABSI16(r, DIRECT_PAGE_BLOCK_ADDR, r->y) = 0xFFFFu;
            r->a = 0xFFFFu;
            soe_nz16(r, r->a);
            return;
        }
        SOE_AT(0x9DB0);
        soe_cmp16(r, r->a, 0x00DFu);
        if (r->a >= 0x00DFu) {
            SOE_AT(0x9DBE);
            ABSI16(r, DIRECT_PAGE_BLOCK_ADDR, r->y) = 0xFFFFu;
            r->a = 0xFFFFu;
            soe_nz16(r, r->a);
            return;
        }
        SOE_AT(0x9DB5);
        ABSI16(r, DIRECT_PAGE_BLOCK_ADDR, r->y) = r->a;
        r->x += 2u;
        r->y += 2u;
        soe_nz16(r, r->y);
    }
}
