/*
 * $8D:BDE6 ring_menu_render_ingredient_icons, RTS, 16-bit A, 16-bit X and Y.
 * Render alchemy ring menu ingredient icons to OAM.
 *
 * Draws active alchemy ingredient icons onto the formula ring menu. Scans slots `$0AD2..$0ADA`; for each assigned
 * ingredient (bit 7 clear), looks up screen coordinates from table `$8D:BE30,X`, initializes sprite record via
 * `func_9080D2`, and renders glyphs to OAM via `func_9081BD`.
 *
 * Drafted from the asm by tools/c-to-rom/draft.mts; the description is the knowledge entry's (confirmed).
 */
#include "soe.h"
#include "soe_ram.h"

SOE_ENTRY_DB(ring_menu_render_ingredient_icons, 0x9080D2, 0x9081BD)

SOE_BIND(ring_menu_render_ingredient_icons, 0x8DBDE6, RTS)
{
    uint16_t saved_y;
    uint16_t saved_y_2;

    SOE_AT(0xBDE6);
    DP16(r, 0x02u) = 0x06A3u;
    DP16(r, 0x42u) = 0u;
    r->a = 0x06A3u;
    r->y = 8u;
    soe_nz16(r, r->a);
    do {
        SOE_AT_LOOP(0xBDF0, r);
        r->a = ABSI16(r, RING_EQUIPPED_ALCH_0_ADDR, r->y) & 0x00FFu;
        if ((r->a & 0x0080u) == 0) {
            SOE_AT(0xBDFB);
            saved_y = r->y;
            SOE_PUSH(0xBDFB, saved_y);
            DP16(r, 0x06u) = 0x0030u;
            r->y = DP16(r, 0x02u);
            saved_y_2 = r->y;
            SOE_PUSH(0xBE03, saved_y_2);
            r->x = DP16(r, 0x42u);
            SOE_LOAD(0xBE04, r->x);
            DP16(r, 0x02u) = ROM16(0x8DBE30u + r->x) & 0x00FFu;
            r->a = ROM16(0x8DBE31u + r->x) & 0x00FFu;
            DP16(r, 0x04u) = r->a;
            r->x += 2u;
            DP16(r, 0x42u) = r->x;
            soe_nz16(r, r->x);
            soe_call_rtl(0x9080D2u, r);   /* entity_anim_frame_advance_step */
            soe_call_rtl(0x9081BDu, r);   /* anim_record_draw_sprite_to_oam */
            soe_carry(r, false);
            r->a = soe_adc16(r, saved_y_2, 0x0010u);
            DP16(r, 0x02u) = r->a;
            r->y = saved_y;
        }
        SOE_AT(0xBE2C);
        r->y--;
        soe_nz16(r, r->y);
    } while ((int16_t)r->y >= 0);
    SOE_AT(0xBE2F);
}
