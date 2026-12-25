/*
 * $8F:B4AB test_entity_pair_overlap, RTS, 16-bit A, 16-bit X and Y.
 * Test pair overlap using 2:1 isometric ellipse formula (|dx| < sum and 2*|dy| < sum).
 *
 * Core isometric body collision algorithm: - Sums radii of both entities: $r_1 + r_2$. - Tests vertical distance: $2
 * \cdot |dy| < (r_1 + r_2)$. - Tests horizontal distance: $|dx| < (r_1 + r_2)$. - Models an elliptical contact cylinder
 * with a $2:1$ aspect ratio matching SNES top-down projection.
 *
 * Drafted from the asm by tools/c-to-rom/draft.mts; the description is the knowledge entry's (confirmed).
 */
#include "soe.h"
#include "soe_ram.h"

SOE_ENTRY_DB(test_entity_pair_overlap, 0x8FB52C)

SOE_BIND(test_entity_pair_overlap, 0x8FB4AB, RTS)
{
    uint16_t stacked;
    uint16_t pulled;
    uint16_t pulled_2;

    SOE_AT(0xB4AB);
    r->x = ABSI16(r, 0x0060u, r->y);
    SOE_LOAD(0xB4AB, r->x);
    r->a = LONG16(0x8E000Du + r->x);
    soe_nz16(r, r->a);
    if (r->a == 0) {
        SOE_AT(0xB4FC);
        return;
    }
    SOE_AT(0xB4B4);
    DP16(r, 0x18u) = (uint16_t)(r->a + DP16(r, 0x16u));
    soe_carry(r, true);
    r->a = soe_sbc16(r, ABSI16(r, 0x001Cu, r->y), DP16(r, 0x48u));
    if (r->p & SOE_N) {
        SOE_AT(0xB4C1);
        r->a = (uint16_t)((r->a - 1u) ^ 0xFFFFu);
    }
    SOE_AT(0xB4C5);
    r->a = (uint16_t)(r->a << 1);
    soe_cmp16(r, r->a, DP16(r, 0x18u));
    if (r->a >= DP16(r, 0x18u)) {
        SOE_AT(0xB4FC);
        return;
    }
    SOE_AT(0xB4CA);
    soe_carry(r, true);
    r->a = soe_sbc16(r, ABSI16(r, 0x001Au, r->y), DP16(r, 0x46u));
    if (r->p & SOE_N) {
        SOE_AT(0xB4D2);
        r->a = (uint16_t)((r->a - 1u) ^ 0xFFFFu);
    }
    SOE_AT(0xB4D6);
    soe_cmp16(r, r->a, DP16(r, 0x18u));
    if (r->a >= DP16(r, 0x18u)) {
        SOE_AT(0xB4FC);
        return;
    }
    SOE_AT(0xB4DA);
    stacked = soe_stack16(0x8FB4DEu);
    soe_carry(r, true);
    r->a = soe_sbc16(r, ABSI16(r, 0x001Eu, r->y), stacked);
    if (r->p & SOE_N) {
        SOE_AT(0xB4E2);
        r->a = (uint16_t)((r->a - 1u) ^ 0xFFFFu);
    }
    SOE_AT(0xB4E6);
    soe_cmp16(r, r->a, 0x0230u);
    if (r->a >= 0x0230u) {
        SOE_AT(0xB4FC);
        return;
    }
    SOE_AT(0xB4EB);
    r->a = ABSI16(r, 0x0018u, r->y);
    if ((r->a & 0x0040u) == 0) {
        SOE_AT(0xB4F3);
        r->a ^= DP16(r, 0x44u);
        soe_nz16(r, r->a);
        if (r->a != 0) {
            SOE_AT(0xB4F7);
            soe_bit_imm(r, r->a, 0x0040u);
            if ((r->a & 0x0040u) == 0) {
                SOE_AT(0xB4FC);
                return;
            }
        }
    }
    SOE_AT(0xB4FD);
    r->x = DP16(r, 0x4Cu);
    SOE_LOAD(0xB4FD, r->x);
    soe_carry(r, true);
    r->a = soe_sbc16(r, ABSI16(r, 0x001Cu, r->y), ABSI16(r, 0x001Cu, r->x));
    if (r->p & SOE_N) {
        SOE_AT(0xB508);
        r->a = (uint16_t)((r->a - 1u) ^ 0xFFFFu);
    }
    SOE_AT(0xB50C);
    soe_cmp16(r, (uint16_t)(r->a << 1), DP16(r, 0x18u));
    if ((uint16_t)(r->a << 1) < DP16(r, 0x18u)) {
        SOE_AT(0xB511);
        soe_carry(r, true);
        r->a = soe_sbc16(r, ABSI16(r, 0x001Au, r->y), ABSI16(r, 0x001Au, r->x));
        if (r->p & SOE_N) {
            SOE_AT(0xB51A);
            r->a = (uint16_t)((r->a - 1u) ^ 0xFFFFu);
        }
        SOE_AT(0xB51E);
        soe_cmp16(r, r->a, DP16(r, 0x18u));
        if (r->a < DP16(r, 0x18u)) {
            SOE_AT(0xB522);
            return;
        }
    }
    SOE_AT(0xB523);
    pulled = soe_pull16(0x8FB523u);
    pulled_2 = soe_pull16(0x8FB524u);
    r->a = pulled_2;
    r->x = DP16(r, 0x4Cu);
    soe_nz16(r, r->x);
    soe_call_rts(0x8FB52Cu, r);   /* contact_damage_charging_body */
    soe_carry(r, false);
    soe_own_return(r);
}
