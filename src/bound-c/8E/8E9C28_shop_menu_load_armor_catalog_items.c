/*
 * $8E:9C28 shop_menu_load_armor_catalog_items, RTL, 16-bit A, 16-bit X and Y.
 * Shop: fill the ring with the ingredients on sale.
 *
 * Fills the shop ring with the ingredients a shop sells: each byte of `SHOP_ITEM_STREAM_BUF` is an ingredient id,
 * `$C4:5B10` (ingredient → ring item) gives the ring item. The name (armour) is a misreading: armour goes through
 * `shop_load_catalog`.
 *
 * Drafted from the asm by tools/c-to-rom/draft.mts; the description is the knowledge entry's (confirmed).
 */
#include "soe.h"
#include "soe_ram.h"

SOE_BIND(shop_menu_load_armor_catalog_items, 0x8E9C28, RTL)
{
    bool kept;

    SOE_AT(0x9C28);
    DP16(r, 0x12u) = 0u;
    ABS16(r, RING_SHOP_COUNT_ADDR) = 0u;
    r->y = 0u;
    soe_nz16(r, r->y);
    for (;;) {
        SOE_AT_LOOP(0x9C30, r);
        r->a = ABSI16(r, SHOP_ITEM_STREAM_BUF_ADDR, r->y) & 0x00FFu;
        if ((r->a & 0x0080u) != 0) {
            break;
        }
        SOE_AT(0x9C3B);
        r->x = (uint16_t)(r->a << 1);
        kept = (r->a & 0x8000u) != 0;
        r->a = ROM16(0xC45B10u + r->x);
        r->x = DP16(r, 0x12u);
        ABSI16(r, RING_SHOP_ITEMS_ADDR, r->x) = r->a;
        r->x += 2u;
        DP16(r, 0x12u) = r->x;
        ABS16(r, RING_SHOP_COUNT_ADDR)++;
        r->y++;
        soe_nz16(r, ABS16(r, RING_SHOP_COUNT_ADDR));
        soe_carry(r, kept);
    }
    SOE_AT(0x9C50);
    r->a = ABS16(r, RING_SHOP_CURSOR_ADDR);
    soe_cmp16(r, r->a, ABS16(r, RING_SHOP_COUNT_ADDR));
    if ((int16_t)(r->a - ABS16(r, RING_SHOP_COUNT_ADDR)) < 0) {
        SOE_AT(0x9C5B);
        ABS16(r, MODE7_CAMERA_TARGET_OFFSET_X_ADDR) = 0xFFFBu;
        ABS16(r, MODE7_CAMERA_TARGET_OFFSET_Y_ADDR) = 0xFFFBu;
        r->a = 0xFFFBu;
        soe_nz16(r, r->a);
        return;
    }
    SOE_AT(0x9C58);
    ABS16(r, RING_SHOP_CURSOR_ADDR) = 0u;
    SOE_AT(0x9C5B);
    ABS16(r, MODE7_CAMERA_TARGET_OFFSET_X_ADDR) = 0xFFFBu;
    ABS16(r, MODE7_CAMERA_TARGET_OFFSET_Y_ADDR) = 0xFFFBu;
    r->a = 0xFFFBu;
    soe_nz16(r, r->a);
}
