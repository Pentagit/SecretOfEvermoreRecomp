/*
 * $8C:8658 target_candidate_filter, RTL, 16-bit A, 16-bit X and Y.
 * Target candidate filter by request mask $05AD.
 *
 * Decides whether an entity can be picked as a target for a request, for example a cursor or an effect looking for
 * targets. The caller puts its rules in the mask at `$05AD`. Two bits of the character record's `+$07` flags are only
 * for this filter.
 *
 * Drafted from the asm by tools/c-to-rom/draft.mts; the description is the knowledge entry's (likely).
 */
#include "soe.h"
#include "soe_ram.h"

SOE_BIND(target_candidate_filter, 0x8C8658, RTL)
{
    uint16_t saved_x;
    uint16_t saved_x_2;

    SOE_AT(0x8658);
    r->a = ABS16(r, TARGET_REQUEST_MASK_ADDR);
    if ((r->a & 4u) == 0) {
        SOE_AT(0x8660);
        soe_carry(r, true);
        r->a = soe_sbc16(r, ABSI16(r, 0x001Au, r->y), DP16(r, 0x59u));
        soe_cmp16(r, r->a, 0xFFF8u);
        if ((int16_t)(r->a - 0xFFF8u) < 0) {
            goto at_869A;
        }
        SOE_AT(0x866B);
        soe_cmp16(r, r->a, 0x0108u);
        if ((int16_t)(r->a - 0x0108u) >= 0) {
            goto at_869A;
        }
        SOE_AT(0x8670);
        soe_carry(r, true);
        r->a = soe_sbc16(r, ABSI16(r, 0x001Cu, r->y), DP16(r, 0x5Bu));
        soe_cmp16(r, r->a, 0xFFF8u);
        if ((int16_t)(r->a - 0xFFF8u) < 0) {
            goto at_869A;
        }
        SOE_AT(0x867B);
        soe_cmp16(r, r->a, 0x00F8u);
        if ((int16_t)(r->a - 0x00F8u) >= 0) {
            goto at_869A;
        }
    }
    SOE_AT(0x8680);
    r->a = ABS16(r, TARGET_REQUEST_MASK_ADDR);
    if ((r->a & 0x0800u) == 0) {
        SOE_AT(0x8690);
        if ((r->a & 0x0400u) == 0) {
            SOE_AT(0x869D);
            if ((r->a & 0x4000u) == 0) {
                SOE_AT(0x86B2);
                r->a = ABSI16(r, 0x0010u, r->y);
                r->p = (uint8_t)((r->p & ~SOE_N) | ((int16_t)r->a < 0 ? SOE_N : 0));
                soe_bit_imm(r, r->a, 0x4000u);
                if ((r->a & 0x4000u) != 0) {
                    goto at_869A;
                }
                SOE_AT(0x86BA);
                if ((r->a & 2u) != 0) {
                    SOE_AT(0x86CE);
                    r->a = ABS16(r, TARGET_REQUEST_MASK_ADDR);
                    r->p = (uint8_t)((r->p & ~SOE_N) | ((int16_t)r->a < 0 ? SOE_N : 0));
                    soe_bit_imm(r, r->a, 0x0020u);
                    if ((r->a & 0x0020u) == 0) {
                        SOE_AT(0x8717);
                        soe_carry(r, true);
                        return;
                    }
                    SOE_AT(0x86D6);
                    saved_x_2 = r->x;
                    SOE_PUSH(0x86D6, saved_x_2);
                    r->x = ABSI16(r, 0x0060u, r->y);
                    SOE_LOAD(0x86D7, r->x);
                    r->a = LONG16(0x8E0007u + r->x);
                    r->x = saved_x_2;
                    r->p = (uint8_t)((r->p & ~SOE_N) | ((int16_t)r->x < 0 ? SOE_N : 0));
                    soe_bit_imm(r, r->a, 4u);
                    if ((r->a & 4u) == 0) {
                        SOE_AT(0x8717);
                        soe_carry(r, true);
                        return;
                    }
                    SOE_AT(0x86E4);
                } else {
                    SOE_AT(0x86BF);
                    if ((r->a & 4u) != 0) {
                        SOE_AT(0x86E6);
                        r->a = ABS16(r, TARGET_REQUEST_MASK_ADDR);
                        r->p = (uint8_t)((r->p & ~SOE_N) | ((int16_t)r->a < 0 ? SOE_N : 0));
                        soe_bit_imm(r, r->a, 8u);
                        if ((r->a & 8u) == 0) {
                            SOE_AT(0x8717);
                            soe_carry(r, true);
                            return;
                        }
                    } else {
                        SOE_AT(0x86C4);
                        r->a = ABS16(r, TARGET_REQUEST_MASK_ADDR);
                        r->p = (uint8_t)((r->p & ~SOE_N) | ((int16_t)r->a < 0 ? SOE_N : 0));
                        soe_bit_imm(r, r->a, 0x0010u);
                        if ((r->a & 0x0010u) == 0) {
                            SOE_AT(0x8717);
                            soe_carry(r, true);
                            return;
                        }
                        SOE_AT(0x86CC);
                    }
                }
            } else {
                SOE_AT(0x86A2);
                saved_x = r->x;
                SOE_PUSH(0x86A2, saved_x);
                r->x = ABSI16(r, 0x0060u, r->y);
                SOE_LOAD(0x86A3, r->x);
                r->a = LONG16(0x8E0007u + r->x);
                r->x = saved_x;
                r->p = (uint8_t)((r->p & ~SOE_N) | ((int16_t)r->x < 0 ? SOE_N : 0));
                soe_bit_imm(r, r->a, 8u);
                if ((r->a & 8u) == 0) {
                    goto at_869A;
                }
                SOE_AT(0x86B0);
            }
        } else {
            SOE_AT(0x8695);
            soe_cmp16(r, r->y, 0x4F37u);
            if (r->y != 0x4F37u) {
                goto at_869A;
            }
        }
    } else {
        SOE_AT(0x8688);
        soe_cmp16(r, r->y, 0x4E89u);
        if (r->y != 0x4E89u) {
            SOE_AT(0x868D);
            SOE_AT(0x8717);
            soe_carry(r, true);
            return;
        }
    }
    SOE_AT(0x86EE);
    if (ABSI16(r, 0x002Au, r->y) != 0) {
        SOE_AT(0x86FD);
        r->a = ABS16(r, TARGET_REQUEST_MASK_ADDR);
        r->p = (uint8_t)((r->p & ~SOE_N) | ((int16_t)r->a < 0 ? SOE_N : 0));
        soe_bit_imm(r, r->a, 0x1000u);
        if ((r->a & 0x1000u) != 0) {
            SOE_AT(0x8717);
            soe_carry(r, true);
            return;
        }
    } else {
        SOE_AT(0x86F3);
        r->a = ABS16(r, TARGET_REQUEST_MASK_ADDR);
        r->p = (uint8_t)((r->p & ~SOE_N) | ((int16_t)r->a < 0 ? SOE_N : 0));
        soe_bit_imm(r, r->a, 0x1080u);
        if ((r->a & 0x1080u) == 0) {
            SOE_AT(0x86FB);
            SOE_AT(0x8717);
            soe_carry(r, true);
            return;
        }
    }
    SOE_AT(0x8705);
    r->a = ABSI16(r, 0x0010u, r->y);
    r->p = (uint8_t)((r->p & ~SOE_N) | ((int16_t)r->a < 0 ? SOE_N : 0));
    soe_bit_imm(r, r->a, 0x1000u);
    if ((r->a & 0x1000u) == 0) {
        SOE_AT(0x8715);
        soe_carry(r, false);
        return;
    }
    SOE_AT(0x870D);
    r->a = ABS16(r, TARGET_REQUEST_MASK_ADDR);
    r->p = (uint8_t)((r->p & ~SOE_N) | ((int16_t)r->a < 0 ? SOE_N : 0));
    soe_bit_imm(r, r->a, 0x0040u);
    if ((r->a & 0x0040u) == 0) {
        SOE_AT(0x8717);
        soe_carry(r, true);
        return;
    }
    SOE_AT(0x8715);
    soe_carry(r, false);
    return;
at_869A:
    SOE_AT(0x869A);
    SOE_AT(0x8717);
    soe_carry(r, true);
}
