/*
 * $91:B464 companion_dog_attack_charge_tick, RTS, 16-bit A, 16-bit X and Y.
 * Companion dog combat attack charge timer and strike trigger.
 *
 * Companion dog attack charge accumulator and strike initiator. Increments charge counter `(<$60)`. When accumulated
 * charge in `(<$62)` reaches 480 frames (8 seconds), clears movement freeze bit 0 in `+$16,Y`, retrieves base attack
 * value from character definition table `$8E:000F,X`, adds random variation (-2 to +1) from RNG (`$80:859B`), and
 * executes melee strike via `func_91B621`.
 *
 * Drafted from the asm by tools/c-to-rom/draft.mts; the description is the knowledge entry's (confirmed).
 */
#include "soe.h"
#include "soe_ram.h"

void random_number_generator_bind(soe_regs r);   /* $80:859B */

SOE_ENTRY_DB(companion_dog_attack_charge_tick, 0x91B621)

SOE_BIND(companion_dog_attack_charge_tick, 0x91B464, RTS)
{
    uint16_t before;

    SOE_AT(0xB464);
    ABS16(r, DP16(r, 0x60u)) = (uint16_t)(r->a + 1u);
    r->a = ABS16(r, DP16(r, 0x62u));
    soe_cmp16(r, r->a, 0x01E0u);
    if (r->a < 0x01E0u) {
        SOE_AT(0xB496);
        r->a++;
        ABS16(r, DP16(r, 0x62u)) = r->a;
        soe_nz16(r, r->a);
        return;
    }
    SOE_AT(0xB46E);
    ABSI16(r, 0x0016u, r->y) &= 0xFFFEu;
    r->x = ABSI16(r, 0x0060u, r->y);
    SOE_LOAD(0xB477, r->x);
    r->a = LONG16(0x8E000Fu + r->x) >> 3;
    before = r->a;
    r->a = before >> 1;
    DP16(r, 0x12u) = r->a;
    soe_nz16(r, r->a);
    soe_carry(r, (before & 1u) != 0);
    random_number_generator_bind(soe_pass(r));
    r->a = soe_adc16(r, (uint16_t)((r->a & 3u) - 2u), DP16(r, 0x12u));
    soe_call_rts(0x91B621u, r);   /* entity_apply_strike_if_not_moving */
    ABS16(r, DP16(r, 0x62u)) = r->d;
    r->a = r->d;
    soe_nz16(r, r->a);
}
