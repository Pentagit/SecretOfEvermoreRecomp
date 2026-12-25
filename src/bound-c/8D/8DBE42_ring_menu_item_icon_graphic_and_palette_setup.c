/*
 * $8D:BE42 ring_menu_item_icon_graphic_and_palette_setup, RTS, 16-bit A, 16-bit X and Y.
 * Loads 16x16 icon graphics and color palettes for ring menu items from ROM master tables.
 *
 * Low confidence — Loads 16x16 icon graphics and color palettes for ring menu items from ROM master tables.
 *
 * Drafted from the asm by tools/c-to-rom/draft.mts; the description is the knowledge entry's (guess).
 */
#include "soe.h"
#include "soe_ram.h"

SOE_ENTRY_DB(ring_menu_item_icon_graphic_and_palette_setup, 0x809033)

SOE_BIND(ring_menu_item_icon_graphic_and_palette_setup, 0x8DBE42, RTS)
{
    uint16_t saved_x;
    uint16_t saved_x_2;

    SOE_AT(0xBE42);
    r->x = ABS16(r, ALCHEMY_MENU_PAGE_INDEX_ADDR);
    SOE_LOAD(0xBE42, r->x);
    saved_x = r->x;
    SOE_PUSH(0xBE45, saved_x);
    r->a = ABSI16(r, ALCHEMY_MENU_SPELL_IDS_BUF_ADDR, r->x);
    r->x = r->a;
    r->y = 9u;
    soe_nz16(r, r->y);
    for (;;) {
        SOE_AT_LOOP(0xBE4D, r);
        r->x = (uint16_t)(r->x << 1);
        SOE_LOAD(0xBE4F, r->x);
        r->a = ROM16(0xC4601Fu + r->x) & 0x00FFu;
        DP16(r, 0x12u) = r->a;
        soe_carry(r, false);
        r->a = soe_adc16(r, (uint16_t)(r->a << 1), DP16(r, 0x12u));
        r->x = r->a;
        SOE_LOAD(0xBE5D, r->x);
        DP16(r, 0x26u) = ROM16(0xC45CC7u + r->x);
        DP16(r, 0x27u) = ROM16(0xC45CC8u + r->x);
        DP16(r, 0x02u) = 0x0088u;
        DP16(r, 0x04u) = ROM16(0x8DBEC8u + r->y) & 0x00FFu;
        saved_x_2 = r->y;
        SOE_PUSH(0xBE79, saved_x_2);
        DP16(r, 0x06u) = 0x0036u;
        r->a = 0x0036u;
        r->x = r->y;
        soe_nz16(r, r->a);
        soe_call_rtl(0x809033u, r);   /* direct_sprite_draw_oam */
        r->x = saved_x;
        SOE_LOAD(0xBE85, r->x);
        r->x = (uint16_t)(ABSI16(r, ALCHEMY_MENU_SPELL_IDS_BUF_ADDR, r->x) << 1);
        SOE_LOAD(0xBE8A, r->x);
        r->a = ROM16(0xC46020u + r->x) & 0x00FFu;
        DP16(r, 0x12u) = r->a;
        soe_carry(r, false);
        r->a = soe_adc16(r, (uint16_t)(r->a << 1), DP16(r, 0x12u));
        r->x = r->a;
        SOE_LOAD(0xBE98, r->x);
        DP16(r, 0x26u) = ROM16(0xC45CC7u + r->x);
        DP16(r, 0x27u) = ROM16(0xC45CC8u + r->x);
        DP16(r, 0x02u) = 0x00A8u;
        DP16(r, 0x06u) = 0x0036u;
        r->a = 0x0036u;
        soe_nz16(r, r->a);
        soe_call_rtl(0x809033u, r);   /* direct_sprite_draw_oam */
        r->a = (uint16_t)(saved_x + 2u);
        saved_x = r->a;
        SOE_PUSH(0xBEB7, saved_x);
        r->x = r->a;
        SOE_LOAD(0xBEB9, r->x);
        r->a = ABSI16(r, ALCHEMY_MENU_SPELL_IDS_BUF_ADDR, r->x);
        r->y = saved_x_2;
        if ((int16_t)r->a < 0) {
            SOE_AT(0xBEC6);
            r->a = saved_x;
            soe_nz16(r, r->a);
            return;
        }
        SOE_AT(0xBEC0);
        r->x = r->a;
        r->y--;
        soe_nz16(r, r->y);
        if ((int16_t)r->y < 0) {
            SOE_AT(0xBEC6);
            r->a = saved_x;
            soe_nz16(r, r->a);
            return;
        }
        SOE_AT(0xBEC4);
        if (!(r->p & SOE_C)) {
            SOE_AT(0xBEC6);
            r->a = saved_x;
            soe_nz16(r, r->a);
            return;
        }
    }
}
