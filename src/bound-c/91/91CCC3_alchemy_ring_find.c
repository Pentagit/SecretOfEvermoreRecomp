/*
 * $91:CCC3 alchemy_ring_find, RTL, 16-bit A, 16-bit X and Y.
 * Is formula X on the alchemy ring? Carry clear and Y its slot.
 *
 * Searches the 9 active alchemy formula ingredient slots `$0AD2..$0ADA` (Y=8 down to 0) for ingredient ID in X. Returns
 * with carry clear and slot index in Y if found; returns carry set if ingredient is absent.
 *
 * Drafted from the asm by tools/c-to-rom/draft.mts; the description is the knowledge entry's (confirmed).
 */
#include "soe.h"
#include "soe_ram.h"

SOE_BIND(alchemy_ring_find, 0x91CCC3, RTL)
{
    SOE_AT(0xCCC3);
    r->a = r->x;
    r->p |= SOE_M;
    r->y = 8u;
    soe_nz16(r, r->a);
    for (;;) {
        SOE_AT_LOOP(0xCCC9, r);
        soe_cmp8(r, SOE_A8(r), ABSI8(r, RING_EQUIPPED_ALCH_0_ADDR, r->y));
        if (SOE_A8(r) == ABSI8(r, RING_EQUIPPED_ALCH_0_ADDR, r->y)) {
            SOE_AT(0xCCD5);
            r->p &= (uint8_t)~SOE_M;
            soe_carry(r, false);
            return;
        }
        SOE_AT(0xCCCE);
        r->y--;
        soe_nz16(r, r->y);
        if ((int16_t)r->y < 0) {
            break;
        }
    }
    SOE_AT(0xCCD1);
    r->p &= (uint8_t)~SOE_M;
    soe_carry(r, true);
}
