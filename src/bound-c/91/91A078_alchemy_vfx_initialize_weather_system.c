/*
 * $91:A078 alchemy_vfx_initialize_weather_system, RTS, 16-bit A, 16-bit X and Y.
 * Initialize ambient weather simulation subsystem from effect script.
 *
 * Initializes ambient weather simulation subsystem via `func_91C2AD` (`$91:C2AD`) and advances effect script PC `+$14,Y`
 * by 2 bytes.
 *
 * Drafted from the asm by tools/c-to-rom/draft.mts; the description is the knowledge entry's (confirmed).
 */
#include "soe.h"
#include "soe_ram.h"

SOE_BIND(alchemy_vfx_initialize_weather_system, 0x91A078, RTS)
{
    uint16_t saved_y;

    SOE_AT(0xA078);
    saved_y = r->y;
    soe_call_rtl(0x91C2ADu, r);   /* weather_system_reset_parameters */
    r->a = ABSI16(r, 0x0014u, saved_y);
    r->x = r->a;
    r->a += 2u;
    ABSI16(r, 0x0014u, saved_y) = r->a;
    r->y = saved_y;
    soe_nz16(r, r->a);
    soe_carry(r, true);
}
