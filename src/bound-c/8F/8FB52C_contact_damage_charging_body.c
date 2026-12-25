/*
 * $8F:B52C contact_damage_charging_body, RTS, 16-bit A, 16-bit X and Y.
 * Contact damage (charging body).
 *
 * Mutual symmetric collision evaluation between two overlapping entities (X and Y). Requires the charging entity to have
 * collision bits `$0016 & 0xC000` set and charge stamina `$002E >= 0x0400` (1024). Validates target invulnerability
 * masks (`$0016 & 0x0021`, `$0010 & 0x5022`, `$0014 & 0x070D`), current HP (`$002A > 0`), and damage source (`$0036 !=
 * attacker`). Dispatches contact attack action via `$8E:0030` and handler table `$8F:B6AE,x`, clears charge meter
 * (`$002E = 0`), and repeats identically with entities swapped.
 *
 * Drafted from the asm by tools/c-to-rom/draft.mts; the description is the knowledge entry's (confirmed).
 */
#include "soe.h"
#include "soe_ram.h"

SOE_BIND(contact_damage_charging_body, 0x8FB52C, RTS)
{
    uint16_t saved_a;
    uint16_t saved_y;
    uint16_t saved_a_2;
    uint16_t saved_y_2;
    uint16_t kept;

    SOE_AT(0xB52C);
    r->a = ABSI16(r, 0x0016u, r->x);
    if ((r->a & 0xC000u) != 0) {
        SOE_AT(0xB534);
        r->a = ABSI16(r, 0x002Eu, r->x);
        soe_cmp16(r, r->a, 0x0400u);
        if ((int16_t)(r->a - 0x0400u) >= 0) {
            SOE_AT(0xB53C);
            r->a = ABSI16(r, 0x0016u, r->y);
            if ((r->a & 0x0021u) == 0) {
                SOE_AT(0xB544);
                r->a = ABSI16(r, 0x0010u, r->y);
                if ((r->a & 0x5022u) == 0) {
                    SOE_AT(0xB54C);
                    r->a = ABSI16(r, 0x0014u, r->y);
                    if ((r->a & 0x070Du) == 0) {
                        SOE_AT(0xB554);
                        if (ABSI16(r, 0x0076u, r->y) == 0) {
                            SOE_AT(0xB559);
                            if (ABSI16(r, 0x002Au, r->y) != 0) {
                                SOE_AT(0xB55E);
                                soe_cmp16(r, r->x, ABSI16(r, 0x0036u, r->y));
                                if (r->x != ABSI16(r, 0x0036u, r->y)) {
                                    SOE_AT(0xB564);
                                    r->a = ABSI16(r, 0x0010u, r->x);
                                    if ((r->a & 2u) == 0) {
                                        SOE_AT(0xB56C);
                                        saved_a = DP16(r, 0x4Cu);
                                        SOE_PUSH(0xB56E, saved_a);
                                        DP16(r, 0x4Cu) = r->x;
                                        r->x = ABSI16(r, 0x0060u, r->x);
                                        SOE_LOAD(0xB574, r->x);
                                        r->a = LONG16(0x8E0030u + r->x);
                                        r->x = r->a;
                                        SOE_LOAD(0xB579, r->x);
                                        saved_y = r->y;
                                        SOE_PUSH(0xB57A, saved_y);
                                        soe_nz16(r, r->x);
                                        soe_call_rts(0x8F0000u | LONG16(0x8F0000u | (0xB6AEu + r->x)), r);
                                        r->x = DP16(r, 0x4Cu);
                                        SOE_LOAD(0xB57F, r->x);
                                        DP16(r, 0x4Cu) = saved_a;
                                        ABSI16(r, 0x002Eu, r->x) = 0u;
                                        r->y = saved_y;
                                    }
                                }
                            }
                        }
                    }
                }
            }
        }
    }
    SOE_AT(0xB587);
    r->a = ABSI16(r, 0x0016u, r->y);
    kept = r->y;
    r->y = r->x;
    r->x = kept;
    r->p = (uint8_t)((r->p & ~SOE_N) | ((int16_t)r->a < 0 ? SOE_N : 0));
    soe_bit_imm(r, r->a, 0xC000u);
    if ((r->a & 0xC000u) == 0) {
        SOE_AT(0xB5E5);
        return;
    }
    SOE_AT(0xB592);
    r->a = ABSI16(r, 0x002Eu, r->x);
    soe_cmp16(r, r->a, 0x0400u);
    if ((int16_t)(r->a - 0x0400u) < 0) {
        SOE_AT(0xB5E5);
        return;
    }
    SOE_AT(0xB59A);
    r->a = ABSI16(r, 0x0016u, r->y);
    r->p = (uint8_t)((r->p & ~SOE_N) | ((int16_t)r->a < 0 ? SOE_N : 0));
    soe_bit_imm(r, r->a, 0x0021u);
    if ((r->a & 0x0021u) != 0) {
        SOE_AT(0xB5E5);
        return;
    }
    SOE_AT(0xB5A2);
    r->a = ABSI16(r, 0x0010u, r->y);
    r->p = (uint8_t)((r->p & ~SOE_N) | ((int16_t)r->a < 0 ? SOE_N : 0));
    soe_bit_imm(r, r->a, 0x5022u);
    if ((r->a & 0x5022u) != 0) {
        SOE_AT(0xB5E5);
        return;
    }
    SOE_AT(0xB5AA);
    r->a = ABSI16(r, 0x0014u, r->y);
    r->p = (uint8_t)((r->p & ~SOE_N) | ((int16_t)r->a < 0 ? SOE_N : 0));
    soe_bit_imm(r, r->a, 0x070Du);
    if ((r->a & 0x070Du) != 0) {
        SOE_AT(0xB5E5);
        return;
    }
    SOE_AT(0xB5B2);
    r->a = ABSI16(r, 0x0076u, r->y);
    soe_nz16(r, r->a);
    if (r->a != 0) {
        SOE_AT(0xB5E5);
        return;
    }
    SOE_AT(0xB5B7);
    r->a = ABSI16(r, 0x002Au, r->y);
    soe_nz16(r, r->a);
    if (r->a == 0) {
        SOE_AT(0xB5E5);
        return;
    }
    SOE_AT(0xB5BC);
    r->a = r->x;
    soe_cmp16(r, r->x, ABSI16(r, 0x0036u, r->y));
    if (r->x == ABSI16(r, 0x0036u, r->y)) {
        SOE_AT(0xB5E5);
        return;
    }
    SOE_AT(0xB5C2);
    r->a = ABSI16(r, 0x0010u, r->x);
    r->p = (uint8_t)((r->p & ~SOE_N) | ((int16_t)r->a < 0 ? SOE_N : 0));
    soe_bit_imm(r, r->a, 2u);
    if ((r->a & 2u) != 0) {
        SOE_AT(0xB5E5);
        return;
    }
    SOE_AT(0xB5CA);
    saved_a_2 = DP16(r, 0x4Cu);
    SOE_PUSH(0xB5CC, saved_a_2);
    DP16(r, 0x4Cu) = r->x;
    r->x = ABSI16(r, 0x0060u, r->x);
    SOE_LOAD(0xB5D2, r->x);
    r->a = LONG16(0x8E0030u + r->x);
    r->x = r->a;
    SOE_LOAD(0xB5D7, r->x);
    saved_y_2 = r->y;
    SOE_PUSH(0xB5D8, saved_y_2);
    soe_nz16(r, r->x);
    soe_call_rts(0x8F0000u | LONG16(0x8F0000u | (0xB6AEu + r->x)), r);
    r->x = DP16(r, 0x4Cu);
    SOE_LOAD(0xB5DD, r->x);
    DP16(r, 0x4Cu) = saved_a_2;
    ABSI16(r, 0x002Eu, r->x) = 0u;
    r->a = saved_a_2;
    r->y = saved_y_2;
    soe_nz16(r, r->a);
    SOE_AT(0xB5E5);
}
