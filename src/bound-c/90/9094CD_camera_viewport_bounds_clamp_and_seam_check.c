/*
 * $90:94CD camera_viewport_bounds_clamp_and_seam_check, RTL, 16-bit A, 16-bit X and Y.
 * Centers camera viewport on target coordinates, clamps within room boundaries, and triggers tile streaming.
 *
 * Low confidence — Centers camera viewport on target coordinates, clamps within room boundaries, and triggers tile
 * streaming.
 *
 * Drafted from the asm by tools/c-to-rom/draft.mts; the description is the knowledge entry's (likely).
 */
#include "soe.h"
#include "soe_ram.h"

SOE_OWN_DB(camera_viewport_bounds_clamp_and_seam_check)

SOE_BIND(camera_viewport_bounds_clamp_and_seam_check, 0x9094CD, RTL)
{
    uint8_t caller_db;
    uint16_t before;

    SOE_AT(0x94CD);
    caller_db = r->db;
    r->db = 0x90u;
    RAM16(VRAM_DMA_LOCK_ADDR)++;
    r->a = (uint16_t)(r->x - 0x0080u);
    DP16(r, 0xBFu) = r->a;
    DP16(r, 0x59u) = r->a;
    if ((int16_t)(r->a - RAM16(CAMERA_ROOM_BOUND_LEFT_ADDR)) >= 0) {
        SOE_AT(0x94EC);
        r->a += 0x0100u;
        if ((int16_t)(r->a - RAM16(CAMERA_ROOM_BOUND_RIGHT_ADDR)) >= 0) {
            SOE_AT(0x94F6);
            r->a = (uint16_t)(RAM16(CAMERA_ROOM_BOUND_RIGHT_ADDR) - 0x0100u);
            DP16(r, 0xBFu) = r->a;
            DP16(r, 0x59u) = r->a;
        }
    } else {
        SOE_AT(0x94E2);
        r->a = RAM16(CAMERA_ROOM_BOUND_LEFT_ADDR);
        DP16(r, 0xBFu) = r->a;
        DP16(r, 0x59u) = r->a;
    }
    SOE_AT(0x9502);
    soe_carry(r, true);
    r->a = soe_sbc16(r, r->y, 0x0070u);
    DP16(r, 0xC1u) = r->a;
    DP16(r, 0x5Bu) = r->a;
    if ((int16_t)(r->a - RAM16(CAMERA_ROOM_BOUND_TOP_ADDR)) >= 0) {
        SOE_AT(0x951B);
        soe_carry(r, false);
        r->a = soe_adc16(r, r->a, 0x00E0u);
        if ((int16_t)(r->a - RAM16(CAMERA_ROOM_BOUND_BOTTOM_ADDR)) >= 0) {
            SOE_AT(0x9525);
            soe_carry(r, true);
            r->a = soe_sbc16(r, RAM16(CAMERA_ROOM_BOUND_BOTTOM_ADDR), 0x00E0u);
            DP16(r, 0xC1u) = r->a;
            DP16(r, 0x5Bu) = r->a;
        }
    } else {
        SOE_AT(0x9511);
        r->a = RAM16(CAMERA_ROOM_BOUND_TOP_ADDR);
        DP16(r, 0xC1u) = r->a;
        DP16(r, 0x5Bu) = r->a;
    }
    SOE_AT(0x9531);
    r->a = RAM16(CAMERA_SCROLL_MODE_ADDR);
    before = r->a;
    r->a = (uint16_t)(before << 1);
    r->x = r->a;
    SOE_LOAD(0x9536, r->x);
    soe_nz16(r, r->x);
    soe_carry(r, (before & 0x8000u) != 0);
    soe_call_rts(0x900000u | LONG16(0x900000u | (0x8E68u + r->x)), r);
    soe_call_rts(0x909379u, r);   /* calc_visible_tilemap_bounds_from_scroll */
    soe_call_rts(0x9093AAu, r);   /* room_tilemap_camera_scroll_seam_update */
    RAM16(VRAM_DMA_LOCK_ADDR)--;
    r->db = caller_db;
    soe_nz8(r, caller_db);
}
