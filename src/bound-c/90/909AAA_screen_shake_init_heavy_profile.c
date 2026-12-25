/*
 * $90:9AAA screen_shake_init_heavy_profile, RTS, 16-bit A, 16-bit X and Y.
 * Configure heavy screen shake effect amplitude and displacement bounds.
 *
 * Initializes heavy screen shake effect profile. Sets active flag `$14E4 = 1`, frequency/amplitude factors `$7E:22FA =
 * $10` and `$7E:22FB = $10`, and displacement bounds `$7E:2417 = $FEA0` and `$7E:2419 = $FEB0`.
 *
 * Drafted from the asm by tools/c-to-rom/draft.mts; the description is the knowledge entry's (confirmed).
 */
#include "soe.h"
#include "soe_ram.h"

SOE_BIND(screen_shake_init_heavy_profile, 0x909AAA, RTS)
{
    SOE_AT(0x9AAA);
    ABS16(r, WEATHER_SYSTEM_ACTIVE_FLAG_ADDR) = 1u;
    RAM8(CAMERA_ZOOM_SCALE_X_ADDR) = 0x10u;
    RAM8(CAMERA_ZOOM_SCALE_Y_ADDR) = 0x10u;
    soe_set_a8(r, 0x10u);
    RAM16(CAMERA_WORLD_ORIGIN_X_ADDR) = 0xFEA0u;
    RAM16(CAMERA_WORLD_ORIGIN_Y_ADDR) = 0xFEB0u;
    r->a = 0xFEB0u;
    soe_nz16(r, r->a);
}
