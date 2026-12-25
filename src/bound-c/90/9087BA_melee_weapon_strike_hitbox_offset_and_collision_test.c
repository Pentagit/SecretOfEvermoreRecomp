/*
 * $90:87BA — melee_weapon_strike_hitbox_offset_and_collision_test (RTS)
 */

#include "soe.h"

void strike_hit_test_melee_bind(soe_regs r);   /* $8F:B5E6 */

SOE_ENTRY_DB(sub_9087DF, 0x8FB5E6)

/* The body is a draft (tools/c-to-rom/draft.mts --replace): the hand-written one was off where the recordings do not go
 * (the recomp's bind check: registers, flags or clocks). */
SOE_BIND(sub_9087DF, 0x9087DF, RTS)
{
    SOE_AT(0x87DF);
    soe_carry(r, false);
    r->a = soe_adc16(r, r->a, ABSI16(r, 0x001Au, r->y));
    DP16(r, 0x46u) = r->a;
    DP16(r, 0x44u) = ABSI16(r, 0x0018u, r->y);
    DP16(r, 0x4Au) = ABSI16(r, 0x001Eu, r->y);
    r->y = DP16(r, 0x5Du);
    DP16(r, 0x5Du) = 0u;
    r->y += 2u;
    DP16(r, 0x3Eu) = LONG16(SOE_DPPTR(r, 0x5Du) + r->y) & 0x00FFu;
    r->y++;
    r->a = LONG16(SOE_DPPTR(r, 0x5Du) + r->y) & 0x00FFu;
    DP16(r, 0x40u) = r->a;
    r->y++;
    SOE_AT(0x8805);
    DP16(r, 0x5Du) = r->y;
    soe_nz16(r, r->y);
    strike_hit_test_melee_bind(soe_pass(r));
    r->y = DP16(r, 0x4Cu);
    soe_nz16(r, r->y);
    r->p |= SOE_M;
}

SOE_ENTRY_DB(melee_weapon_strike_hitbox_offset_and_collision_test, 0x9087DF)

/* The body is a draft (tools/c-to-rom/draft.mts --replace): the hand-written one was off where the recordings do not go
 * (the recomp's bind check: registers, flags or clocks). */
SOE_BIND(melee_weapon_strike_hitbox_offset_and_collision_test, 0x9087BA, RTS)
{
    uint8_t kept;

    SOE_AT(0x87BA);
    r->a = LONG16(SOE_DPPTR(r, 0x5Du));
    DP16(r, 0x46u) = r->a;
    kept = (uint8_t)(r->a >> 8);
    r->a = (uint16_t)(r->a << 8 | r->a >> 8);
    soe_carry(r, false);
    if ((int8_t)kept < 0) {
        SOE_AT(0x87C8);
        r->a |= 0xFF00u;
    } else {
        SOE_AT(0x87C3);
        r->a &= 0x00FFu;
    }
    SOE_AT(0x87CB);
    r->a = soe_adc16(r, r->a, ABSI16(r, 0x001Cu, r->y));
    DP16(r, 0x48u) = r->a;
    r->a = DP16(r, 0x46u);
    if ((r->a & 0x0080u) != 0) {
        SOE_AT(0x87DC);
        r->a |= 0xFF00u;
        soe_nz16(r, r->a);
        r->p &= (uint8_t)~SOE_M;
        sub_9087DF_bind(soe_pass(r));
        return;
    }
    SOE_AT(0x87D7);
    r->a &= 0x00FFu;
    soe_nz16(r, r->a);
    r->p &= (uint8_t)~SOE_M;
    sub_9087DF_bind(soe_pass(r));
}
