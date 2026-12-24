/*
 * $91:B3E2 companion_dog_combat_strike_jitter_roll, RTS, 16-bit A, 16-bit X and Y.
 * Companion dog strike timer and randomized attack variance.
 *
 * Dog strike interval timer and attack trigger. Increments counter `(<$60)`. When timer `(<$62)` reaches 120 frames (2
 * seconds), rolls RNG (`$80:859B`) between 4 and 11, triggers combat strike via `func_91B621`, and clears timer.
 *
 * Drafted from the asm by tools/c-to-rom/draft.mts; the description is the knowledge entry's (confirmed).
 */
#include "soe.h"
#include "soe_ram.h"

void random_number_generator_bind(soe_regs r);   /* $80:859B */

SOE_ENTRY_DB(companion_dog_combat_strike_jitter_roll, 0x91B621)

SOE_BIND(companion_dog_combat_strike_jitter_roll, 0x91B3E2, RTS)
{
    SOE_AT(0xB3E2);
    ABS16(r, DP16(r, 0x60u)) = (uint16_t)(r->a + 1u);
    r->a = ABS16(r, DP16(r, 0x62u));
    soe_cmp16(r, r->a, 0x0078u);
    if (r->a < 0x0078u) {
        SOE_AT(0xB3FE);
        r->a++;
        ABS16(r, DP16(r, 0x62u)) = r->a;
        soe_nz16(r, r->a);
        return;
    }
    SOE_AT(0xB3EC);
    random_number_generator_bind(soe_pass(r));
    soe_carry(r, false);
    r->a = soe_adc16(r, r->a & 7u, 4u);
    soe_call_rts(0x91B621u, r);   /* entity_apply_strike_if_not_moving */
    ABS16(r, DP16(r, 0x62u)) = r->d;
    r->a = r->d;
    soe_nz16(r, r->a);
}
