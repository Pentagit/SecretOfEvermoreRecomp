/*
 * $80:C7BC mode7_flight_cloud_shadow_and_terrain_occlusion_tick, RTS, 16-bit A, 16-bit X and Y.
 * Animates drifting cloud shadow sprites and evaluates terrain elevation occlusion in Mode 7 flight.
 *
 * Low confidence — Animates drifting cloud shadow sprites and evaluates terrain elevation occlusion in Mode 7 flight.
 *
 * Drafted from the asm by tools/c-to-rom/draft.mts; the description is the knowledge entry's (guess).
 */
#include "soe.h"
#include "soe_ram.h"

SOE_OWN_DB(mode7_flight_cloud_shadow_and_terrain_occlusion_tick)

SOE_BIND(mode7_flight_cloud_shadow_and_terrain_occlusion_tick, 0x80C7BC, RTS)
{
    uint8_t caller_db_2;
    uint16_t saved_y_3;
    uint16_t saved_y_4;
    uint8_t caller_db;
    uint16_t saved_y;
    uint16_t saved_y_2;

    SOE_AT(0xC7BC);
    r->a = ABS16(r, MODE7_FLIGHT_STATE_ADDR);
    soe_cmp16(r, r->a, 4u);
    if (r->a != 4u) {
        SOE_AT(0xC7C7);
        soe_cmp16(r, r->a, 5u);
        if (r->a != 5u) {
            SOE_AT(0xC7CF);
            soe_cmp16(r, r->a, 2u);
            if ((int16_t)(r->a - 2u) >= 0) {
                SOE_AT(0xC7D7);
                caller_db = r->db;
                r->db = 0x7Eu;
                DP16(r, 0x02u) = 0x0090u;
                DP16(r, 0x04u) = 0x0074u;
                RAM16(0x000Cu + 0x682Du) = 2u;
                DP16(r, 0x06u) = 0x0030u;
                DP16(r, 0x08u) = 0u;
                saved_y = 0x682Du;
                r->a = 0x0030u;
                r->y = 0x682Du;
                soe_nz16(r, r->a);
                soe_call_rtl(0x9080D2u, r);   /* entity_anim_frame_advance_step */
                soe_call_rtl(0x9081BDu, r);   /* anim_record_draw_sprite_to_oam */
                DP16(r, 0x02u) = 0x0070u;
                DP16(r, 0x04u) = 0x006Cu;
                RAM16(0x000Cu + 0x683Du) = 0u;
                DP16(r, 0x06u) = 0x0030u;
                DP16(r, 0x08u) = 0u;
                saved_y_2 = 0x683Du;
                r->a = 0x0030u;
                r->y = 0x683Du;
                soe_nz16(r, r->a);
                soe_call_rtl(0x9080D2u, r);   /* entity_anim_frame_advance_step */
                soe_call_rtl(0x9080D2u, r);   /* entity_anim_frame_advance_step */
                soe_call_rtl(0x9081BDu, r);   /* anim_record_draw_sprite_to_oam */
                r->db = caller_db;
                r->y = saved_y_2;
                soe_nz8(r, caller_db);
                return;
            }
            SOE_AT(0xC7D4);
        } else {
            SOE_AT(0xC7CC);
        }
    } else {
        SOE_AT(0xC7C4);
    }
    SOE_AT(0xC82B);
    caller_db_2 = r->db;
    r->db = 0x7Eu;
    DP16(r, 0x02u) = 0x0080u;
    DP16(r, 0x04u) = 0x0070u;
    RAM16(0x000Cu + 0x681Du) = 0u;
    DP16(r, 0x06u) = 0x0030u;
    DP16(r, 0x08u) = 0u;
    saved_y_3 = 0x681Du;
    r->a = 0x0030u;
    r->y = 0x681Du;
    soe_nz16(r, r->a);
    soe_call_rtl(0x9080D2u, r);   /* entity_anim_frame_advance_step */
    soe_call_rtl(0x9081BDu, r);   /* anim_record_draw_sprite_to_oam */
    r->a = RAM16(INTRO_CREDITS_LINE_MODE_ADDR);
    r->y = saved_y_3;
    if (r->a == 0) {
        SOE_AT(0xC87F);
        r->db = caller_db_2;
        soe_nz8(r, caller_db_2);
        return;
    }
    SOE_AT(0xC85B);
    DP16(r, 0x02u) = 0x0080u;
    DP16(r, 0x04u) = 0x0070u;
    RAM16(0x000Cu + 0x682Du) = 2u;
    DP16(r, 0x06u) = 0x0030u;
    DP16(r, 0x08u) = 0u;
    saved_y_4 = 0x682Du;
    r->a = 0x0030u;
    r->y = 0x682Du;
    soe_nz16(r, r->a);
    soe_call_rtl(0x9080D2u, r);   /* entity_anim_frame_advance_step */
    soe_call_rtl(0x9081BDu, r);   /* anim_record_draw_sprite_to_oam */
    r->y = saved_y_4;
    SOE_AT(0xC87F);
    r->db = caller_db_2;
    soe_nz8(r, caller_db_2);
}
