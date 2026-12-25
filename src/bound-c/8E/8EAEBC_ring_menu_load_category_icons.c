/*
 * $8E:AEBC ring_menu_load_category_icons, RTL, 16-bit A, 16-bit X and Y.
 * Stream ring menu item icons and assign palettes to display slots.
 *
 * Iterates through all item IDs in the active ring menu category descriptor (`DP $95`): 1. Resolves item descriptor
 * pointer from `$8E:8000,x`. 2. Reads palette ID from descriptor `+0x04` and dynamically allocates a CGRAM slot via
 * `$90:CEED`. 3. Stores allocated palette index into ring display entry `+$0C` (`$7E:06A3 + index * 16`). 4. Reads icon
 * graphics index from descriptor `+0x02` and streams 16x16 icon graphics tiles to VRAM via `$90:80CE`. 5. Advances
 * display slot by 16 bytes until all category items are loaded. 6. Sets `$7E:0BF9 = 0xFFFF` indicating ring menu icon
 * cache is valid.
 *
 * Drafted from the asm by tools/c-to-rom/draft.mts; the description is the knowledge entry's (confirmed).
 */
#include "soe.h"
#include "soe_ram.h"

SOE_ENTRY_DB(ring_menu_load_category_icons, 0x9080CE)

SOE_BIND(ring_menu_load_category_icons, 0x8EAEBC, RTL)
{
    uint16_t saved_x;
    uint16_t saved_y;
    uint16_t saved_a;
    uint16_t saved_y_2;

    SOE_AT(0xAEBC);
    r->x = DP16(r, 0x95u);
    SOE_LOAD(0xAEBC, r->x);
    r->a = ABSI16(r, DIRECT_PAGE_BLOCK_ADDR, r->x);
    DP16(r, 0x32u) = r->a;
    r->y = 0x06A3u;
    soe_nz16(r, r->y);
    do {
        SOE_AT_LOOP(0xAEC6, r);
        saved_x = (uint16_t)(r->x + 2u);
        SOE_PUSH(0xAECB, saved_x);
        saved_y = r->y;
        SOE_PUSH(0xAECC, saved_y);
        r->x = ABSI16(r, 0x0004u, r->x);
        SOE_LOAD(0xAECD, r->x);
        r->a = ROM16(0x8E8000u + r->x);
        saved_a = r->a;
        SOE_PUSH(0xAED2, saved_a);
        r->x = r->a;
        SOE_AT(0xAED3);
        SOE_LOAD(0xAED3, r->x);
        r->a = LONG16(0x8E0004u + r->x);
        soe_nz16(r, r->a);
        soe_call_rtl(0x90CEEDu, r);   /* sprite_vram_3slot_cache_alloc */
        ABSI16(r, 0x000Cu, saved_y) = r->a;
        r->a = LONG16(0x8E0002u + saved_a);
        saved_y_2 = saved_y;
        SOE_PUSH(0xAEE6, saved_y_2);
        r->x = r->a;
        r->y = saved_y;
        soe_nz16(r, r->x);
        soe_call_rtl(0x9080CEu, r);   /* anim_vm_tick */
        soe_carry(r, false);
        r->a = soe_adc16(r, saved_y_2, 0x0010u);
        DP16(r, 0x32u)--;
        r->x = saved_x;
        r->y = r->a;
        soe_nz16(r, DP16(r, 0x32u));
    } while (DP16(r, 0x32u) != 0);
    SOE_AT(0xAEF6);
    ABS16(r, RING_MENU_CURSOR_SECTOR_ADDR) = 0xFFFFu;
    r->a = 0xFFFFu;
    soe_nz16(r, r->a);
}
