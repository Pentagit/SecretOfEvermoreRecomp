/*
 * $90:D408 fog_particle_emitter_config, RTL, 16-bit A, 16-bit X and Y.
 * Fog/weather particle emitter parameter and coordinate buffer setup.
 *
 * Configures a fog or weather particle emitter descriptor in WRAM. Populates an 8-entry coordinate array at `$7E:65D1`
 * with X/Y pairs from direct page `$02` and `$04`, sets drift speed, particle density, and layer depth parameters in
 * `$150E`, `$1510`, and `$1512`, and arms the particle emitter by setting bit 0 on state word `$150C`.
 *
 * Drafted from the asm by tools/c-to-rom/draft.mts; the description is the knowledge entry's (confirmed).
 */
#include "soe.h"
#include "soe_ram.h"

SOE_OWN_DB(fog_particle_emitter_config)

SOE_BIND(fog_particle_emitter_config, 0x90D408, RTL)
{
    uint8_t caller_db;

    SOE_AT(0xD408);
    caller_db = r->db;
    r->db = 0x7Eu;
    r->x = 0x65D1u;
    r->y = 8u;
    soe_nz16(r, r->x);
    do {
        SOE_AT_LOOP(0xD414, r);
        RAM16(r->x) = DP16(r, 0x02u);
        r->a = DP16(r, 0x04u);
        RAM16(0x0002u + r->x) = r->a;
        r->x += 4u;
        r->y--;
        soe_nz16(r, r->y);
    } while (r->y != 0);
    SOE_AT(0xD425);
    SOE_AT(0xD427);
    RAM16(COLOR_CROSSFADE_CURRENT_STEP_ADDR) = DP16(r, 0x06u);
    RAM16(COLOR_CROSSFADE_TARGET_STEP_ADDR) = DP16(r, 0x08u);
    RAM16(COLOR_CROSSFADE_STEP_RATE_ADDR) = DP16(r, 0x0Au);
    r->a = RAM16(COLOR_CROSSFADE_ACTIVE_FLAG_ADDR) | 1u;
    RAM16(COLOR_CROSSFADE_ACTIVE_FLAG_ADDR) = r->a;
    r->db = caller_db;
    soe_nz8(r, caller_db);
}
