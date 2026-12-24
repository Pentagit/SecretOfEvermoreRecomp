/*
 * $8E:9BC1 shop_load_catalog, RTL, 16-bit A, 16-bit X and Y.
 * Shop: fill the ring with the armour on sale.
 *
 * Fills the shop ring with the armour a shop sells: each byte of `SHOP_ITEM_STREAM_BUF` indexes `$C4:5ABE` (armour →
 * ring item; word 0 is no armour). Prices are not in that table: each shop's script gives them (opcode `0x89`,
 * `SHOP_CATALOG_PRICES_BUF`). Previously believed: `$C4:5ABE` holds prices.
 *
 * Drafted from the asm by tools/c-to-rom/draft.mts; the description is the knowledge entry's (confirmed).
 */
#include "soe.h"
#include "soe_ram.h"

SOE_BIND(shop_load_catalog, 0x8E9BC1, RTL)
{
    SOE_AT(0x9BC1);
    DP16(r, 0x12u) = 0u;
    ABS16(r, RING_SHOP_COUNT_ADDR) = 0u;
    r->y = 0u;
    soe_nz16(r, r->y);
    for (;;) {
        SOE_AT_LOOP(0x9BC9, r);
        r->a = ABSI16(r, SHOP_ITEM_STREAM_BUF_ADDR, r->y) & 0x00FFu;
        if ((r->a & 0x0080u) != 0) {
            break;
        }
        SOE_AT(0x9BD4);
        r->a = ROM16(0xC45ABEu + r->a);
        r->x = DP16(r, 0x12u);
        ABSI16(r, RING_SHOP_ITEMS_ADDR, r->x) = r->a;
        r->x += 2u;
        DP16(r, 0x12u) = r->x;
        ABS16(r, RING_SHOP_COUNT_ADDR)++;
        r->y++;
        soe_nz16(r, ABS16(r, RING_SHOP_COUNT_ADDR));
    }
    SOE_AT(0x9BE8);
    r->a = ABS16(r, RING_SHOP_CURSOR_ADDR);
    soe_cmp16(r, r->a, ABS16(r, RING_SHOP_COUNT_ADDR));
    if ((int16_t)(r->a - ABS16(r, RING_SHOP_COUNT_ADDR)) < 0) {
        SOE_AT(0x9BF3);
        return;
    }
    SOE_AT(0x9BF0);
    ABS16(r, RING_SHOP_CURSOR_ADDR) = 0u;
    SOE_AT(0x9BF3);
}
