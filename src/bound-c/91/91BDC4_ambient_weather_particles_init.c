/*
 * $91:BDC4 ambient_weather_particles_init, RTL, 16-bit A, 16-bit X and Y.
 * Ambient weather particle system random coordinate initializer.
 *
 * Initializes the ambient weather particle engine (rain, snow, ash, or leaves). Clears particle state buffer `$7E:67F0`
 * via `$80:8DB5`, calls `random_number_generator` (`$80:859B`) in a loop to generate 64 random coordinate words stored
 * at `$7E:2110..$7E:220F`, sets buffer pointer `$14EE = $2110`, and initializes particle speed and boundary timers
 * `$14F4..$14FC`.
 *
 * Drafted from the asm by tools/c-to-rom/draft.mts; the description is the knowledge entry's (confirmed).
 */
#include "soe.h"
#include "soe_ram.h"

void random_number_generator_bind(soe_regs r);   /* $80:859B */

SOE_OWN_DB(ambient_weather_particles_init)

SOE_BIND(ambient_weather_particles_init, 0x91BDC4, RTL)
{
    uint8_t caller_db;

    SOE_AT(0xBDC4);
    caller_db = r->db;
    r->db = 0x7Eu;
    DP16(r, 0x2Eu) = 0x67F0u;
    DP16(r, 0x30u) = 0x67FFu;
    r->a = 0x67FFu;
    soe_nz16(r, r->a);
    soe_call_rtl(0x808DB5u, r);   /* map_tile_index_from_world_coordinates */
    r->x = 0u;
    soe_nz16(r, r->x);
    do {
        SOE_AT_LOOP(0xBDDB, r);
        random_number_generator_bind(soe_pass(r));
        RAM16(WEATHER_PARTICLE_BUFFER_ADDR + r->x) = r->a;
        r->x += 4u;
        soe_cmp16(r, r->x, 0x0100u);
    } while (r->x < 0x0100u);
    SOE_AT(0xBDEB);
    RAM16(WEATHER_PARTICLE_CACHED_TILE_OFFSET_ADDR) = 0xFFFFu;
    RAM16(WEATHER_PARTICLE_CURRENT_WIND_ADDR) = 7u;
    RAM16(WEATHER_PARTICLE_TARGET_WIND_ADDR) = 7u;
    RAM16(WEATHER_PARTICLE_SLOT_INDEX_ADDR) = 0x2110u;
    RAM16(WEATHER_PARTICLE_WIND_CHANGE_TIMER_ADDR) = 0u;
    r->db = caller_db;
    r->a = 0x2110u;
    soe_nz8(r, caller_db);
}
