/*
 * $91:B3A4 companion_dog_fixed_combat_strike_interval, RTS, 16-bit A, 16-bit X and Y.
 * Companion dog fixed-damage combat attack trigger.
 *
 * Companion dog attack trigger without random variation. Increments counter `(<$60)`. When timer `(<$62)` reaches 120
 * frames (`$78`), fetches attack base from `$2F98,X`, scales by 2, adds 4, executes strike via `func_91B621`
 * (`$91:B621`), and clears timer.
 *
 * Drafted from the asm by tools/c-to-rom/draft.mts; the description is the knowledge entry's (confirmed).
 */
#include "soe.h"
#include "soe_ram.h"

SOE_ENTRY_DB(companion_dog_fixed_combat_strike_interval, 0x91B621)

SOE_BIND(companion_dog_fixed_combat_strike_interval, 0x91B3A4, RTS)
{
    SOE_AT(0xB3A4);
    ABS16(r, DP16(r, 0x60u)) = (uint16_t)(r->a + 1u);
    r->a = ABS16(r, DP16(r, 0x62u));
    soe_cmp16(r, r->a, 0x0078u);
    if (r->a < 0x0078u) {
        SOE_AT(0xB3C0);
        r->a++;
        ABS16(r, DP16(r, 0x62u)) = r->a;
        soe_nz16(r, r->a);
        return;
    }
    SOE_AT(0xB3AE);
    soe_carry(r, false);
    r->a = soe_adc16(r, (uint16_t)(ABSI16(r, FORMULA_COMBAT_POWER_ARRAY_ADDR, 0x003Cu) << 1), 4u);
    r->x = 0x003Cu;
    soe_call_rts(0x91B621u, r);   /* entity_apply_strike_if_not_moving */
    ABS16(r, DP16(r, 0x62u)) = r->d;
    r->a = r->d;
    soe_nz16(r, r->a);
}
