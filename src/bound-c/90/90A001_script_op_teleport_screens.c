/*
 * $90:A001 script_op_teleport_screens, RTL, 16-bit A, 16-bit X and Y.
 * Teleport camera and active entities by (dx, dy) screens.
 *
 * Helper for script opcode `0x96` (`Teleport player by X, Y screens`).
 *
 * Drafted from the asm by tools/c-to-rom/draft.mts; the description is the knowledge entry's (verified).
 */
#include "soe.h"
#include "soe_ram.h"

SOE_WRAM_DB(script_op_teleport_screens)

SOE_ENTRY_DB(script_op_teleport_screens, 0x909561, 0x8FC2E4)

SOE_BIND(script_op_teleport_screens, 0x90A001, RTL)
{
    uint16_t before;
    uint16_t before_2;

    SOE_AT(0xA001);
    r->a = (uint16_t)((DP16(r, 0x0Eu) & 0x007Fu) << 8 | (DP16(r, 0x0Eu) & 0x007Fu) >> 8);
    before = r->a;
    r->a = (uint16_t)(before << 1);
    DP16(r, 0x0Eu) = r->a;
    r->a = (uint16_t)(r->a + DP16(r, 0xBFu) + ((before & 0x8000u) != 0 ? 1 : 0));
    DP16(r, 0xBFu) = r->a;
    DP16(r, 0x59u) = r->a;
    ABS16(r, PPU_SHADOW_BG1HOFS_ADDR) = r->a;
    ABS16(r, PPU_SHADOW_BG2HOFS_ADDR) = r->a;
    r->a = r->a >> 4;
    ABS16(r, MINIMAP_RADAR_WINDOW_LEFT_ADDR) = r->a;
    ABS16(r, BG2_METATILE_VIEWPORT_LEFT_ADDR) = r->a;
    r->a += ABS16(r, ROOM_PALETTE_GROUP_ID_ADDR);
    ABS16(r, MINIMAP_RADAR_WINDOW_RIGHT_ADDR) = r->a;
    ABS16(r, BG2_METATILE_VIEWPORT_RIGHT_ADDR) = r->a;
    r->a = (uint16_t)((DP16(r, 0x10u) & 0x007Fu) << 8 | (DP16(r, 0x10u) & 0x007Fu) >> 8);
    before_2 = r->a;
    r->a = (uint16_t)(before_2 << 1);
    DP16(r, 0x10u) = r->a;
    r->a = (uint16_t)(r->a + DP16(r, 0xC1u) + ((before_2 & 0x8000u) != 0 ? 1 : 0));
    DP16(r, 0xC1u) = r->a;
    DP16(r, 0x5Bu) = r->a;
    r->a--;
    ABS16(r, PPU_SHADOW_BG1VOFS_ADDR) = r->a;
    ABS16(r, PPU_SHADOW_BG2VOFS_ADDR) = r->a;
    r->a = ((uint16_t)(r->a + 1u) >> 1) >> 3;
    ABS16(r, MINIMAP_RADAR_WINDOW_TOP_ADDR) = r->a;
    ABS16(r, BG2_METATILE_VIEWPORT_TOP_ADDR) = r->a;
    soe_carry(r, false);
    r->a = soe_adc16(r, r->a, 0x000Fu);
    ABS16(r, MINIMAP_RADAR_WINDOW_BOTTOM_ADDR) = r->a;
    ABS16(r, BG2_METATILE_VIEWPORT_BOTTOM_ADDR) = r->a;
    r->y = ABS16(r, ACTIVE_ENTITY_HEAD_ADDR);
    soe_nz16(r, r->y);
    do {
        SOE_AT_LOOP(0xA058, r);
        DP16(r, 0x4Cu) = r->y;
        r->a = (uint16_t)(ABSI16(r, 0x001Au, r->y) + DP16(r, 0x0Eu) + 0x0010u);
        if (r->a < 0x0020u) {
            SOE_AT(0xA069);
            r->a = 0x0020u;
        }
        SOE_AT(0xA06C);
        if (r->a >= ABS16(r, ROOM_PIXEL_WIDTH_ADDR)) {
            SOE_AT(0xA071);
            r->a = ABS16(r, ROOM_PIXEL_WIDTH_ADDR);
        }
        SOE_AT(0xA074);
        DP16(r, 0x46u) = (uint16_t)(r->a + 0xFFF0u);
        r->a = (uint16_t)(ABSI16(r, 0x001Cu, r->y) + DP16(r, 0x10u) + 8u);
        if (r->a < 0x0010u) {
            SOE_AT(0xA089);
            r->a = 0x0010u;
        }
        SOE_AT(0xA08C);
        if (r->a >= ABS16(r, ROOM_PIXEL_HEIGHT_ADDR)) {
            SOE_AT(0xA091);
            r->a = ABS16(r, ROOM_PIXEL_HEIGHT_ADDR);
        }
        SOE_AT(0xA094);
        soe_carry(r, false);
        r->a = soe_adc16(r, r->a, 0xFFF8u);
        DP16(r, 0x48u) = r->a;
        r->a = ABSI16(r, 0x0018u, r->y);
        DP16(r, 0x44u) = r->a;
        soe_nz16(r, r->a);
        soe_call_rtl(0x909561u, r);   /* entity_screen_tile_projection */
        if (r->p & SOE_C) {
            SOE_AT(0xA0A5);
            soe_call_rtl(0x8FC2E4u, r);   /* entity_set_position_with_z */
        }
        SOE_AT(0xA0A9);
        r->x = DP16(r, 0x4Cu);
        r->y = ABSI16(r, 0x005Eu, r->x);
        soe_nz16(r, r->y);
    } while (r->y != 0);
    SOE_AT(0xA0B0);
}
