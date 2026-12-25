/*
 * $8E:9B6F ring_items_build, RTL, 16-bit A, 16-bit X and Y.
 * Build the items ring.
 *
 * Fills `RING_BOY_ITEMS`: the Pouch when there is anything in it, then each consumable held, through the consumable →
 * ring item table `$C4:5AAE`.
 *
 * Drafted from the asm by tools/c-to-rom/draft.mts; the description is the knowledge entry's (confirmed).
 */
#include "soe.h"
#include "soe_ram.h"

SOE_ENTRY_DB(ring_items_build, 0x8CC3F8, 0x8CC41B)

SOE_BIND(ring_items_build, 0x8E9B6F, RTL)
{
    uint16_t before;

    SOE_AT(0x9B6F);
    DP16(r, 0x42u) = 8u;
    ABS16(r, RING_BOY_ITEMS_COUNT_ADDR) = 0u;
    r->a = 4u;
    r->y = 4u;
    soe_nz16(r, r->y);
    soe_call_rtl(0x8CC3F8u, r);   /* count_quest_progress_flags */
    if (r->p & SOE_Z) {
        SOE_AT(0x9B81);
        soe_call_rtl(0x8CC41Bu, r);   /* sum_collected_chest_flags_tally */
        if (r->p & SOE_Z) {
            goto at_9B92;
        }
    }
    SOE_AT(0x9B87);
    ABS16(r, RING_BOY_ITEMS_ITEMS_ADDR) = 0x009Eu;
    ABS16(r, RING_BOY_ITEMS_COUNT_ADDR)++;
    r->a = 0x009Eu;
    r->y += 2u;
    soe_nz16(r, r->y);
at_9B92:
    SOE_AT(0x9B92);
    DP16(r, 0x12u) = 0u;
    do {
        SOE_AT_LOOP(0x9B94, r);
        r->x = DP16(r, 0x12u);
        SOE_LOAD(0x9B94, r->x);
        r->a = RAM16(ITEM_QTY_PETALS_ADDR + r->x) & 0x00FFu;
        if (r->a != 0) {
            SOE_AT(0x9B9F);
            r->a = DP16(r, 0x12u);
            before = r->a;
            r->x = (uint16_t)(before << 1);
            SOE_LOAD(0x9BA2, r->x);
            r->a = ROM16(0xC45AAEu + r->x);
            ABSI16(r, RING_BOY_ITEMS_COUNT_ADDR, r->y) = r->a;
            ABS16(r, RING_BOY_ITEMS_COUNT_ADDR)++;
            r->y += 2u;
            soe_carry(r, (before & 0x8000u) != 0);
        }
        SOE_AT(0x9BAF);
        DP16(r, 0x12u)++;
        DP16(r, 0x42u)--;
        soe_nz16(r, DP16(r, 0x42u));
    } while (DP16(r, 0x42u) != 0);
    SOE_AT(0x9BB5);
    r->a = ABS16(r, RING_BOY_ITEMS_CURSOR_ADDR);
    soe_cmp16(r, r->a, ABS16(r, RING_BOY_ITEMS_COUNT_ADDR));
    if ((int16_t)(r->a - ABS16(r, RING_BOY_ITEMS_COUNT_ADDR)) < 0) {
        SOE_AT(0x9BC0);
        return;
    }
    SOE_AT(0x9BBD);
    ABS16(r, RING_BOY_ITEMS_CURSOR_ADDR) = 0u;
    SOE_AT(0x9BC0);
}
