/*
 * $80:CDB9 camera_alt_scroll_velocity_decelerate_and_clamp, RTS, 16-bit A, 16-bit X and Y.
 * Alternate camera subpixel scroll velocity decelerator.
 *
 * Decelerates alternate camera subpixel scrolling velocity `$14B2` by friction `$1476`, clamping reverse scrolling speed
 * against negative limit `-$1474`.
 *
 * Drafted from the asm by tools/c-to-rom/draft.mts; the description is the knowledge entry's (confirmed).
 */
#include "soe.h"
#include "soe_ram.h"

SOE_BIND(camera_alt_scroll_velocity_decelerate_and_clamp, 0x80CDB9, RTS)
{
    SOE_AT(0xCDB9);
    r->a = ABS16(r, MODE7_CAMERA_PAN_VELOCITY_ADDR);
    if ((int16_t)r->a >= 0) {
        SOE_AT(0xCDC7);
        soe_carry(r, true);
        r->a = soe_sbc16(r, ABS16(r, MODE7_CAMERA_PAN_VELOCITY_ADDR), ABS16(r, MODE7_CAMERA_PAN_ACCEL_ADDR));
        ABS16(r, MODE7_CAMERA_PAN_VELOCITY_ADDR) = r->a;
        return;
    }
    SOE_AT(0xCDBE);
    soe_cmp16(r, (uint16_t)((r->a - 1u) ^ 0xFFFFu), ABS16(r, MODE7_CAMERA_PAN_MAX_SPEED_ADDR));
    if ((uint16_t)((r->a - 1u) ^ 0xFFFFu) >= ABS16(r, MODE7_CAMERA_PAN_MAX_SPEED_ADDR)) {
        SOE_AT(0xCDD2);
        r->a = soe_sbc16(r, r->d, ABS16(r, MODE7_CAMERA_PAN_MAX_SPEED_ADDR));
        ABS16(r, MODE7_CAMERA_PAN_VELOCITY_ADDR) = r->a;
        return;
    }
    SOE_AT(0xCDC7);
    soe_carry(r, true);
    r->a = soe_sbc16(r, ABS16(r, MODE7_CAMERA_PAN_VELOCITY_ADDR), ABS16(r, MODE7_CAMERA_PAN_ACCEL_ADDR));
    ABS16(r, MODE7_CAMERA_PAN_VELOCITY_ADDR) = r->a;
}
