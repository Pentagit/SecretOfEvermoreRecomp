/*
 * $8C:BB72 screen_mosaic_pixelate_transition, RTL, 16-bit A, 16-bit X and Y.
 * Synchronous screen mosaic pixelation swell transition.
 *
 * Executes a synchronous full-screen mosaic pixelation swell transition. Writes to SNES PPU register `$2106` (`MOSAIC`)
 * with BG enable bits set, incrementally increasing mosaic block size from 1 to 5 (`$1F`..`$5F`, step `$10`) with VBlank
 * pauses via `$8C:B63B`, then smoothly decrements back down to 0, clearing `$2106` upon completion.
 *
 * Drafted from the asm by tools/c-to-rom/draft.mts; the description is the knowledge entry's (confirmed).
 */
#include "soe.h"
#include "soe_ram.h"

#define MOSAIC      0x2106u

SOE_BIND(screen_mosaic_pixelate_transition, 0x8CBB72, RTL)
{
    SOE_AT(0xBB72);
    ABS16(r, MOSAIC_TRANSITION_STEP_ADDR) = 0x001Fu;
    r->a = 0x001Fu;
    soe_nz16(r, r->a);
    do {
        SOE_AT_LOOP(0xBB78, r);
        r->p |= SOE_M;
        soe_db_write8(r, MOSAIC, SOE_A8(r));
        r->p &= (uint8_t)~SOE_M;
        soe_call_rtl(0x8CB63Bu, r);   /* wait_for_vblank_with_engine_tick */
        soe_carry(r, false);
        r->a = soe_adc16(r, ABS16(r, MOSAIC_TRANSITION_STEP_ADDR), 0x0010u);
        ABS16(r, MOSAIC_TRANSITION_STEP_ADDR) = r->a;
        soe_cmp16(r, r->a, 0x005Fu);
    } while (r->a != 0x005Fu);
    do {
        SOE_AT_LOOP(0xBB92, r);
        r->p |= SOE_M;
        soe_db_write8(r, MOSAIC, SOE_A8(r));
        r->p &= (uint8_t)~SOE_M;
        soe_call_rtl(0x8CB63Bu, r);   /* wait_for_vblank_with_engine_tick */
        soe_carry(r, true);
        r->a = soe_sbc16(r, ABS16(r, MOSAIC_TRANSITION_STEP_ADDR), 0x0010u);
        ABS16(r, MOSAIC_TRANSITION_STEP_ADDR) = r->a;
        soe_cmp16(r, r->a, 0x000Fu);
    } while (r->a != 0x000Fu);
    SOE_AT(0xBBAC);
    soe_db_write16(r, MOSAIC, 0u);
}
