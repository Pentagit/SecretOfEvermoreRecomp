/*
 * $91:C2AD weather_system_reset_parameters, RTL, 16-bit A, 16-bit X and Y.
 * Reset ambient weather system wind velocity and oscillation parameters.
 *
 * Resets ambient weather system parameters. Sets base wind limit `$14DC = $0300`, resets wind velocity `$14DE = 0`, and
 * configures weather mode flags `$14E0 = 7`.
 *
 * Drafted from the asm by tools/c-to-rom/draft.mts; the description is the knowledge entry's (confirmed).
 */
#include "soe.h"
#include "soe_ram.h"

SOE_BIND(weather_system_reset_parameters, 0x91C2AD, RTL)
{
    SOE_AT(0xC2AD);
    ABS16(r, WEATHER_PARTICLE_PREV_SCROLL_DELTA_Y_ADDR) = 0x0300u;
    ABS16(r, WEATHER_PARTICLE_WIND_BASE_RATE_ADDR) = 0u;
    ABS16(r, WEATHER_PARTICLE_ANIM_FRAME_ADDR) = 7u;
    r->a = 7u;
    soe_nz16(r, r->a);
}
