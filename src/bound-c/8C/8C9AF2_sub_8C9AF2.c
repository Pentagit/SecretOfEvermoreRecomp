/*
 * $8C:9AF2 sub_8C9AF2, RTS, 16-bit A, 16-bit X and Y.
 * CDL subroutine.
 *
 * CDL-identified subroutine entry point in ROM at $8C:9AF2.
 *
 * Drafted from the asm by tools/c-to-rom/draft.mts; the description is the knowledge entry's (confirmed).
 */
#include "soe.h"
#include "soe_ram.h"

SOE_BIND(sub_8C9AF2, 0x8C9AF2, RTS)
{
    uint16_t saved_y;
    uint8_t kept;
    bool kept_2;
    bool kept_3;
    bool kept_4;
    bool kept_5;
    bool kept_6;
    bool kept_7;
    bool kept_8;
    bool kept_9;
    bool kept_10;
    bool kept_11;
    bool kept_12;
    bool kept_13;

    SOE_AT(0x9AF2);
    r->a = soe_ror16(r, (uint16_t)(LONG16(SOE_DPPTR(r, 0x2Au) + r->y) << 8 | LONG16(SOE_DPPTR(r, 0x2Au) + r->y) >> 8));
    r->a = soe_ror16(r, r->a);
    r->a = soe_ror16(r, r->a);
    kept = (uint8_t)(r->a >> 8);
    r->a = (uint16_t)(r->a << 8 | r->a >> 8);
    soe_nz8(r, kept);
    for (;;) {
        SOE_AT_LOOP(0x996E, r);
        DP16(r, 0x0Au) &= 7u;
        r->x = r->a;
        r->a = (r->a >> 8) | DP16(r, 0x12u);
        r->y++;
        SOE_AT(0x99C9);
        saved_y = r->y;
        SOE_PUSH(0x99C9, saved_y);
        r->y = r->a;
        if (r->a >= 0xFEE0u) {
            SOE_AT(0x9A0A);
            kept_2 = ((r->a >> 3) & 1u) != 0;
            r->a = r->a >> 4;
            soe_carry(r, kept_2);
            if (r->a == 0) {
                SOE_AT(0x9A04);
                r->a = 0x98E7u;
                soe_nz16(r, r->a);
                soe_own_return(r);
                return;
            }
            SOE_AT(0x9A10);
            soe_carry(r, false);
            r->a = soe_adc16(r, r->a, 0x9FFFu);
            r->x = r->a;
            SOE_LOAD(0x9A14, r->x);
            r->a = soe_adc16(r, r->y & 0x000Fu, 2u);
            r->y = r->a;
            soe_nz16(r, r->y);
            do {
                SOE_AT_LOOP(0x9A1D, r);
                r->p |= SOE_M;
                soe_set_a8(r, ABSI8(r, DIRECT_PAGE_BLOCK_ADDR, r->x));
                ABS8(r, DP16(r, 0x02u)) = SOE_A8(r);
                ABS8(r, DP16(r, 0x08u)) = SOE_A8(r);
                r->p &= (uint8_t)~SOE_M;
                DP16(r, 0x02u)++;
                DP16(r, 0x08u)++;
                r->a = DP16(r, 0x08u);
                if (r->a == DP16(r, 0x0Cu)) {
                    SOE_AT(0x9A32);
                    DP16(r, 0x08u) = 0xA000u;
                    r->a = 0xA000u;
                }
                SOE_AT(0x9A37);
                r->x++;
                soe_cmp16(r, r->x, DP16(r, 0x0Cu));
                if (r->x == DP16(r, 0x0Cu)) {
                    SOE_AT(0x9A3C);
                    r->x = 0xA000u;
                }
                SOE_AT(0x9A3F);
                r->y--;
                soe_nz16(r, r->y);
            } while (r->y != 0);
        } else {
            SOE_AT(0x99D0);
            kept_3 = ((r->a >> 3) & 1u) != 0;
            r->a = r->a >> 4;
            soe_carry(r, kept_3);
            if (r->a == 0) {
                SOE_AT(0x9A04);
                r->a = 0x98E7u;
                soe_nz16(r, r->a);
                soe_own_return(r);
                return;
            }
            SOE_AT(0x99D6);
            soe_carry(r, false);
            r->a = soe_adc16(r, r->a, 0x9FFFu);
            r->x = r->a;
            SOE_LOAD(0x99DA, r->x);
            r->a = soe_adc16(r, r->y & 0x000Fu, 2u);
            r->y = r->a;
            soe_nz16(r, r->y);
            do {
                SOE_AT_LOOP(0x99E3, r);
                r->p |= SOE_M;
                soe_set_a8(r, ABSI8(r, DIRECT_PAGE_BLOCK_ADDR, r->x));
                ABS8(r, DP16(r, 0x02u)) = SOE_A8(r);
                ABS8(r, DP16(r, 0x08u)) = SOE_A8(r);
                r->p &= (uint8_t)~SOE_M;
                DP16(r, 0x02u)++;
                DP16(r, 0x08u)++;
                r->a = DP16(r, 0x08u);
                soe_cmp16(r, r->a, DP16(r, 0x0Cu));
                if (r->a == DP16(r, 0x0Cu)) {
                    SOE_AT(0x99F8);
                    DP16(r, 0x08u) = 0xA000u;
                    r->a = 0xA000u;
                }
                SOE_AT(0x99FD);
                r->x++;
                r->y--;
                soe_nz16(r, r->y);
            } while (r->y != 0);
            SOE_AT(0x9A01);
        }
        SOE_AT(0x9A42);
        r->y = saved_y;
        SOE_AT(0x98FD);
        r->x = (uint16_t)(DP16(r, 0x0Au) << 1);
        SOE_LOAD(0x9902, r->x);
        DP16(r, 0x0Eu) = ROM16(0x8C9A46u + r->x);
        r->p = (uint8_t)((r->p & ~SOE_V) | ((DP16(r, 0x0Eu) & 0x4000u) != 0 ? SOE_V : 0));
        if (((LONG16(SOE_DPPTR(r, 0x2Au) + r->y) << 8 | LONG16(SOE_DPPTR(r, 0x2Au) + r->y) >> 8) & DP16(r, 0x0Eu)) != 0) {
            break;
        }
        SOE_AT(0x9940);
        r->a = DP16(r, 0x0Au);
        soe_cmp16(r, r->a, 7u);
        if (r->a < 7u) {
            goto at_994F;
        }
        SOE_AT(0x9947);
        if (!(r->p & SOE_Z)) {
            goto at_9949;
        }
        SOE_AT(0x9981);
        r->a = ((LONG16(SOE_DPPTR(r, 0x2Au) + r->y) << 8 | LONG16(SOE_DPPTR(r, 0x2Au) + r->y) >> 8) << 8) & 0xFF00u;
        DP16(r, 0x12u) = r->a;
        DP16(r, 0x0Au)++;
        r->x = DP16(r, 0x0Au);
        r->y++;
        soe_cmp16(r, r->x, 9u);
        if (r->x >= 9u) {
            SOE_AT(0x999B);
            r->a = r->x & 7u;
            DP16(r, 0x0Au) = r->a;
            r->x = r->a;
            r->y++;
        }
        SOE_AT(0x99A3);
        r->a = (uint16_t)(LONG16(SOE_DPPTR(r, 0x2Au) + r->y) << 8 | LONG16(SOE_DPPTR(r, 0x2Au) + r->y) >> 8);
        r->x--;
        soe_nz16(r, r->x);
        if ((int16_t)r->x >= 0) {
            SOE_AT(0x99A9);
            r->x--;
            kept_4 = (r->a & 0x8000u) != 0;
            r->a = (uint16_t)(r->a << 1);
            soe_nz16(r, r->x);
            soe_carry(r, kept_4);
            if ((int16_t)r->x >= 0) {
                SOE_AT(0x99AD);
                r->x--;
                kept_5 = (r->a & 0x8000u) != 0;
                r->a = (uint16_t)(r->a << 1);
                soe_nz16(r, r->x);
                soe_carry(r, kept_5);
                if ((int16_t)r->x >= 0) {
                    SOE_AT(0x99B1);
                    r->x--;
                    kept_6 = (r->a & 0x8000u) != 0;
                    r->a = (uint16_t)(r->a << 1);
                    soe_nz16(r, r->x);
                    soe_carry(r, kept_6);
                    if ((int16_t)r->x >= 0) {
                        SOE_AT(0x99B5);
                        r->x--;
                        kept_7 = (r->a & 0x8000u) != 0;
                        r->a = (uint16_t)(r->a << 1);
                        soe_nz16(r, r->x);
                        soe_carry(r, kept_7);
                        if ((int16_t)r->x >= 0) {
                            SOE_AT(0x99B9);
                            r->x--;
                            kept_8 = (r->a & 0x8000u) != 0;
                            r->a = (uint16_t)(r->a << 1);
                            soe_nz16(r, r->x);
                            soe_carry(r, kept_8);
                            if ((int16_t)r->x >= 0) {
                                SOE_AT(0x99BD);
                                r->x--;
                                kept_9 = (r->a & 0x8000u) != 0;
                                r->a = (uint16_t)(r->a << 1);
                                soe_nz16(r, r->x);
                                soe_carry(r, kept_9);
                                if ((int16_t)r->x >= 0) {
                                    SOE_AT(0x99C1);
                                    r->x--;
                                    kept_10 = (r->a & 0x8000u) != 0;
                                    r->a = (uint16_t)(r->a << 1);
                                    soe_nz16(r, r->x);
                                    soe_carry(r, kept_10);
                                    if ((int16_t)r->x >= 0) {
                                        SOE_AT(0x99C5);
                                        r->y++;
                                        kept_11 = (r->a & 0x8000u) != 0;
                                        r->a = (uint16_t)(r->a << 1);
                                        soe_nz16(r, r->y);
                                        soe_carry(r, kept_11);
                                    }
                                }
                            }
                        }
                    }
                }
            }
        }
    }
    SOE_AT(0x9910);
    r->a = DP16(r, 0x0Au);
    if (r->a >= 8u) {
        SOE_AT(0x9917);
        r->a &= 7u;
        DP16(r, 0x0Au) = r->a;
        r->y++;
    }
    SOE_AT(0x991D);
    kept_12 = (r->a & 0x8000u) != 0;
    r->a = (uint16_t)(r->a << 1);
    r->x = r->a;
    SOE_LOAD(0x991E, r->x);
    soe_nz16(r, r->x);
    soe_carry(r, kept_12);
    soe_call_rtl(0x8C0000u | LONG16(0x8C0000u | (0x9B12u + r->x)), r);   /* a jump: the handler returns for this routine */
    return;
at_9949:
    SOE_AT(0x9949);
    r->a &= 7u;
    DP16(r, 0x0Au) = r->a;
    r->y++;
at_994F:
    SOE_AT(0x994F);
    kept_13 = (r->a & 0x8000u) != 0;
    r->a = (uint16_t)(r->a << 1);
    r->x = r->a;
    SOE_LOAD(0x9950, r->x);
    soe_nz16(r, r->x);
    soe_carry(r, kept_13);
    soe_call_rts(0x8C0000u | LONG16(0x8C0000u | (0x9A66u + r->x)), r);   /* a jump: the handler returns for this routine */
}
