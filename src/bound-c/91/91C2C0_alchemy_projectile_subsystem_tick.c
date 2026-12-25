/*
 * $91:C2C0 alchemy_projectile_subsystem_tick, RTL, 16-bit A, 16-bit X and Y.
 * Alchemy projectile physics, collision, and fade tick.
 *
 * Advances simulation for active alchemy projectile particles in Bank `$91`. Sets data bank to `$91` and runs projectile
 * trajectory physics (`$91:C3A4`), entity collision detection (`$91:C31F`), and visual expiration fading (`$91:C2D1`).
 *
 * Drafted from the asm by tools/c-to-rom/draft.mts; the description is the knowledge entry's (confirmed).
 */
#include "soe.h"
#include "soe_ram.h"

void hdma_vertical_scanline_table_interpolate_bind(soe_regs r);   /* $91:C3A4 */

SOE_OWN_DB(alchemy_projectile_subsystem_tick)

SOE_BIND(alchemy_projectile_subsystem_tick, 0x91C2C0, RTL)
{
    uint8_t caller_db;

    SOE_AT(0xC2C0);
    caller_db = r->db;
    r->db = 0x91u;
    soe_nz8(r, 0x91u);
    hdma_vertical_scanline_table_interpolate_bind(soe_pass(r));
    soe_call_rts(0x91C31Fu, r);   /* hdma_gradient_channel_5_table_upload */
    soe_call_rts(0x91C2D1u, r);   /* weather_particle_wind_oscillation_tick */
    r->db = caller_db;
    soe_nz8(r, caller_db);
}
