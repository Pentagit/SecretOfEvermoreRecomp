/*
 * $8F:B5F2 strike_projectile_hit_test_melee_enters_at, RTL, 16-bit A, 16-bit X and Y.
 * Strike / projectile hit test (melee enters at `$8F:B5E6`).
 *
 * Weapon projectile / general strike hit test against active entity list `$7E:3DDF`. Melee weapons enter at `$8F:B5E6`
 * to resolve weapon action ID from `$8E:0030,x` into `$7E:0E9A`. Tests candidate faction (`$0010,y ^ party`), living HP
 * (`$002A > 0`), invulnerability flash (`$0016 & 0x0020`), repeat hit source (`$0036 != attacker`), dying states (`$0014
 * & 0x070D`), torso hurtbox vertical overlap `2*(|dy| - r) < h` and horizontal overlap `2*(|dx| - r) < w`, altitude gap
 * `< 0x0460`, and plane alignment. Dispatches attack proc through `$8F:B6AE,x`.
 *
 * Drafted from the asm by tools/c-to-rom/draft.mts; the description is the knowledge entry's (confirmed).
 */
#include "soe.h"
#include "soe_ram.h"

SOE_WRAM_DB(strike_projectile_hit_test_melee_enters_at)

SOE_BIND(strike_projectile_hit_test_melee_enters_at, 0x8FB5F2, RTL)
{
    uint16_t saved_a;
    uint16_t saved_a_2;
    uint16_t saved_y;

    SOE_AT(0xB5F2);
    r->x = DP16(r, 0x4Cu);
    SOE_LOAD(0xB5F2, r->x);
    soe_carry(r, true);
    r->a = soe_sbc16(r, 0x0280u, DP16(r, 0x4Au));
    DP16(r, 0x4Au) = r->a;
    saved_a = (ABSI16(r, 0x0010u, r->x) ^ 4u) & 4u;
    SOE_PUSH(0xB605, saved_a);
    r->a = 0x5006u;
    soe_cmp16(r, r->x, 0x4E89u);
    if (r->x < 0x4E89u) {
        SOE_AT(0xB60E);
        r->a |= 0x0020u;
    }
    SOE_AT(0xB611);
    saved_a_2 = r->a;
    SOE_PUSH(0xB611, saved_a_2);
    r->y = ABS16(r, ACTIVE_ENTITY_HEAD_ADDR);
    soe_nz16(r, r->y);
    for (;;) {
        SOE_AT_LOOP(0xB615, r);
        if (((ABSI16(r, 0x0010u, r->y) ^ saved_a) & saved_a_2) == 0) {
            SOE_AT(0xB61E);
            if (ABSI16(r, 0x002Au, r->y) != 0) {
                SOE_AT(0xB623);
                r->a = ABSI16(r, 0x0016u, r->y);
                if ((r->a & 0x0020u) == 0) {
                    SOE_AT(0xB62B);
                    r->a = ABSI16(r, 0x0036u, r->y);
                    soe_cmp16(r, r->a, DP16(r, 0x4Cu));
                    if (r->a != DP16(r, 0x4Cu)) {
                        SOE_AT(0xB632);
                        r->a = ABSI16(r, 0x0014u, r->y);
                        if ((r->a & 0x070Du) == 0) {
                            SOE_AT(0xB63A);
                            r->x = ABSI16(r, 0x0060u, r->y);
                            SOE_LOAD(0xB63A, r->x);
                            soe_carry(r, false);
                            r->a = soe_adc16(r, ABSI16(r, 0x001Cu, r->y), 0x0010u);
                            r->a = (uint16_t)(r->a + ABSI16(r, 0x0044u, r->y) + (r->p & SOE_C) - DP16(r, 0x48u));
                            if ((int16_t)r->a < 0) {
                                SOE_AT(0xB64C);
                                r->a = (uint16_t)((r->a - 1u) ^ 0xFFFFu);
                            }
                            SOE_AT(0xB650);
                            soe_carry(r, true);
                            r->a = soe_sbc16(r, r->a, LONG16(0x8E000Du + r->x));
                            r->a = (uint16_t)(r->a << 1);
                            soe_cmp16(r, r->a, DP16(r, 0x40u));
                            if ((int16_t)(r->a - DP16(r, 0x40u)) < 0) {
                                SOE_AT(0xB65A);
                                r->a = (uint16_t)(ABSI16(r, 0x001Au, r->y) + ABSI16(r, 0x0042u, r->y) - DP16(r, 0x46u));
                                if ((int16_t)r->a < 0) {
                                    SOE_AT(0xB666);
                                    r->a = (uint16_t)((r->a - 1u) ^ 0xFFFFu);
                                }
                                SOE_AT(0xB66A);
                                soe_carry(r, true);
                                r->a = soe_sbc16(r, r->a, LONG16(0x8E000Du + r->x));
                                r->a = (uint16_t)(r->a << 1);
                                soe_cmp16(r, r->a, DP16(r, 0x3Eu));
                                if ((int16_t)(r->a - DP16(r, 0x3Eu)) < 0) {
                                    SOE_AT(0xB674);
                                    soe_carry(r, false);
                                    r->a = soe_adc16(r, ABSI16(r, 0x001Eu, r->y), DP16(r, 0x4Au));
                                    soe_cmp16(r, r->a, 0x0460u);
                                    if (r->a < 0x0460u) {
                                        SOE_AT(0xB67F);
                                        r->a = DP16(r, 0x44u);
                                        if ((r->a & 0x0040u) == 0) {
                                            SOE_AT(0xB686);
                                            r->a = ABSI16(r, 0x0018u, r->y);
                                            if ((r->a & 0x0040u) == 0) {
                                                SOE_AT(0xB68E);
                                                soe_cmp16(r, r->a, DP16(r, 0x44u));
                                                if (r->a != DP16(r, 0x44u)) {
                                                    goto at_B692;
                                                }
                                            }
                                        }
                                        SOE_AT(0xB6A1);
                                        saved_y = r->y;
                                        SOE_PUSH(0xB6A1, saved_y);
                                        r->x = ABS16(r, ATTACK_SOURCE_ENTITY_ADDR);
                                        SOE_LOAD(0xB6A2, r->x);
                                        soe_nz16(r, r->x);
                                        soe_call_rts(0x8F0000u | LONG16(0x8F0000u | (0xB6AEu + r->x)), r);
                                        if (r->p & SOE_C) {
                                            SOE_AT(0xB69E);
                                            r->y = saved_y;
                                        } else {
                                            SOE_AT(0xB6AA);
                                            r->a = saved_a;
                                            r->y = saved_y;
                                            soe_nz16(r, r->a);
                                            return;
                                        }
                                    }
                                }
                            }
                        }
                    }
                }
            }
        }
    at_B692:
        SOE_AT(0xB692);
        r->a = ABSI16(r, 0x005Eu, r->y);
        r->y = r->a;
        soe_nz16(r, r->y);
        if (r->y == 0) {
            SOE_AT(0xB69B);
            r->a = saved_a;
            soe_nz16(r, r->a);
            return;
        }
        SOE_AT(0xB698);
    }
}
