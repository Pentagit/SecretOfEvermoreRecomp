/*
 * $91:9DAF alchemy_formula_calc_total_hp_recovery, RTS, 16-bit A, 16-bit X and Y.
 * Commit HP healing across linked targets and accumulate total.
 *
 * Iterates through target entities linked at `+$2E,Y`. Summons HP heal commit for each target entity via
 * `entity_hp_heal_commit` (`$8F:C09A`), accumulates total HP recovered into `<$0C`, and stores into formula total heal
 * field `+$2A,Y`.
 *
 * Drafted from the asm by tools/c-to-rom/draft.mts; the description is the knowledge entry's (confirmed).
 */
#include "soe.h"
#include "soe_ram.h"

SOE_WRAM_DB(alchemy_formula_calc_total_hp_recovery)

SOE_ENTRY_DB(alchemy_formula_calc_total_hp_recovery, 0x8FC09A)

SOE_BIND(alchemy_formula_calc_total_hp_recovery, 0x919DAF, RTS)
{
    uint16_t saved_y;
    uint16_t saved_y_2;

    SOE_AT(0x9DAF);
    r->a = ABSI16(r, 0x0014u, r->y);
    ABSI16(r, 0x0014u, r->y) = (uint16_t)(r->a + 2u);
    saved_y = r->y;
    DP16(r, 0x0Au) = ABSI16(r, 0x002Au, r->y);
    DP16(r, 0x0Cu) = 0u;
    r->x = r->a;
    r->a = ABS16(r, CHARM_FLAGS_ADDR + 1u);
    r->p = (uint8_t)((r->p & ~SOE_N) | ((int16_t)r->a < 0 ? SOE_N : 0));
    soe_bit_imm(r, r->a, 8u);
    if ((r->a & 8u) != 0) {
        SOE_AT(0x9DC8);
        soe_carry(r, false);
        r->a = soe_adc16(r, DP16(r, 0x0Au) >> 2, DP16(r, 0x0Au));
        DP16(r, 0x0Au) = r->a;
    }
    for (;;) {
        SOE_AT_LOOP(0x9DED, r);
        r->x = ABSI16(r, 0x002Eu, r->y);
        if (r->x == 0) {
            break;
        }
        SOE_AT(0x9DD3);
        saved_y_2 = r->y;
        SOE_PUSH(0x9DD3, saved_y_2);
        r->a = DP16(r, 0x0Au);
        r->y = r->x;
        soe_cmp16(r, r->a, 0x03E7u);
        if ((int16_t)(r->a - 0x03E7u) >= 0) {
            SOE_AT(0x9DDC);
            r->a = 0x03E7u;
            soe_nz16(r, r->a);
        }
        SOE_AT(0x9DDF);
        soe_call_rtl(0x8FC09Au, r);   /* entity_hp_heal_commit */
        soe_carry(r, false);
        r->a = soe_adc16(r, DP16(r, 0x0Au), DP16(r, 0x0Cu));
        DP16(r, 0x0Cu) = r->a;
        r->y = (uint16_t)(saved_y_2 + 2u);
        soe_nz16(r, r->y);
    }
    SOE_AT(0x9DF2);
    r->a = DP16(r, 0x0Cu);
    ABSI16(r, 0x002Au, saved_y) = r->a;
    r->y = saved_y;
    soe_nz16(r, r->a);
    soe_carry(r, false);
}
