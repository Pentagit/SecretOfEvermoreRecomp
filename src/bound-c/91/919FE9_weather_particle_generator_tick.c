/*
 * $91:9FE9 weather_particle_generator_tick, RTS, 16-bit A, 16-bit X and Y.
 * Trigger ambient weather particle spawner update from effect script.
 *
 * Invokes ambient weather particle spawner/updater `func_91BDC4` (`$91:BDC4`) and advances effect script PC `+$14,Y` by
 * 2 bytes.
 *
 * Drafted from the asm by tools/c-to-rom/draft.mts; the description is the knowledge entry's (confirmed).
 */
#include "soe.h"
#include "soe_ram.h"

SOE_BIND(weather_particle_generator_tick, 0x919FE9, RTS)
{
    uint16_t saved_y;

    SOE_AT(0x9FE9);
    saved_y = r->y;
    soe_call_rtl(0x91BDC4u, r);   /* ambient_weather_particles_init */
    r->a = (uint16_t)(ABSI16(r, 0x0014u, saved_y) + 2u);
    ABSI16(r, 0x0014u, saved_y) = r->a;
    r->y = saved_y;
    soe_nz16(r, r->a);
    soe_carry(r, false);
}
