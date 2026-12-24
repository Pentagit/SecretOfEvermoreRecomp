/*
 * $8E:9BF4 shop_menu_load_item_catalog_items, RTL, 16-bit A, 16-bit X and Y.
 * Load consumable item catalog into shop inventory buffer.
 *
 * Loads consumable item catalog in shop menu. Scans shop item IDs in `$0B95,Y`, maps them through consumable table
 * `$C4:5AAE,X` into buffer `$0BA5,X`, and updates catalog count in `$0BA1`.
 *
 * Drafted from the asm by tools/c-to-rom/draft.mts; the description is the knowledge entry's (confirmed).
 */
#include "soe.h"
#include "soe_ram.h"

SOE_BIND(shop_menu_load_item_catalog_items, 0x8E9BF4, RTL)
{
    bool kept;

    SOE_AT(0x9BF4);
    DP16(r, 0x12u) = 0u;
    ABS16(r, RING_SHOP_COUNT_ADDR) = 0u;
    r->y = 0u;
    soe_nz16(r, r->y);
    for (;;) {
        SOE_AT_LOOP(0x9BFC, r);
        r->a = ABSI16(r, SHOP_ITEM_STREAM_BUF_ADDR, r->y) & 0x00FFu;
        if ((r->a & 0x0080u) != 0) {
            break;
        }
        SOE_AT(0x9C07);
        r->x = (uint16_t)(r->a << 1);
        kept = (r->a & 0x8000u) != 0;
        r->a = ROM16(0xC45AAEu + r->x);
        r->x = DP16(r, 0x12u);
        ABSI16(r, RING_SHOP_ITEMS_ADDR, r->x) = r->a;
        r->x += 2u;
        DP16(r, 0x12u) = r->x;
        ABS16(r, RING_SHOP_COUNT_ADDR)++;
        r->y++;
        soe_nz16(r, ABS16(r, RING_SHOP_COUNT_ADDR));
        soe_carry(r, kept);
    }
    SOE_AT(0x9C1C);
    r->a = ABS16(r, RING_SHOP_CURSOR_ADDR);
    soe_cmp16(r, r->a, ABS16(r, RING_SHOP_COUNT_ADDR));
    if ((int16_t)(r->a - ABS16(r, RING_SHOP_COUNT_ADDR)) < 0) {
        SOE_AT(0x9C27);
        return;
    }
    SOE_AT(0x9C24);
    ABS16(r, RING_SHOP_CURSOR_ADDR) = 0u;
    SOE_AT(0x9C27);
}
