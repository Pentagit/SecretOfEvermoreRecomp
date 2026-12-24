/*
 * $8E:9CA1 shop_populate_sell_list, RTL, 16-bit A, 16-bit X and Y.
 * Shop Player Inventory Sell List Populator.
 *
 * Scans player satchel to populate the merchant "Sell" item list: - Iterates through 39 inventory slots starting at
 * `$7E:231D`. - Skips empty slots (`0x00`). - Lookups base cost in `$C4:5ABE,x` and calculates 50% resale value via `LSR
 * A`. - Populates display staging buffer `$0BA5,y` (capped at 16 displayed entries) and sets active count `$0BA1`. Full
 * clean C decompilation: `docs/disassembly/ui/shop-system.md`.
 *
 * Drafted from the asm by tools/c-to-rom/draft.mts; the description is the knowledge entry's (confirmed).
 */
#include "soe.h"
#include "soe_ram.h"

SOE_BIND(shop_populate_sell_list, 0x8E9CA1, RTL)
{
    bool kept;

    SOE_AT(0x9CA1);
    DP16(r, 0x42u) = 0x0027u;
    ABS16(r, RING_SHOP_COUNT_ADDR) = 0u;
    DP16(r, 0x12u) = 0u;
    r->a = 0x0027u;
    r->y = 0u;
    soe_nz16(r, r->y);
    for (;;) {
        SOE_AT_LOOP(0x9CAE, r);
        r->a = ABS16(r, RING_SHOP_COUNT_ADDR);
        soe_cmp16(r, r->a, 0x0010u);
        if (r->a == 0x0010u) {
            break;
        }
        SOE_AT(0x9CB6);
        r->x = DP16(r, 0x12u);
        SOE_LOAD(0x9CB6, r->x);
        r->a = RAM16(ARMOR_QTY_GRASS_VEST_ADDR + r->x) & 0x00FFu;
        if (r->a != 0) {
            SOE_AT(0x9CC1);
            DP16(r, 0x14u) = r->a;
            kept = ((r->x + 1u) & 0x8000u) != 0;
            r->x = (uint16_t)((r->x + 1u) << 1);
            SOE_LOAD(0x9CC6, r->x);
            r->a = ROM16(0xC45ABEu + r->x);
            ABSI16(r, RING_SHOP_ITEMS_ADDR, r->y) = r->a;
            ABS16(r, RING_SHOP_COUNT_ADDR)++;
            r->y += 2u;
            soe_carry(r, kept);
        }
        SOE_AT(0x9CD3);
        DP16(r, 0x12u)++;
        DP16(r, 0x42u)--;
        soe_nz16(r, DP16(r, 0x42u));
        if (DP16(r, 0x42u) == 0) {
            break;
        }
    }
    SOE_AT(0x9CD9);
    r->a = ABS16(r, RING_SHOP_CURSOR_ADDR);
    soe_cmp16(r, r->a, ABS16(r, RING_SHOP_COUNT_ADDR));
    if ((int16_t)(r->a - ABS16(r, RING_SHOP_COUNT_ADDR)) < 0) {
        SOE_AT(0x9CE4);
        return;
    }
    SOE_AT(0x9CE1);
    ABS16(r, RING_SHOP_CURSOR_ADDR) = 0u;
    SOE_AT(0x9CE4);
}
