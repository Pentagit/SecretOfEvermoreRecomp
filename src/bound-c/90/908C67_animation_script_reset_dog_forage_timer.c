/*
 * $90:8C67 animation_script_reset_dog_forage_timer, RTS, 8-bit A, 16-bit X and Y.
 * Reset the Boy's idle timer when the animated entity is the Boy.
 *
 * If the animated entity is the Boy (`Y == $4E89`, his entity), reloads his idle timer (`BOY_IDLE_TIMER`, `$1464`) via
 * `dog_forage_random_timer_reset` (`$8F:B28D`), so an animation that runs does not count as standing still. Corrected
 * v0.470.0: `$4E89` is the Boy, not the Dog, and the timer is his idle animation's.
 *
 * Drafted from the asm by tools/c-to-rom/draft.mts; the description is the knowledge entry's (confirmed).
 */
#include "soe.h"
#include "soe_ram.h"

void dog_forage_random_timer_reset_bind(soe_regs r);   /* $8F:B28D */

SOE_BIND(animation_script_reset_dog_forage_timer, 0x908C67, RTS)
{
    SOE_AT(0x8C67);
    soe_cmp16(r, r->y, 0x4E89u);
    if (r->y != 0x4E89u) {
        SOE_AT(0x8C74);
        return;
    }
    SOE_AT(0x8C6C);
    r->p &= (uint8_t)~SOE_M;
    dog_forage_random_timer_reset_bind(soe_pass(r));
    r->p |= SOE_M;
    SOE_AT(0x8C74);
}
