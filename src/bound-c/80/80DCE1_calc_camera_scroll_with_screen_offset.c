/*
 * $80:DCE1 calc_camera_scroll_with_screen_offset, RTS, 16-bit A, 16-bit X and Y.
 * Camera scroll register calculator with pitch and transition deltas.
 *
 * Calculates PPU camera scroll positions `$010E` (horizontal) and `$0110` (vertical) from world focal coordinates
 * `$14AC` and `$14AE`. Scales coordinates by 2, adds camera pitch `$14B4` to vertical scroll, subtracts transition slide
 * offset `$0E7A` from horizontal scroll, and wraps coordinates within map boundary mask `$1FFF`.
 *
 * Drafted from the asm by tools/c-to-rom/draft.mts; the description is the knowledge entry's (confirmed).
 */
#include "soe.h"
#include "soe_ram.h"

SOE_BIND(calc_camera_scroll_with_screen_offset, 0x80DCE1, RTS)
{
    SOE_AT(0xDCE1);
    r->a = (uint16_t)((ABS16(r, MODE7_CAMERA_WORLD_Y_ADDR) >> 1) + 0xFFCEu + ABS16(r, MODE7_AIRCRAFT_ROLL_ANGLE_ADDR));
    ABS16(r, PPU_SHADOW_BG1VOFS_ADDR) = r->a & 0x1FFFu;
    ABS16(r, MODE7_CENTER_Y_ADDR) = (uint16_t)((ABS16(r, MODE7_CAMERA_WORLD_Y_ADDR) >> 1) + 0x00E0u);
    r->a = ((ABS16(r, MODE7_CAMERA_WORLD_X_ADDR) >> 1) - ABS16(r, WINDOW_SLIDE_TRANSITION_STEP_ADDR)) & 0x1FFFu;
    ABS16(r, PPU_SHADOW_BG1HOFS_ADDR) = r->a;
    soe_carry(r, false);
    r->a = soe_adc16(r, ABS16(r, MODE7_CAMERA_WORLD_X_ADDR) >> 1, 0x0080u);
    ABS16(r, MODE7_CENTER_X_ADDR) = r->a;
}
