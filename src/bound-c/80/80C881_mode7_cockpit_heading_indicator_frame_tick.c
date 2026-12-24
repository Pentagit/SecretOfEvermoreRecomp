/*
 * $80:C881 mode7_cockpit_heading_indicator_frame_tick, RTS, 16-bit A, 16-bit X and Y.
 * Advances rotating compass rose sprite frames and updates cockpit heading indicators during Mode 7 flight.
 *
 * Low confidence — Advances rotating compass rose sprite frames and updates cockpit heading indicators during Mode 7
 * flight.
 *
 * Drafted from the asm by tools/c-to-rom/draft.mts; the description is the knowledge entry's (guess).
 */
#include "soe.h"
#include "soe_ram.h"

SOE_OWN_DB(mode7_cockpit_heading_indicator_frame_tick)

SOE_BIND(mode7_cockpit_heading_indicator_frame_tick, 0x80C881, RTS)
{
    uint8_t caller_db;
    uint16_t saved_y;
    uint16_t saved_y_2;
    uint16_t saved_y_3;

    SOE_AT(0xC881);
    r->a = ABS16(r, MODE7_FLIGHT_STATE_ADDR);
    if ((int16_t)(r->a - 0x0014u) < 0) {
        SOE_AT(0xC889);
        soe_cmp16(r, r->a, 0x000Au);
        if ((int16_t)(r->a - 0x000Au) >= 0) {
            SOE_AT(0xC88E);
            return;
        }
    }
    SOE_AT(0xC88F);
    caller_db = r->db;
    r->db = 0x7Eu;
    r->a = (RAM16(COLOR_CROSSFADE_CGRAM_STAGING_BUF_ADDR + 0x0208u) + 2u) & 0x01FEu;
    RAM16(COLOR_CROSSFADE_CGRAM_STAGING_BUF_ADDR + 0x0208u) = r->a;
    r->x = r->a;
    SOE_LOAD(0xC8A0, r->x);
    r->a = ROM16(0x8088A3u + r->x);
    if ((int16_t)r->a < 0) {
        SOE_AT(0xC8B3);
        r->a = (uint16_t)(((r->a >> 6) | 0xFC00u) + 0x00D2u);
    } else {
        SOE_AT(0xC8A7);
        r->a = (uint16_t)((r->a >> 6) + 0x00D2u);
    }
    SOE_AT(0xC8C0);
    RAM16(COLOR_CROSSFADE_CGRAM_STAGING_BUF_ADDR + 0x020Au) = r->a;
    if (RAM16(INTRO_CREDITS_LINE_MODE_ADDR) != 0) {
        SOE_AT(0xC8C9);
        RAM16(COLOR_CROSSFADE_CGRAM_STAGING_BUF_ADDR + 0x020Au) -= 0x0010u;
    }
    SOE_AT(0xC8D3);
    if ((RAM16(JOYPAD1_TRIGGERED_ADDR) & 0x000Fu) != 0) {
        SOE_AT(0xC8DB);
        soe_carry(r, false);
        r->a = soe_adc16(r, 0x0080u, RAM16(WINDOW_SLIDE_TRANSITION_STEP_ADDR));
        DP16(r, 0x02u) = r->a;
        DP16(r, 0x04u) = RAM16(COLOR_CROSSFADE_CGRAM_STAGING_BUF_ADDR + 0x020Au);
        RAM16(0x000Cu + 0x681Du) = 0u;
        DP16(r, 0x06u) = 0x0030u;
        DP16(r, 0x08u) = 0u;
        saved_y = 0x681Du;
        r->a = 0x0030u;
        r->y = 0x681Du;
        soe_nz16(r, r->a);
        soe_call_rtl(0x9080D2u, r);   /* entity_anim_frame_advance_step */
        soe_call_rtl(0x9081BDu, r);   /* anim_record_draw_sprite_to_oam */
    }
    SOE_AT(0xC903);
    soe_carry(r, false);
    r->a = soe_adc16(r, 0x0080u, RAM16(WINDOW_SLIDE_TRANSITION_STEP_ADDR));
    DP16(r, 0x02u) = r->a;
    DP16(r, 0x04u) = RAM16(COLOR_CROSSFADE_CGRAM_STAGING_BUF_ADDR + 0x020Au);
    RAM16(0x000Cu + 0x682Du) = 2u;
    DP16(r, 0x06u) = 0x0030u;
    DP16(r, 0x08u) = 0u;
    saved_y_2 = 0x682Du;
    r->a = 0x0030u;
    r->y = 0x682Du;
    soe_nz16(r, r->a);
    soe_call_rtl(0x9080D2u, r);   /* entity_anim_frame_advance_step */
    soe_call_rtl(0x9081BDu, r);   /* anim_record_draw_sprite_to_oam */
    r->a = RAM16(INTRO_CREDITS_LINE_MODE_ADDR);
    r->y = saved_y_2;
    if (r->a != 0) {
        SOE_AT(0xC959);
        r->db = caller_db;
        soe_nz8(r, caller_db);
        return;
    }
    SOE_AT(0xC931);
    soe_carry(r, false);
    r->a = soe_adc16(r, 0x0080u, RAM16(WINDOW_SLIDE_TRANSITION_STEP_ADDR));
    DP16(r, 0x02u) = r->a;
    DP16(r, 0x04u) = RAM16(COLOR_CROSSFADE_CGRAM_STAGING_BUF_ADDR + 0x020Au);
    RAM16(0x000Cu + 0x683Du) = 4u;
    DP16(r, 0x06u) = 0x0030u;
    DP16(r, 0x08u) = 0u;
    saved_y_3 = 0x683Du;
    r->a = 0x0030u;
    r->y = 0x683Du;
    soe_nz16(r, r->a);
    soe_call_rtl(0x9080D2u, r);   /* entity_anim_frame_advance_step */
    soe_call_rtl(0x9081BDu, r);   /* anim_record_draw_sprite_to_oam */
    r->y = saved_y_3;
    SOE_AT(0xC959);
    r->db = caller_db;
    soe_nz8(r, caller_db);
}
