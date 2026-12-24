/*
 * $91:C15B weather_particle_random_coordinate_roll, RTS, 16-bit A, 16-bit X and Y.
 * Generate randomized ambient weather particle spawn coordinates.
 *
 * Generates randomized ambient particle spawn coordinates. Advances circular buffer offset `$14FE` in steps of 4
 * (wrapping at 256 / `$0100`). Queries RNG (`$80:859B`) and writes random word into particle coordinate buffer
 * `$7E:2110,X`.
 *
 * Drafted from the asm by tools/c-to-rom/draft.mts; the description is the knowledge entry's (confirmed).
 */
#include "soe.h"
#include "soe_ram.h"

void random_number_generator_bind(soe_regs r);   /* $80:859B */

SOE_BIND(weather_particle_random_coordinate_roll, 0x91C15B, RTS)
{
    for (;;) {
        SOE_AT_LOOP(0xC15B, r);
        r->a = ABS16(r, WEATHER_PARTICLE_SPAWN_CURSOR_ADDR);
        soe_carry(r, false);
        r->x = r->a;
        r->a = soe_adc16(r, r->a, 4u);
        soe_cmp16(r, r->a, 0x0100u);
        if (r->a >= 0x0100u) {
            SOE_AT(0xC174);
            ABS16(r, WEATHER_PARTICLE_SPAWN_CURSOR_ADDR) = 0u;
        } else {
            SOE_AT(0xC168);
            ABS16(r, WEATHER_PARTICLE_SPAWN_CURSOR_ADDR) = r->a;
            random_number_generator_bind(soe_pass(r));
            RAM16(WEATHER_PARTICLE_BUFFER_ADDR + r->x) = r->a;
            return;
        }
    }
}
