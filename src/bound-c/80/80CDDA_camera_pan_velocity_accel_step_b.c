/*
 * $80:CDDA camera_pan_velocity_accel_step_b, RTS, 16-bit A, 16-bit X and Y.
 * Calculate camera pan acceleration step towards target velocity B.
 *
 * Camera pan acceleration calculation variant B (counterpart to `$80:C659`). Adds acceleration `$1476` to velocity
 * `$14B2` clamping at speed ceiling `$1474`.
 *
 * Drafted from the asm by tools/c-to-rom/draft.mts; the description is the knowledge entry's (confirmed).
 */
#include "soe.h"
#include "soe_ram.h"

SOE_BIND(camera_pan_velocity_accel_step_b, 0x80CDDA, RTS)
{
    SOE_AT(0xCDDA);
    r->a = ABS16(r, MODE7_CAMERA_PAN_VELOCITY_ADDR);
    if ((int16_t)r->a < 0) {
        SOE_AT(0xCDE4);
        soe_carry(r, false);
        r->a = soe_adc16(r, r->a, ABS16(r, MODE7_CAMERA_PAN_ACCEL_ADDR));
        ABS16(r, MODE7_CAMERA_PAN_VELOCITY_ADDR) = r->a;
        return;
    }
    SOE_AT(0xCDDF);
    soe_cmp16(r, r->a, ABS16(r, MODE7_CAMERA_PAN_MAX_SPEED_ADDR));
    if (r->a >= ABS16(r, MODE7_CAMERA_PAN_MAX_SPEED_ADDR)) {
        SOE_AT(0xCDEC);
        r->a = ABS16(r, MODE7_CAMERA_PAN_MAX_SPEED_ADDR);
        ABS16(r, MODE7_CAMERA_PAN_VELOCITY_ADDR) = r->a;
        soe_nz16(r, r->a);
        return;
    }
    SOE_AT(0xCDE4);
    soe_carry(r, false);
    r->a = soe_adc16(r, r->a, ABS16(r, MODE7_CAMERA_PAN_ACCEL_ADDR));
    ABS16(r, MODE7_CAMERA_PAN_VELOCITY_ADDR) = r->a;
}
