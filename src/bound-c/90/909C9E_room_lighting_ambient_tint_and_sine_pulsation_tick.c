/*
 * $90:9C9E room_lighting_ambient_tint_and_sine_pulsation_tick, RTS, 16-bit A, 16-bit X and Y.
 * Ticks sine wave lighting modulation on PPU window masks for glowing lava, lanterns, and underwater caustics.
 *
 * Low confidence — Ticks sine wave lighting modulation on PPU window masks for glowing lava, lanterns, and underwater
 * caustics.
 *
 * Drafted from the asm by tools/c-to-rom/draft.mts; the description is the knowledge entry's (guess).
 */
#include "soe.h"
#include "soe_ram.h"

void trig_sine_fixed_point_scale_bind(soe_regs r);   /* $80:AD28 */

SOE_ENTRY_DB(room_lighting_ambient_tint_and_sine_pulsation_tick, 0x80AD28)

SOE_BIND(room_lighting_ambient_tint_and_sine_pulsation_tick, 0x909C9E, RTS)
{
    uint16_t saved_y;

    SOE_AT(0x9C9E);
    r->a = DP16(r, 0x59u);
    ABS16(r, PPU_SHADOW_BG1HOFS_ADDR) = r->a;
    ABS16(r, PPU_SHADOW_BG2HOFS_ADDR) = r->a;
    r->a = (uint16_t)(DP16(r, 0x5Bu) - 1u);
    ABS16(r, PPU_SHADOW_BG1VOFS_ADDR) = r->a;
    ABS16(r, PPU_SHADOW_BG2VOFS_ADDR) = r->a;
    r->a = 0x151Au;
    soe_cmp16(r, 0x151Au, ABS16(r, HDMA_ACTIVE_BANK_PTR_ADDR));
    if (0x151Au == ABS16(r, HDMA_ACTIVE_BANK_PTR_ADDR)) {
        SOE_AT(0x9CB7);
        r->a = 0x153Eu;
    }
    SOE_AT(0x9CBA);
    DP16(r, 0x0Cu) = r->a;
    DP16(r, 0x0Au) = ABS16(r, PPU_SHADOW_BG1HOFS_ADDR) & 0x03FFu;
    r->a = (uint16_t)(DP16(r, 0x0Cu) + 2u);
    saved_y = r->a;
    SOE_PUSH(0x9CC9, saved_y);
    r->x = 2u;
    r->y = r->a;
    soe_nz16(r, r->x);
    for (;;) {
        SOE_AT_LOOP(0x9CCD, r);
        DP16(r, 0x06u) = DP16(r, 0x0Au);
        r->a = ROM16(0x909D29u + r->x);
        soe_nz16(r, r->a);
        if (r->a == 0) {
            break;
        }
        SOE_AT(0x9CD7);
        trig_sine_fixed_point_scale_bind(soe_pass(r));
        ABSI16(r, 0x000Cu, r->y) = DP16(r, 0x03u);
        DP16(r, 0x06u) = DP16(r, 0x0Au);
        r->a = ROM16(0x909D37u + r->x);
        soe_nz16(r, r->a);
        trig_sine_fixed_point_scale_bind(soe_pass(r));
        r->a = DP16(r, 0x03u);
        ABSI16(r, 0x0018u, r->y) = r->a;
        r->x += 2u;
        r->y += 2u;
        soe_nz16(r, r->y);
    }
    SOE_AT(0x9CF7);
    r->x = 2u;
    r->y = saved_y;
    soe_nz16(r, r->y);
    for (;;) {
        SOE_AT_LOOP(0x9CFB, r);
        r->a = ROM16(0x909D1Bu + r->x);
        if (r->a == 0) {
            SOE_AT(0x9D14);
            ABSI16(r, DIRECT_PAGE_BLOCK_ADDR, r->y) = 0xFFFFu;
            r->a = 0xFFFFu;
            soe_nz16(r, r->a);
            return;
        }
        SOE_AT(0x9D01);
        soe_carry(r, true);
        r->a = soe_sbc16(r, r->a, DP16(r, 0x5Bu));
        if (r->p & SOE_N) {
            SOE_AT(0x9D14);
            ABSI16(r, DIRECT_PAGE_BLOCK_ADDR, r->y) = 0xFFFFu;
            r->a = 0xFFFFu;
            soe_nz16(r, r->a);
            return;
        }
        SOE_AT(0x9D06);
        soe_cmp16(r, r->a, 0x00DFu);
        if (r->a >= 0x00DFu) {
            SOE_AT(0x9D14);
            ABSI16(r, DIRECT_PAGE_BLOCK_ADDR, r->y) = 0xFFFFu;
            r->a = 0xFFFFu;
            soe_nz16(r, r->a);
            return;
        }
        SOE_AT(0x9D0B);
        ABSI16(r, DIRECT_PAGE_BLOCK_ADDR, r->y) = r->a;
        r->x += 2u;
        r->y += 2u;
        soe_nz16(r, r->y);
    }
}
