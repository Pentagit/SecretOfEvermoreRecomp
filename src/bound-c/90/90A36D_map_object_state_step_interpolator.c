/*
 * $90:A36D map_object_state_step_interpolator, RTL, 16-bit A, 16-bit X and Y.
 * Interpolate and animate destructible map object state transitions.
 *
 * Coordinates destructible environmental map object state mutations (cuttable foliage, crumbling bone bridges, switches,
 * and collapse blocks). Resolves object sequence offset from room blob Section 3 Object Pointer Table via `$0FA2` and
 * clamps the requested target step against sequence limits in `[$AA]`. Updates target step array `$7E:107E,X`, arms or
 * locks transition sentinel `$7E:111E,X`, and drives bidirectional frame-by-frame interpolation updating the minimap
 * radar blip (`$90:A5BA`), committing the replacement VRAM tile and live map grid word (`$90:A5D0`), and firing
 * environmental audio/shake feedback cues (`$7E:0FB9`, `$7E:0FBD`, `$7E:0FBF`).
 *
 * Drafted from the asm by tools/c-to-rom/draft.mts; the description is the knowledge entry's (confirmed).
 */
#include "soe.h"
#include "soe_ram.h"

void minimap_cell_stride_and_palette_calc_bind(soe_regs r);   /* $90:A5D0 */

SOE_OWN_DB(map_object_state_step_interpolator)

SOE_BIND(map_object_state_step_interpolator, 0x90A36D, RTL)
{
    uint8_t caller_db;
    uint16_t saved_x;
    uint16_t saved_x_2;

    SOE_AT(0xA36D);
    DP16(r, 0x12u) = r->a;
    ABS16(r, TERRAIN_MUT_ACTIVE_ADDR) = 1u;
    soe_carry(r, (r->x & 0x8000u) != 0);
    r->a = soe_adc16(r, (uint16_t)(r->x << 1), ABS16(r, ROOM_OBJECTS_TABLE_STREAM_PTR_ADDR));
    r->y = r->a;
    SOE_LOAD(0xA37A, r->y);
    r->a = LONG16(SOE_DPPTR(r, 0x8Bu) + r->y);
    r->y = r->a;
    SOE_LOAD(0xA37D, r->y);
    r->p |= SOE_M;
    soe_set_a8(r, DP8(r, 0x12u));
    if ((int8_t)SOE_A8(r) < 0) {
        SOE_AT(0xA384);
        r->a = r->d;
    }
    SOE_AT(0xA385);
    if ((int8_t)(SOE_A8(r) - LONG8(SOE_DPPTR(r, 0xAAu) + r->y)) >= 0) {
        SOE_AT(0xA389);
        soe_set_a8(r, LONG8(SOE_DPPTR(r, 0xAAu) + r->y));
    }
    SOE_AT(0xA38B);
    DP8(r, 0x12u) = SOE_A8(r);
    ABSI8(r, TERRAIN_FRAME_INDICES_ADDR, r->x) = SOE_A8(r);
    soe_cmp8(r, SOE_A8(r), ABSI8(r, TERRAIN_THRESHOLDS_ADDR, r->x));
    if (SOE_A8(r) == ABSI8(r, TERRAIN_THRESHOLDS_ADDR, r->x)) {
        SOE_AT(0xA3A4);
        ABSI8(r, TERRAIN_COUNTDOWNS_ADDR, r->x) = 0xFFu;
        soe_set_a8(r, 0xFFu);
        r->p &= (uint8_t)~SOE_M;
        soe_nz8(r, SOE_A8(r));
        return;
    }
    SOE_AT(0xA395);
    ABSI8(r, TERRAIN_COUNTDOWNS_ADDR, r->x) = 0u;
    soe_bit8(r, SOE_A8(r), DP8(r, 0x13u));
    if (!(r->p & SOE_N)) {
        SOE_AT(0xA39C);
        soe_bit8(r, SOE_A8(r), ABS8(r, JOYPAD1_TRIGGERED_ADDR));
        if (!(r->p & SOE_N)) {
            SOE_AT(0xA3A1);
            r->p &= (uint8_t)~SOE_M;
            return;
        }
    }
    SOE_AT(0xA3AC);
    caller_db = r->db;
    r->db = 0x90u;
    LONG8(0x90111Eu + r->x) = 0xFFu;
    soe_set_a8(r, LONG8(0x9010CEu + r->x));
    soe_cmp8(r, SOE_A8(r), LONG8(0x90107Eu + r->x));
    if ((int8_t)(SOE_A8(r) - LONG8(0x90107Eu + r->x)) >= 0) {
        do {
            SOE_AT_LOOP(0xA3EC, r);
            soe_set_a8(r, (uint8_t)(SOE_A8(r) - 1u));
            LONG8(0x9010CEu + r->x) = SOE_A8(r);
            r->p &= (uint8_t)~SOE_M;
            saved_x_2 = r->x;
            SOE_PUSH(0xA3F2, saved_x_2);
            soe_nz8(r, SOE_A8(r));
            soe_call_rts(0x90A5BAu, r);   /* hud_minimap_vram_blit_flush_loop */
            r->a = LONG16(0x9010CEu + saved_x_2) & 0x00FFu;
            r->x = saved_x_2;
            soe_nz16(r, r->a);
            minimap_cell_stride_and_palette_calc_bind(soe_pass(r));
            r->p |= SOE_M;
            RAM8(MINIMAP_TARGET_CELL_X_ADDR + 1u) = 0x40u;
            RAM8(MINIMAP_BOUND_ORIGIN_X_ADDR + 1u) = 0x40u;
            RAM8(MINIMAP_BOUND_MAX_X_ADDR + 1u) = 0x40u;
            soe_set_a8(r, LONG8(0x9010CEu + r->x));
            soe_cmp8(r, SOE_A8(r), LONG8(0x90107Eu + r->x));
        } while (SOE_A8(r) != LONG8(0x90107Eu + r->x));
        SOE_AT(0xA415);
        r->p &= (uint8_t)~SOE_M;
        soe_call_rts(0x90A5BAu, r);   /* hud_minimap_vram_blit_flush_loop */
        r->db = caller_db;
        soe_nz8(r, caller_db);
        return;
    }
    SOE_AT(0xA3BC);
    r->p &= (uint8_t)~SOE_M;
    do {
        SOE_AT_LOOP(0xA3BE, r);
        saved_x = r->x;
        SOE_PUSH(0xA3BE, saved_x);
        soe_call_rts(0x90A5BAu, r);   /* hud_minimap_vram_blit_flush_loop */
        r->a = LONG16(0x9010CEu + saved_x) & 0x00FFu;
        r->x = saved_x;
        soe_nz16(r, r->a);
        minimap_cell_stride_and_palette_calc_bind(soe_pass(r));
        r->p |= SOE_M;
        RAM8(MINIMAP_TARGET_CELL_X_ADDR + 1u) = 0x40u;
        RAM8(MINIMAP_BOUND_ORIGIN_X_ADDR + 1u) = 0x40u;
        RAM8(MINIMAP_BOUND_MAX_X_ADDR + 1u) = 0x40u;
        soe_set_a8(r, (uint8_t)(LONG8(0x9010CEu + r->x) + 1u));
        LONG8(0x9010CEu + r->x) = SOE_A8(r);
        r->p &= (uint8_t)~SOE_M;
        soe_cmp8(r, SOE_A8(r), LONG8(0x90107Eu + r->x));
    } while (SOE_A8(r) != LONG8(0x90107Eu + r->x));
    SOE_AT(0xA3E7);
    soe_call_rts(0x90A5BAu, r);   /* hud_minimap_vram_blit_flush_loop */
    r->db = caller_db;
    soe_nz8(r, caller_db);
}
