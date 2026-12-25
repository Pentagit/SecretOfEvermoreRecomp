/*
 * $8C:888F render_damage_popup_sprites_to_oam, RTL, 16-bit A, 16-bit X and Y.
 * Render combat damage / recovery popup sprites to OAM.
 *
 * Iterates active damage and healing number popups registered in circular buffer `$0B71`. Translates world coordinates
 * to screen space by subtracting camera position (`<$59`, `<$5B`), adjusts vertical offset by 24 pixels (`#$18`), and
 * pushes number glyphs into Low OAM via `func_9081BD`.
 *
 * Drafted from the asm by tools/c-to-rom/draft.mts; the description is the knowledge entry's (confirmed).
 */
#include "soe.h"
#include "soe_ram.h"

SOE_ENTRY_DB(render_damage_popup_sprites_to_oam, 0x9080D2, 0x9081BD)

SOE_BIND(render_damage_popup_sprites_to_oam, 0x8C888F, RTL)
{
    uint16_t saved_x;

    SOE_AT(0x888F);
    r->y = 0x087Au;
    soe_nz16(r, r->y);
    soe_call_rtl(0x9080D2u, r);   /* entity_anim_frame_advance_step */
    r->x = ABS16(r, TARGET_SELECTION_ACTOR_LIST_PTR_ADDR);
    soe_nz16(r, r->x);
    for (;;) {
        SOE_AT_LOOP(0x88C6, r);
        r->y = ABSI16(r, DIRECT_PAGE_BLOCK_ADDR, r->x);
        soe_nz16(r, r->y);
        if (r->y == 0) {
            SOE_AT(0x88CB);
            return;
        }
        SOE_AT(0x889B);
        saved_x = r->x;
        SOE_PUSH(0x889B, saved_x);
        DP16(r, 0x02u) = (uint16_t)(ABSI16(r, 0x001Au, r->y) - DP16(r, 0x59u) + ABSI16(r, 0x0042u, r->y));
        soe_carry(r, true);
        r->a = soe_sbc16(r, ABSI16(r, 0x001Cu, r->y), DP16(r, 0x5Bu));
        r->a = (uint16_t)(r->a - 0x0019u + (r->p & SOE_C));
        soe_carry(r, false);
        r->a = soe_adc16(r, r->a, ABSI16(r, 0x0044u, r->y));
        DP16(r, 0x04u) = r->a;
        DP16(r, 0x06u) = 0x0036u;
        r->a = 0x0036u;
        r->x = 0x087Au;
        soe_nz16(r, r->x);
        soe_call_rtl(0x9081BDu, r);   /* anim_record_draw_sprite_to_oam */
        r->x = (uint16_t)(saved_x + 2u);
        soe_nz16(r, r->x);
    }
}
