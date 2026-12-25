/*
 * $90:D6F9 projectile_particle_decay_timer_tick, RTS, 16-bit A, 16-bit X and Y.
 * Step decay timer and position calculation for projectile particles.
 *
 * Steps decay timer for projectile particle cluster. Decrements decay counter `+$ED5,X`, adds velocity delta to
 * `+$ED0,X`, clamps minimum decay step to 1, and invokes cluster position updater `FUN_90d749` (`$90:D749`).
 *
 * Drafted from the asm by tools/c-to-rom/draft.mts; the description is the knowledge entry's (confirmed).
 */
#include "soe.h"
#include "soe_ram.h"

void sub_90D6FB_bind(soe_regs r);   /* $90:D6FB */

SOE_ENTRY_DB(projectile_particle_decay_timer_tick, 0x90D6FB)

SOE_BIND(projectile_particle_decay_timer_tick, 0x90D6F9, RTS)
{
    SOE_AT(0xD6F9);
    r->x = r->x & 0x00FFu;
    r->y = r->y & 0x00FFu;
    r->p |= SOE_M | SOE_X;
    sub_90D6FB_bind(soe_pass(r));
}
