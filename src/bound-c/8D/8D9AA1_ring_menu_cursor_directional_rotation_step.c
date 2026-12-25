/*
 * $8D:9AA1 ring_menu_cursor_directional_rotation_step, RTS, 16-bit A, 16-bit X and Y.
 * Steps ring menu circular selection cursor angle upon joypad D-pad input, playing navigation audio.
 *
 * Low confidence — Steps ring menu circular selection cursor angle upon joypad D-pad input, playing navigation audio.
 *
 * Drafted from the asm by tools/c-to-rom/draft.mts; the description is the knowledge entry's (guess).
 */
#include "soe.h"
#include "soe_ram.h"

SOE_ENTRY_DB(ring_menu_cursor_directional_rotation_step, 0x9080D2, 0x9081BD)

SOE_BIND(ring_menu_cursor_directional_rotation_step, 0x8D9AA1, RTS)
{
    SOE_AT(0x9AA1);
    r->p = (uint8_t)((r->p & ~SOE_V) | ((ABS16(r, RING_MENU_AVAILABLE_CATEGORIES_MASK_ADDR) & 0x4000u) != 0 ? SOE_V : 0));
    if ((1u & ABS16(r, RING_MENU_AVAILABLE_CATEGORIES_MASK_ADDR)) != 0) {
        SOE_AT(0x9AA9);
        DP16(r, 0x02u) = 0x0014u;
        DP16(r, 0x04u) = 0x0030u;
        DP16(r, 0x06u) = 0x0030u;
        r->a = 0x0030u;
        r->y = 0x06B3u;
        soe_nz16(r, r->y);
        soe_call_rtl(0x9080D2u, r);   /* entity_anim_frame_advance_step */
        soe_call_rtl(0x9081BDu, r);   /* anim_record_draw_sprite_to_oam */
    }
    SOE_AT(0x9AC3);
    r->p = (uint8_t)((r->p & ~SOE_V) | ((ABS16(r, RING_MENU_AVAILABLE_CATEGORIES_MASK_ADDR) & 0x4000u) != 0 ? SOE_V : 0));
    if ((2u & ABS16(r, RING_MENU_AVAILABLE_CATEGORIES_MASK_ADDR)) != 0) {
        SOE_AT(0x9ACB);
        DP16(r, 0x02u) = 0x0014u;
        DP16(r, 0x04u) = 0x0050u;
        DP16(r, 0x06u) = 0x0030u;
        r->a = 0x0030u;
        r->y = 0x06C3u;
        soe_nz16(r, r->y);
        soe_call_rtl(0x9080D2u, r);   /* entity_anim_frame_advance_step */
        soe_call_rtl(0x9081BDu, r);   /* anim_record_draw_sprite_to_oam */
    }
    SOE_AT(0x9AE5);
    r->p = (uint8_t)((r->p & ~SOE_V) | ((ABS16(r, RING_MENU_AVAILABLE_CATEGORIES_MASK_ADDR) & 0x4000u) != 0 ? SOE_V : 0));
    if ((4u & ABS16(r, RING_MENU_AVAILABLE_CATEGORIES_MASK_ADDR)) != 0) {
        SOE_AT(0x9AED);
        DP16(r, 0x02u) = 0x0014u;
        DP16(r, 0x04u) = 0x0070u;
        DP16(r, 0x06u) = 0x0030u;
        r->a = 0x0030u;
        r->y = 0x06D3u;
        soe_nz16(r, r->y);
        soe_call_rtl(0x9080D2u, r);   /* entity_anim_frame_advance_step */
        soe_call_rtl(0x9081BDu, r);   /* anim_record_draw_sprite_to_oam */
    }
    SOE_AT(0x9B07);
    soe_bit16(r, 8u, ABS16(r, RING_MENU_AVAILABLE_CATEGORIES_MASK_ADDR));
    r->a = 8u;
    if (r->p & SOE_Z) {
        SOE_AT(0x9B29);
        return;
    }
    SOE_AT(0x9B0F);
    DP16(r, 0x02u) = 0x0014u;
    DP16(r, 0x04u) = 0x0090u;
    DP16(r, 0x06u) = 0x0030u;
    r->a = 0x0030u;
    r->y = 0x06E3u;
    soe_nz16(r, r->y);
    soe_call_rtl(0x9080D2u, r);   /* entity_anim_frame_advance_step */
    soe_call_rtl(0x9081BDu, r);   /* anim_record_draw_sprite_to_oam */
    SOE_AT(0x9B29);
}
