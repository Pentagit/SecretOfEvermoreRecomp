/*
 * $80:CE97 camera_velocity_friction_damp, RTS, 16-bit A, 16-bit X and Y.
 * Camera velocity friction deceleration damp.
 *
 * Applies friction damping to camera pan velocity `$14B6`. Decelerates velocity toward zero by rate `$1480`, clamping
 * speed to zero when the threshold is crossed.
 *
 * Drafted from the asm by tools/c-to-rom/draft.mts; the description is the knowledge entry's (confirmed).
 */
#include "soe.h"
#include "soe_ram.h"

SOE_BIND(camera_velocity_friction_damp, 0x80CE97, RTS)
{
    SOE_AT(0xCE97);
    r->a = ABS16(r, MODE7_CAMERA_FORWARD_VELOCITY_ADDR);
    if ((int16_t)r->a < 0) {
        SOE_AT(0xCEA6);
        soe_carry(r, false);
        r->a = soe_adc16(r, r->a, ABS16(r, MODE7_CAMERA_ACCEL_RATE_ADDR));
        if (!(r->p & SOE_N)) {
            SOE_AT(0xCEB0);
            ABS16(r, MODE7_CAMERA_FORWARD_VELOCITY_ADDR) = 0u;
            return;
        }
        SOE_AT(0xCEAC);
        ABS16(r, MODE7_CAMERA_FORWARD_VELOCITY_ADDR) = r->a;
        return;
    }
    SOE_AT(0xCE9C);
    soe_carry(r, true);
    r->a = soe_sbc16(r, r->a, ABS16(r, MODE7_CAMERA_ACCEL_RATE_ADDR));
    if (r->p & SOE_N) {
        SOE_AT(0xCEB0);
        ABS16(r, MODE7_CAMERA_FORWARD_VELOCITY_ADDR) = 0u;
        return;
    }
    SOE_AT(0xCEA2);
    ABS16(r, MODE7_CAMERA_FORWARD_VELOCITY_ADDR) = r->a;
}
