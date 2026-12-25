/*
 * $91:9DFA alchemy_formula_branch_if_variable_in_range, RTS, 16-bit A, 16-bit X and Y.
 * Branch an effect script on its formula's level.
 *
 * Effect script op `$4A`: a branch on a formula's level. `FORMULA_LEVELS` (`$2F98`) indexed by 2 × formula is compared
 * with a lowest (`<$16>`) and a highest level (`<$18>`). Inside the range the script goes on (its PC `+$14,Y` advances
 * by 10 bytes), outside it jumps to `<$1A>`. Heal, Cure, Revive and others have a part per level this way (112 uses). It
 * asks while the effect runs on the field, not at the cast.
 *
 * Drafted from the asm by tools/c-to-rom/draft.mts; the description is the knowledge entry's (confirmed).
 */
#include "soe.h"
#include "soe_ram.h"

SOE_BIND(alchemy_formula_branch_if_variable_in_range, 0x919DFA, RTS)
{
    uint16_t saved_a;
    uint16_t saved_a_2;
    uint16_t saved_a_3;

    SOE_AT(0x9DFA);
    saved_a = DP16(r, 0x16u);
    SOE_PUSH(0x9DFC, saved_a);
    saved_a_2 = DP16(r, 0x18u);
    SOE_PUSH(0x9DFF, saved_a_2);
    saved_a_3 = DP16(r, 0x1Au);
    SOE_PUSH(0x9E02, saved_a_3);
    r->x = ABSI16(r, 0x0014u, r->y);
    SOE_LOAD(0x9E03, r->x);
    DP16(r, 0x16u) = LONG16(0x910004u + r->x);
    DP16(r, 0x18u) = LONG16(0x910006u + r->x);
    DP16(r, 0x1Au) = LONG16(0x910008u + r->x);
    r->x = LONG16(0x910002u + r->x);
    SOE_AT(0x9E1C);
    SOE_LOAD(0x9E1C, r->x);
    r->a = ABSI16(r, FORMULA_COMBAT_POWER_ARRAY_ADDR, r->x);
    soe_cmp16(r, r->a, DP16(r, 0x16u));
    if (r->a != DP16(r, 0x16u)) {
        SOE_AT(0x9E24);
        if (r->p & SOE_C) {
            SOE_AT(0x9E26);
            soe_cmp16(r, r->a, DP16(r, 0x18u));
            if (r->a == DP16(r, 0x18u)) {
                goto at_9E2C;
            }
            SOE_AT(0x9E2A);
            if (!(r->p & SOE_C)) {
                goto at_9E2C;
            }
        }
        SOE_AT(0x9E41);
        ABSI16(r, 0x0014u, r->y) = DP16(r, 0x1Au);
        goto at_9E36;
    }
at_9E2C:
    SOE_AT(0x9E2C);
    soe_carry(r, false);
    r->a = soe_adc16(r, ABSI16(r, 0x0014u, r->y), 0x000Au);
    ABSI16(r, 0x0014u, r->y) = r->a;
at_9E36:
    SOE_AT(0x9E36);
    DP16(r, 0x1Au) = saved_a_3;
    DP16(r, 0x18u) = saved_a_2;
    DP16(r, 0x16u) = saved_a;
    r->a = saved_a;
    soe_nz16(r, r->a);
    soe_carry(r, true);
}
