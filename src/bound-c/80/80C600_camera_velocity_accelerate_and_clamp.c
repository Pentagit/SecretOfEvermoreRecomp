/*
 * $80:C600 camera_velocity_accelerate_and_clamp, RTS, 16-bit A, 16-bit X and Y.
 * Camera scroll velocity acceleration stepper and clamp.
 *
 * Accelerates and clamps camera scrolling speed during scripted pans. Adds acceleration step `$1480` to current scroll
 * velocity `$14B6`, clamping against maximum velocity threshold `$147C`.
 *
 * Drafted from the asm by tools/c-to-rom/draft.mts; the description is the knowledge entry's (confirmed).
 */
#include "soe.h"
#include "soe_ram.h"

SOE_BIND(camera_velocity_accelerate_and_clamp, 0x80C600, RTS)
{
    SOE_AT(0xC600);
    r->a = ABS16(r, MODE7_CAMERA_FORWARD_VELOCITY_ADDR);
    if ((int16_t)r->a < 0) {
        SOE_AT(0xC614);
        soe_carry(r, false);
        r->a = soe_adc16(r, r->a, ABS16(r, MODE7_CAMERA_ACCEL_RATE_ADDR));
        SOE_AT(0xC618);
        ABS16(r, MODE7_CAMERA_FORWARD_VELOCITY_ADDR) = r->a;
        return;
    }
    SOE_AT(0xC605);
    soe_carry(r, false);
    r->a = soe_adc16(r, r->a, ABS16(r, MODE7_CAMERA_ACCEL_RATE_ADDR));
    soe_cmp16(r, r->a, ABS16(r, MODE7_CAMERA_VELOCITY_MAX_ADDR));
    if (r->a < ABS16(r, MODE7_CAMERA_VELOCITY_MAX_ADDR)) {
        SOE_AT(0xC618);
        ABS16(r, MODE7_CAMERA_FORWARD_VELOCITY_ADDR) = r->a;
        return;
    }
    SOE_AT(0xC60E);
    r->a = ABS16(r, MODE7_CAMERA_VELOCITY_MAX_ADDR);
    soe_nz16(r, r->a);
    SOE_AT(0xC618);
    ABS16(r, MODE7_CAMERA_FORWARD_VELOCITY_ADDR) = r->a;
}
