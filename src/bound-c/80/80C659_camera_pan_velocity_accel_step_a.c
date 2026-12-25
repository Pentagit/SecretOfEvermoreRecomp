/*
 * $80:C659 camera_pan_velocity_accel_step_a, RTS, 16-bit A, 16-bit X and Y.
 * Calculate camera pan acceleration step towards target velocity A.
 *
 * Camera pan acceleration calculation variant A. Checks velocity `$14B2`: if negative or below target speed `$1474`,
 * adds step acceleration `$1476` to `$14B2`; otherwise clamps velocity to max speed `$1474`.
 *
 * Drafted from the asm by tools/c-to-rom/draft.mts; the description is the knowledge entry's (confirmed).
 */
#include "soe.h"
#include "soe_ram.h"

SOE_BIND(camera_pan_velocity_accel_step_a, 0x80C659, RTS)
{
    SOE_AT(0xC659);
    r->a = ABS16(r, MODE7_CAMERA_PAN_VELOCITY_ADDR);
    if ((int16_t)r->a < 0) {
        SOE_AT(0xC663);
        soe_carry(r, false);
        r->a = soe_adc16(r, r->a, ABS16(r, MODE7_CAMERA_PAN_ACCEL_ADDR));
        ABS16(r, MODE7_CAMERA_PAN_VELOCITY_ADDR) = r->a;
        return;
    }
    SOE_AT(0xC65E);
    soe_cmp16(r, r->a, ABS16(r, MODE7_CAMERA_PAN_MAX_SPEED_ADDR));
    if (r->a >= ABS16(r, MODE7_CAMERA_PAN_MAX_SPEED_ADDR)) {
        SOE_AT(0xC66B);
        r->a = ABS16(r, MODE7_CAMERA_PAN_MAX_SPEED_ADDR);
        ABS16(r, MODE7_CAMERA_PAN_VELOCITY_ADDR) = r->a;
        soe_nz16(r, r->a);
        return;
    }
    SOE_AT(0xC663);
    soe_carry(r, false);
    r->a = soe_adc16(r, r->a, ABS16(r, MODE7_CAMERA_PAN_ACCEL_ADDR));
    ABS16(r, MODE7_CAMERA_PAN_VELOCITY_ADDR) = r->a;
}
