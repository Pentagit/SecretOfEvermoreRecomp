/*
 * $91:A089 weather_particle_tick_or_advance_script, RTS, 16-bit A, 16-bit X and Y.
 * Step weather particle physics or advance bytecode PC upon timer expiration.
 *
 * Decrements weather effect duration timer `+$16,Y`. If zero, advances script pointer `+$14,Y` by 2; otherwise
 * decrements timer and calls weather particle renderer `func_91C2C0` (`$91:C2C0`).
 *
 * Drafted from the asm by tools/c-to-rom/draft.mts; the description is the knowledge entry's (confirmed).
 */
#include "soe.h"
#include "soe_ram.h"

SOE_BIND(weather_particle_tick_or_advance_script, 0x91A089, RTS)
{
    uint16_t saved_y;

    SOE_AT(0xA089);
    saved_y = r->y;
    r->a = ABSI16(r, 0x0016u, r->y);
    if (r->a != 0) {
        SOE_AT(0xA09A);
        r->a--;
        ABSI16(r, 0x0016u, r->y) = r->a;
        soe_nz16(r, r->a);
        soe_call_rtl(0x91C2C0u, r);   /* alchemy_projectile_subsystem_tick */
        r->y = saved_y;
        soe_nz16(r, r->y);
        soe_carry(r, false);
        return;
    }
    SOE_AT(0xA08F);
    r->a = (uint16_t)(ABSI16(r, 0x0014u, r->y) + 2u);
    ABSI16(r, 0x0014u, r->y) = r->a;
    r->y = saved_y;
    soe_nz16(r, r->y);
    soe_carry(r, false);
}
