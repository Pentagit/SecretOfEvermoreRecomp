/*
 * $8E:9C68 shop_ingredient_catalog_populator, RTL, 16-bit A, 16-bit X and Y.
 * Shop: fill the ring with the consumables held (to sell).
 *
 * Fills the shop ring with every consumable held (counts `$2315 + id`, ring items `$C4:5AAE`), what a shop's sell page
 * offers. The name (ingredients) is a misreading: `$2315` holds the consumables.
 *
 * Drafted from the asm by tools/c-to-rom/draft.mts; the description is the knowledge entry's (confirmed).
 */
#include "soe.h"
#include "soe_ram.h"

SOE_BIND(shop_ingredient_catalog_populator, 0x8E9C68, RTL)
{
    bool kept;

    SOE_AT(0x9C68);
    DP16(r, 0x42u) = 8u;
    ABS16(r, RING_SHOP_COUNT_ADDR) = 0u;
    DP16(r, 0x12u) = 0u;
    r->a = 8u;
    r->y = 0u;
    soe_nz16(r, r->y);
    do {
        SOE_AT_LOOP(0x9C75, r);
        r->x = DP16(r, 0x12u);
        SOE_LOAD(0x9C75, r->x);
        r->a = RAM16(ITEM_QTY_PETALS_ADDR + r->x) & 0x00FFu;
        if (r->a != 0) {
            SOE_AT(0x9C80);
            kept = (r->x & 0x8000u) != 0;
            r->x = (uint16_t)(r->x << 1);
            SOE_LOAD(0x9C82, r->x);
            r->a = ROM16(0xC45AAEu + r->x);
            ABSI16(r, RING_SHOP_ITEMS_ADDR, r->y) = r->a;
            ABS16(r, RING_SHOP_COUNT_ADDR)++;
            r->y += 2u;
            soe_carry(r, kept);
        }
        SOE_AT(0x9C8F);
        DP16(r, 0x12u)++;
        DP16(r, 0x42u)--;
        soe_nz16(r, DP16(r, 0x42u));
    } while (DP16(r, 0x42u) != 0);
    SOE_AT(0x9C95);
    r->a = ABS16(r, RING_SHOP_CURSOR_ADDR);
    soe_cmp16(r, r->a, ABS16(r, RING_SHOP_COUNT_ADDR));
    if ((int16_t)(r->a - ABS16(r, RING_SHOP_COUNT_ADDR)) < 0) {
        SOE_AT(0x9CA0);
        return;
    }
    SOE_AT(0x9C9D);
    ABS16(r, RING_SHOP_CURSOR_ADDR) = 0u;
    SOE_AT(0x9CA0);
}
