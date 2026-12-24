/*
 * $80:CD9D camera_alt_velocity_decelerate_and_clamp_neg, RTS, 16-bit A, 16-bit X and Y.
 * Alternate camera pan velocity negative deceleration stepper.
 *
 * Decelerates alternate camera scrolling speed during secondary camera mode. Subtracts deceleration rate `$1480` from
 * velocity `$14B6`, clamping against negative bound `$147E`.
 *
 * Drafted from the asm by tools/c-to-rom/draft.mts; the description is the knowledge entry's (confirmed).
 */
#include "soe.h"
#include "soe_ram.h"

SOE_BIND(camera_alt_velocity_decelerate_and_clamp_neg, 0x80CD9D, RTS)
{
    SOE_AT(0xCD9D);
    r->a = ABS16(r, MODE7_CAMERA_FORWARD_VELOCITY_ADDR);
    if ((int16_t)r->a >= 0) {
        SOE_AT(0xCDB1);
        soe_carry(r, true);
        r->a = soe_sbc16(r, r->a, ABS16(r, MODE7_CAMERA_ACCEL_RATE_ADDR));
        SOE_AT(0xCDB5);
        ABS16(r, MODE7_CAMERA_FORWARD_VELOCITY_ADDR) = r->a;
        return;
    }
    SOE_AT(0xCDA2);
    soe_carry(r, true);
    r->a = soe_sbc16(r, r->a, ABS16(r, MODE7_CAMERA_ACCEL_RATE_ADDR));
    soe_cmp16(r, r->a, ABS16(r, MODE7_CAMERA_VELOCITY_MIN_ADDR));
    if (r->a >= ABS16(r, MODE7_CAMERA_VELOCITY_MIN_ADDR)) {
        SOE_AT(0xCDB5);
        ABS16(r, MODE7_CAMERA_FORWARD_VELOCITY_ADDR) = r->a;
        return;
    }
    SOE_AT(0xCDAB);
    r->a = ABS16(r, MODE7_CAMERA_VELOCITY_MIN_ADDR);
    soe_nz16(r, r->a);
    SOE_AT(0xCDB5);
    ABS16(r, MODE7_CAMERA_FORWARD_VELOCITY_ADDR) = r->a;
}
