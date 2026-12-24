/*
 * $8F:827A combat_party_exp_award_and_level_up_check, RTL, 16-bit A, 16-bit X and Y.
 * Awards defeated enemy experience points to the party, checks level thresholds, and triggers level up.
 *
 * Low confidence — Awards defeated enemy experience points to the party, checks level thresholds, and triggers level up.
 *
 * Drafted from the asm by tools/c-to-rom/draft.mts; the description is the knowledge entry's (guess).
 */
#include "soe.h"
#include "soe_ram.h"

SOE_WRAM_DB(combat_party_exp_award_and_level_up_check)

SOE_ENTRY_DB(combat_party_exp_award_and_level_up_check, 0x8F8310, 0x8F84F5)

SOE_BIND(combat_party_exp_award_and_level_up_check, 0x8F827A, RTL)
{
    SOE_AT(0x827A);
    r->a = ABS16(r, CHARM_FLAGS_ADDR);
    if ((r->a & 2u) == 0) {
        SOE_AT(0x8285);
        r->y = DP16(r, 0x4Cu);
        r->x = ABSI16(r, 0x0060u, r->y);
        SOE_LOAD(0x8287, r->x);
        r->a = ABS16(r, BOY_STATS_ADDR + 0x2Au);
        soe_cmp16(r, r->a, 0x0063u);
        if ((int16_t)(r->a - 0x0063u) < 0) {
            SOE_AT(0x8292);
            soe_carry(r, false);
            r->a = soe_adc16(r, LONG16(0x8E0023u + r->x), ABS16(r, BOY_STATS_ADDR + 0x23u));
            ABS16(r, BOY_STATS_ADDR + 0x23u) = r->a;
            r->a = soe_adc16(r, LONG16(0x8E0025u + r->x), ABS16(r, BOY_STATS_ADDR + 0x25u));
            ABS16(r, BOY_STATS_ADDR + 0x25u) = r->a;
            soe_cmp16(r, r->a, ABS16(r, ENTITY_PLAYER_BOY_ADDR + 0x96u));
            if ((int16_t)(r->a - ABS16(r, ENTITY_PLAYER_BOY_ADDR + 0x96u)) >= 0) {
                SOE_AT(0x82AC);
                if (r->p & SOE_Z) {
                    SOE_AT(0x82AE);
                    r->a = ABS16(r, BOY_STATS_ADDR + 0x23u);
                    soe_cmp16(r, r->a, ABS16(r, ENTITY_PLAYER_BOY_ADDR + 0x94u));
                    if (r->a < ABS16(r, ENTITY_PLAYER_BOY_ADDR + 0x94u)) {
                        goto at_82BA;
                    }
                }
                SOE_AT(0x82B6);
                soe_call_rtl(0x8F8310u, r);   /* boy_level_up_milestone_and_stats_advance */
            }
        }
    } else {
        SOE_AT(0x8282);
    }
at_82BA:
    SOE_AT(0x82BA);
    r->a = ABS16(r, ENTITY_COMPANION_DOG_ADDR + 0x2Au);
    soe_nz16(r, r->a);
    if (r->a == 0) {
        SOE_AT(0x82FC);
        return;
    }
    SOE_AT(0x82BF);
    r->a = ABS16(r, CHARM_FLAGS_ADDR);
    r->p = (uint8_t)((r->p & ~SOE_N) | ((int16_t)r->a < 0 ? SOE_N : 0));
    soe_bit_imm(r, r->a, 1u);
    if ((r->a & 1u) != 0) {
        SOE_AT(0x82FC);
        return;
    }
    SOE_AT(0x82C7);
    r->y = DP16(r, 0x4Cu);
    r->x = ABSI16(r, 0x0060u, r->y);
    SOE_LOAD(0x82C9, r->x);
    r->a = ABS16(r, DOG_STATS_ADDR + 0x2Au);
    soe_cmp16(r, r->a, 0x0063u);
    if ((int16_t)(r->a - 0x0063u) >= 0) {
        SOE_AT(0x82FC);
        return;
    }
    SOE_AT(0x82D4);
    soe_carry(r, false);
    r->a = soe_adc16(r, LONG16(0x8E0023u + r->x), ABS16(r, DOG_STATS_ADDR + 0x23u));
    ABS16(r, DOG_STATS_ADDR + 0x23u) = r->a;
    r->a = soe_adc16(r, LONG16(0x8E0025u + r->x), ABS16(r, DOG_STATS_ADDR + 0x25u));
    ABS16(r, DOG_STATS_ADDR + 0x25u) = r->a;
    soe_cmp16(r, r->a, ABS16(r, ENTITY_COMPANION_DOG_ADDR + 0x96u));
    if ((int16_t)(r->a - ABS16(r, ENTITY_COMPANION_DOG_ADDR + 0x96u)) < 0) {
        SOE_AT(0x82FC);
        return;
    }
    SOE_AT(0x82EE);
    if (r->p & SOE_Z) {
        SOE_AT(0x82F0);
        r->a = ABS16(r, DOG_STATS_ADDR + 0x23u);
        soe_cmp16(r, r->a, ABS16(r, ENTITY_COMPANION_DOG_ADDR + 0x94u));
        if ((int16_t)(r->a - ABS16(r, ENTITY_COMPANION_DOG_ADDR + 0x94u)) < 0) {
            SOE_AT(0x82FC);
            return;
        }
    }
    SOE_AT(0x82F8);
    soe_call_rtl(0x8F84F5u, r);   /* dog_level_up_milestone_and_stats_advance */
    SOE_AT(0x82FC);
}
