/*
 * $91:CCAB alchemy_ring_take_off, RTL, 16-bit A, 16-bit X and Y.
 * Take a formula off the alchemy ring: shift the slots down, the first empty.
 *
 * Shifts ingredient slots down to remove an item. Copies `$0AD1,Y` into `$0AD2,Y` while decrementing Y down to 1; writes
 * `$FF` into the newly vacant top slot `$0AD2`.
 *
 * Drafted from the asm by tools/c-to-rom/draft.mts; the description is the knowledge entry's (confirmed).
 */
#include "soe.h"
#include "soe_ram.h"

SOE_BIND(alchemy_ring_take_off, 0x91CCAB, RTL)
{
    SOE_AT(0xCCAB);
    r->p |= SOE_M;
    soe_nz16(r, r->y);
    soe_carry(r, true);
    if (r->y == 0) {
        SOE_AT(0xCCBB);
        ABSI8(r, RING_EQUIPPED_ALCH_0_ADDR, r->y) = 0xFFu;
        soe_set_a8(r, 0xFFu);
        r->p &= (uint8_t)~SOE_M;
        soe_nz8(r, SOE_A8(r));
        return;
    }
    for (;;) {
        SOE_AT_LOOP(0xCCB2, r);
        soe_set_a8(r, ABSI8(r, CURRENCY_CREDITS_ADDR + 2u, r->y));
        ABSI8(r, RING_EQUIPPED_ALCH_0_ADDR, r->y) = SOE_A8(r);
        r->y--;
        soe_nz16(r, r->y);
        if (r->y == 0) {
            SOE_AT(0xCCBB);
            ABSI8(r, RING_EQUIPPED_ALCH_0_ADDR, r->y) = 0xFFu;
            soe_set_a8(r, 0xFFu);
            r->p &= (uint8_t)~SOE_M;
            soe_nz8(r, SOE_A8(r));
            return;
        }
    }
}
