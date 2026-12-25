/*
 * $8D:CD5E save_menu_load_game_select_loop, RTL, 16-bit A, 16-bit X and Y.
 * Title screen load game slot selector loop.
 *
 * Title screen menu loop for selecting a saved game to load from SRAM `$30:6001`.
 *
 * Drafted from the asm by tools/c-to-rom/draft.mts; the description is the knowledge entry's (likely).
 */
#include "soe.h"
#include "soe_ram.h"

void oam_finalize_and_blank_unused_bind(soe_regs r);   /* $80:8FEE */
void joypad_button_typematic_repeat_bind(soe_regs r);   /* $80:8838 */
void play_sound_bind(soe_regs r);   /* $8C:82DC */

SOE_ENTRY_DB(save_menu_load_game_select_loop, 0x8CAFD0, 0x8CBB72, 0x8CAFEB, 0x8DD94F, 0x8DDF07, 0x8DC953, 0x8D8000)

SOE_BIND(save_menu_load_game_select_loop, 0x8DCD5E, RTL)
{
    uint16_t saved_a;
    uint16_t saved_x;
    uint16_t saved_y;
    uint16_t saved_a_2;
    uint16_t saved_x_2;
    uint16_t saved_y_2;
    uint16_t saved_a_3;
    uint16_t saved_x_3;
    uint16_t saved_y_3;
    uint16_t saved_a_4;
    uint16_t saved_x_4;
    uint16_t saved_y_4;
    uint16_t saved_a_5;
    uint16_t saved_x_5;
    uint16_t saved_y_5;

at_CD5E:
    SOE_AT_LOOP(0xCD5E, r);
    ABS16(r, JOYPAD_REPEAT_DELAY_ADDR) = 0x000Fu;
    ABS16(r, JOYPAD_REPEAT_RATE_ADDR) = 5u;
    r->a = 5u;
    soe_nz16(r, r->a);
    soe_call_rtl(0x8DCEC2u, r);   /* ring_menu_erase_description_box_window */
    soe_call_rtl(0x8CAFD0u, r);   /* dialogue_window_vram_blit_fullscreen */
    r->a = (uint16_t)((LONG16(0x306001u) & 3u) + 1u);
    soe_nz16(r, r->a);
at_CD7A:
    SOE_AT_LOOP(0xCD7A, r);
    oam_finalize_and_blank_unused_bind(soe_pass(r));
    soe_call_rtl(0x8CB63Bu, r);   /* wait_for_vblank_with_engine_tick */
    r->a = ABS16(r, JOYPAD1_HELD_ADDR) & 0x9F00u;
    soe_nz16(r, r->a);
    joypad_button_typematic_repeat_bind(soe_pass(r));
    soe_bit_imm(r, r->a, 0x0A00u);
    if ((r->a & 0x0A00u) == 0) {
        goto at_CDC1;
    }
    SOE_AT(0xCD91);
    soe_call_rtl(0x8DCEE4u, r);   /* ring_menu_render_description_box_frame */
    r->a = ABS16(r, ACTIVE_SAVE_SLOT_ADDR);
    if (r->a != 0) {
        goto at_CD9F;
    }
    SOE_AT(0xCD9A);
    r->a = 0xFFFFu;
    goto at_CDA6;
at_CD9F:
    SOE_AT(0xCD9F);
    r->a -= 2u;
    if ((int16_t)r->a >= 0) {
        goto at_CDA6;
    }
    SOE_AT(0xCDA3);
    r->a = 6u;
at_CDA6:
    SOE_AT(0xCDA6);
    ABS16(r, ACTIVE_SAVE_SLOT_ADDR) = r->a;
    saved_a = r->a;
    SOE_PUSH(0xCDA9, saved_a);
    saved_x = r->x;
    SOE_PUSH(0xCDAA, saved_x);
    saved_y = r->y;
    SOE_PUSH(0xCDAB, saved_y);
    r->a = 3u;
    soe_nz16(r, r->a);
    play_sound_bind(soe_pass(r));
    r->a = saved_a;
    r->x = saved_x;
    r->y = saved_y;
    soe_nz16(r, r->a);
    soe_call_rtl(0x8DCEC2u, r);   /* ring_menu_erase_description_box_window */
    soe_call_rtl(0x8CAFD0u, r);   /* dialogue_window_vram_blit_fullscreen */
    goto at_CD7A;
at_CDC1:
    SOE_AT(0xCDC1);
    soe_bit_imm(r, r->a, 0x0500u);
    if ((r->a & 0x0500u) == 0) {
        goto at_CDF7;
    }
    SOE_AT(0xCDC6);
    soe_call_rtl(0x8DCEE4u, r);   /* ring_menu_render_description_box_frame */
    r->a = ABS16(r, ACTIVE_SAVE_SLOT_ADDR);
    if ((int16_t)r->a >= 0) {
        goto at_CDD2;
    }
    SOE_AT(0xCDCF);
    r->a = r->d;
    goto at_CDDC;
at_CDD2:
    SOE_AT(0xCDD2);
    r->a += 2u;
    soe_cmp16(r, r->a, 8u);
    if ((int16_t)(r->a - 8u) < 0) {
        goto at_CDDC;
    }
    SOE_AT(0xCDD9);
    r->a = 0xFFFFu;
at_CDDC:
    SOE_AT(0xCDDC);
    ABS16(r, ACTIVE_SAVE_SLOT_ADDR) = r->a;
    saved_a_2 = r->a;
    SOE_PUSH(0xCDDF, saved_a_2);
    saved_x_2 = r->x;
    SOE_PUSH(0xCDE0, saved_x_2);
    saved_y_2 = r->y;
    SOE_PUSH(0xCDE1, saved_y_2);
    r->a = 3u;
    soe_nz16(r, r->a);
    play_sound_bind(soe_pass(r));
    r->a = saved_a_2;
    r->x = saved_x_2;
    r->y = saved_y_2;
    soe_nz16(r, r->a);
    soe_call_rtl(0x8DCEC2u, r);   /* ring_menu_erase_description_box_window */
    soe_call_rtl(0x8CAFD0u, r);   /* dialogue_window_vram_blit_fullscreen */
    goto at_CD7A;
at_CDF7:
    SOE_AT(0xCDF7);
    soe_bit_imm(r, r->a, 0x8000u);
    if ((r->a & 0x8000u) != 0) {
        goto at_CDFF;
    }
    SOE_AT(0xCDFC);
    goto at_CEA7;
at_CDFF:
    SOE_AT(0xCDFF);
    saved_a_3 = r->a;
    SOE_PUSH(0xCDFF, saved_a_3);
    saved_x_3 = r->x;
    SOE_PUSH(0xCE00, saved_x_3);
    saved_y_3 = r->y;
    SOE_PUSH(0xCE01, saved_y_3);
    r->a = 0x0012u;
    soe_nz16(r, r->a);
    play_sound_bind(soe_pass(r));
    r->x = ABS16(r, ACTIVE_SAVE_SLOT_ADDR);
    SOE_LOAD(0xCE0C, r->x);
    r->a = saved_a_3;
    r->y = saved_y_3;
    if ((int16_t)r->x < 0) {
        goto at_CE74;
    }
    SOE_AT(0xCE11);
    r->a = ROM16(0x8DCEAAu + r->x);
    soe_bit16(r, r->a, ABS16(r, VALID_SAVE_SLOTS_MASK_ADDR));
    if (!(r->p & SOE_Z)) {
        goto at_CE1D;
    }
    SOE_AT(0xCE1A);
    SOE_AT(0xCEA3);
    soe_call_rtl(0x8CBB72u, r);   /* screen_mosaic_pixelate_transition */
at_CEA7:
    SOE_AT(0xCEA7);
    goto at_CD7A;
at_CE1D:
    SOE_AT(0xCE1D);
    soe_call_rtl(0x8EE56Au, r);   /* menu_open_delay_frames_and_input_flush */
    soe_call_rtl(0x8CAFEBu, r);   /* dialogue_window_arrow_cursor_draw */
    DP16(r, 0x22u) = 0xCEB2u;
    DP16(r, 0x24u) = 0x008Du;
    r->a = 0x008Du;
    soe_nz16(r, r->a);
    soe_call_rtl(0x8DD94Fu, r);   /* save_menu_slot_picker_render_and_card_layout */
    ABS16(r, JOYPAD1_TRIGGERED_ADDR) = 0u;
    ABS16(r, AUDIO_TARGET_VOLUME_ADDR) = 0x800Fu;
    r->a = 0x800Fu;
    soe_nz16(r, r->a);
    soe_call_rtl(0x8DDF07u, r);   /* save_menu_yes_no_confirmation_prompt */
    if (r->p & SOE_C) {
        goto at_CE5A;
    }
    SOE_AT(0xCE42);
    soe_call_rtl(0x8EE56Au, r);   /* menu_open_delay_frames_and_input_flush */
    soe_call_rtl(0x8CAFEBu, r);   /* dialogue_window_arrow_cursor_draw */
    soe_call_rtl(0x8DC953u, r);   /* title_screen_save_slot_stats_formatter */
    ABS16(r, JOYPAD1_TRIGGERED_ADDR) = 0u;
    ABS16(r, AUDIO_TARGET_VOLUME_ADDR) = 0x800Fu;
    r->a = 0x800Fu;
    soe_nz16(r, r->a);
    goto at_CD5E;
at_CE5A:
    SOE_AT(0xCE5A);
    r->a = ABS16(r, ACTIVE_SAVE_SLOT_ADDR);
    r->p |= SOE_M;
    LONG8(0x306001u) = SOE_A8(r);
    r->p &= (uint8_t)~SOE_M;
    saved_a_4 = r->a;
    SOE_PUSH(0xCE65, saved_a_4);
    saved_x_4 = r->x;
    SOE_PUSH(0xCE66, saved_x_4);
    saved_y_4 = r->y;
    SOE_PUSH(0xCE67, saved_y_4);
    r->a = 0x0012u;
    soe_nz16(r, r->a);
    play_sound_bind(soe_pass(r));
    r->a = saved_a_4;
    r->x = saved_x_4;
    r->y = saved_y_4;
    soe_nz16(r, r->a);
    soe_carry(r, true);
    return;
at_CE74:
    SOE_AT(0xCE74);
    saved_a_5 = r->a;
    SOE_PUSH(0xCE74, saved_a_5);
    saved_x_5 = r->x;
    SOE_PUSH(0xCE75, saved_x_5);
    saved_y_5 = r->y;
    SOE_PUSH(0xCE76, saved_y_5);
    r->a = 0x0012u;
    soe_nz16(r, r->a);
    play_sound_bind(soe_pass(r));
    r->a = saved_a_5;
    r->x = saved_x_5;
    r->y = saved_y_5;
    soe_nz16(r, r->a);
    soe_call_rtl(0x8EE56Au, r);   /* menu_open_delay_frames_and_input_flush */
    soe_call_rtl(0x8CAFEBu, r);   /* dialogue_window_arrow_cursor_draw */
    soe_call_rtl(0x8D8000u, r);   /* title_screen_load_game_menu_layout_init */
    ABS16(r, JOYPAD1_TRIGGERED_ADDR) = 0u;
    ABS16(r, AUDIO_TARGET_VOLUME_ADDR) = 0x800Fu;
    DP16(r, 0x22u) = 0x2210u;
    DP16(r, 0x24u) = 0x007Eu;
    r->a = 0x007Eu;
    soe_nz16(r, r->a);
    soe_call_rtl(0x8D82CBu, r);   /* menu_string_table_entry_lookup_or_fallback */
}
