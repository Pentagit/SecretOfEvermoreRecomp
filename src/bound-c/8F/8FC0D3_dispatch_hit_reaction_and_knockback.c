/*
 * $8F:C0D3 dispatch_hit_reaction_and_knockback (knowledge/routines/dispatch_hit_reaction_and_knockback.md), RTL, 16-bit A and X.
 *
 * Applies damage and hit reactions to victim entity Y with incoming damage in A.
 * If target has invulnerability/death flags set in +$10,Y or +$14,Y, clears damage in $7E:0EA0 and returns.
 * Otherwise sets hit reaction flags in +$12,Y (0x0438 or 0x0080), halves damage if flag 0x2000 is set,
 * clamps damage to 999 ($03E7), and accumulates into target pending damage buffer +$76,Y.
 */

#include "soe.h"
#include "soe_ram.h"

/* The body is a draft (tools/c-to-rom/draft.mts --replace): the hand-written one was off where the recordings do not go
 * (the recomp's bind check: registers, flags or clocks). */
SOE_BIND(dispatch_hit_reaction_and_knockback, 0x8FC0D3, RTL)
{
    SOE_AT(0xC0D3);
    ABS16(r, DAMAGE_RESULT_REG_ADDR) = r->a;
    r->a = ABSI16(r, 0x0010u, r->y);
    r->p = (uint8_t)((r->p & ~SOE_N) | ((int16_t)r->a < 0 ? SOE_N : 0));
    soe_bit_imm(r, r->a, 0x4000u);
    if ((r->a & 0x4000u) != 0) {
        SOE_AT(0xC11D);
        ABS16(r, DAMAGE_RESULT_REG_ADDR) = 0u;
        return;
    }
    SOE_AT(0xC0DE);
    r->a = ABSI16(r, 0x0014u, r->y);
    r->p = (uint8_t)((r->p & ~SOE_N) | ((int16_t)r->a < 0 ? SOE_N : 0));
    soe_bit_imm(r, r->a, 0x010Du);
    if ((r->a & 0x010Du) != 0) {
        SOE_AT(0xC11D);
        ABS16(r, DAMAGE_RESULT_REG_ADDR) = 0u;
        return;
    }
    SOE_AT(0xC0E6);
    if ((r->a & 2u) == 0) {
        SOE_AT(0xC0F6);
        r->a = ABSI16(r, 0x0012u, r->y) | 0x0438u;
        ABSI16(r, 0x0012u, r->y) = r->a;
        if ((r->a & 0x2000u) != 0) {
            SOE_AT(0xC104);
            ABS16(r, DAMAGE_RESULT_REG_ADDR) >>= 1;
        }
        SOE_AT(0xC107);
        r->a = ABS16(r, DAMAGE_RESULT_REG_ADDR);
        if (r->a < 0x03E8u) {
            SOE_AT(0xC112);
            ABS16(r, DAMAGE_RESULT_REG_ADDR) = r->a;
            soe_carry(r, false);
            r->a = soe_adc16(r, r->a, ABSI16(r, 0x0076u, r->y));
            ABSI16(r, 0x0076u, r->y) = r->a;
            return;
        }
        SOE_AT(0xC10F);
        r->a = 0x03E7u;
        SOE_AT(0xC112);
        ABS16(r, DAMAGE_RESULT_REG_ADDR) = r->a;
        soe_carry(r, false);
        r->a = soe_adc16(r, r->a, ABSI16(r, 0x0076u, r->y));
        ABSI16(r, 0x0076u, r->y) = r->a;
        return;
    }
    SOE_AT(0xC0EB);
    r->a = ABSI16(r, 0x0012u, r->y) | 0x0080u;
    ABSI16(r, 0x0012u, r->y) = r->a;
    soe_nz16(r, r->a);
    SOE_AT(0xC11D);
    ABS16(r, DAMAGE_RESULT_REG_ADDR) = 0u;
}
