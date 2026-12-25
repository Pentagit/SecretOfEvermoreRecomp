/*
 * $80:C61C camera_velocity_decelerate_and_clamp_neg, RTS, 16-bit A, 16-bit X and Y.
 * Camera velocity negative deceleration stepper and clamp.
 *
 * Decelerates camera scrolling speed during scripted negative pans. Subtracts deceleration step `$1480` from current
 * scroll velocity `$14B6`, clamping against negative velocity limit `$147E`.
 *
 * Drafted from the asm by tools/c-to-rom/draft.mts; the description is the knowledge entry's (confirmed).
 */
#include "soe.h"
#include "soe_ram.h"

SOE_BIND(camera_velocity_decelerate_and_clamp_neg, 0x80C61C, RTS)
{
    SOE_AT(0xC61C);
    r->a = ABS16(r, MODE7_CAMERA_FORWARD_VELOCITY_ADDR);
    if ((int16_t)r->a >= 0) {
        SOE_AT(0xC630);
        soe_carry(r, true);
        r->a = soe_sbc16(r, r->a, ABS16(r, MODE7_CAMERA_ACCEL_RATE_ADDR));
        SOE_AT(0xC634);
        ABS16(r, MODE7_CAMERA_FORWARD_VELOCITY_ADDR) = r->a;
        return;
    }
    SOE_AT(0xC621);
    soe_carry(r, true);
    r->a = soe_sbc16(r, r->a, ABS16(r, MODE7_CAMERA_ACCEL_RATE_ADDR));
    soe_cmp16(r, r->a, ABS16(r, MODE7_CAMERA_VELOCITY_MIN_ADDR));
    if (r->a >= ABS16(r, MODE7_CAMERA_VELOCITY_MIN_ADDR)) {
        SOE_AT(0xC634);
        ABS16(r, MODE7_CAMERA_FORWARD_VELOCITY_ADDR) = r->a;
        return;
    }
    SOE_AT(0xC62A);
    r->a = ABS16(r, MODE7_CAMERA_VELOCITY_MIN_ADDR);
    soe_nz16(r, r->a);
    SOE_AT(0xC634);
    ABS16(r, MODE7_CAMERA_FORWARD_VELOCITY_ADDR) = r->a;
}
