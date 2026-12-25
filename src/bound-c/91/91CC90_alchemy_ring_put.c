/*
 * $91:CC90 alchemy_ring_put, RTL, 16-bit A, 16-bit X and Y.
 * Put a formula on the alchemy ring's first empty slot.
 *
 * Searches the 9 alchemy ingredient slots `$0AD2..$0ADA` for the first empty slot (marked with bit 7 set / `$FF`).
 * Stores new ingredient ID into `$0AD2,X` and returns with carry clear; returns carry set if all slots are full.
 *
 * Drafted from the asm by tools/c-to-rom/draft.mts; the description is the knowledge entry's (confirmed).
 */
#include "soe.h"
#include "soe_ram.h"

SOE_BIND(alchemy_ring_put, 0x91CC90, RTL)
{
    SOE_AT(0xCC90);
    DP16(r, 0x12u) = r->x;
    r->p |= SOE_M;
    r->x = 8u;
    soe_nz16(r, r->x);
    for (;;) {
        SOE_AT_LOOP(0xCC97, r);
        soe_set_a8(r, ABSI8(r, RING_EQUIPPED_ALCH_0_ADDR, r->x));
        if ((int8_t)SOE_A8(r) < 0) {
            goto at_CCA3;
        }
        SOE_AT(0xCC9C);
        r->x--;
        soe_nz16(r, r->x);
        if ((int16_t)r->x < 0) {
            break;
        }
    }
    SOE_AT(0xCC9F);
    r->p &= (uint8_t)~SOE_M;
    soe_carry(r, true);
    return;
at_CCA3:
    SOE_AT(0xCCA3);
    soe_set_a8(r, DP8(r, 0x12u));
    ABSI8(r, RING_EQUIPPED_ALCH_0_ADDR, r->x) = SOE_A8(r);
    r->p &= (uint8_t)~SOE_M;
    soe_nz8(r, SOE_A8(r));
    soe_carry(r, false);
}
