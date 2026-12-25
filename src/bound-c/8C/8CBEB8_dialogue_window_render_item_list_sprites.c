/*
 * $8C:BEB8 dialogue_window_render_item_list_sprites, RTL, 16-bit A, 16-bit X and Y.
 * Render item list sprite icons in shop/dialogue sub-window.
 *
 * Renders item list sprite icons into shop and dialogue sub-windows. Iterates across 12 items in inventory buffer
 * `$7E:2517,X`. Looks up 24-bit sprite pointer from `$C4:5A4E`, draws icon at horizontal position `X = $30` via
 * `direct_sprite_draw_oam` (`$80:9033`), and advances vertical position by 12 pixels per entry.
 *
 * Drafted from the asm by tools/c-to-rom/draft.mts; the description is the knowledge entry's (confirmed).
 */
#include "soe.h"
#include "soe_ram.h"

SOE_ENTRY_DB(dialogue_window_render_item_list_sprites, 0x809033)

SOE_BIND(dialogue_window_render_item_list_sprites, 0x8CBEB8, RTL)
{
    uint16_t saved_x;

    SOE_AT(0xBEB8);
    DP16(r, 0x02u) = 0x0030u;
    DP16(r, 0x04u) = 0x0030u;
    DP16(r, 0x06u) = 0x0030u;
    saved_x = 0u;
    r->a = 0x0030u;
    r->x = 0u;
    soe_nz16(r, r->x);
    for (;;) {
        SOE_AT_LOOP(0xBECB, r);
        if (RAM16(SRAM_CHEST_FLAGS_0_ADDR + r->x) != 0) {
            SOE_AT(0xBED1);
            DP16(r, 0x12u) = r->x;
            soe_carry(r, false);
            r->a = soe_adc16(r, r->x >> 1, DP16(r, 0x12u));
            r->x = r->a;
            SOE_LOAD(0xBED8, r->x);
            DP16(r, 0x26u) = ROM16(0xC45A4Eu + r->x);
            r->a = ROM16(0xC45A4Fu + r->x);
            DP16(r, 0x27u) = r->a;
            soe_nz16(r, r->a);
            soe_call_rtl(0x809033u, r);   /* direct_sprite_draw_oam */
            soe_carry(r, false);
            r->a = soe_adc16(r, DP16(r, 0x04u), 0x000Cu);
            DP16(r, 0x04u) = r->a;
        }
        SOE_AT(0xBEF1);
        r->a = saved_x;
        soe_cmp16(r, saved_x, 0x0018u);
        if (saved_x == 0x0018u) {
            SOE_AT(0xBEFF);
            r->x = saved_x;
            soe_nz16(r, r->x);
            return;
        }
        SOE_AT(0xBEF8);
        r->a += 2u;
        saved_x = r->a;
        SOE_PUSH(0xBEFA, saved_x);
        r->x = r->a;
        SOE_LOAD(0xBEFC, r->x);
        soe_nz16(r, r->x);
    }
}
