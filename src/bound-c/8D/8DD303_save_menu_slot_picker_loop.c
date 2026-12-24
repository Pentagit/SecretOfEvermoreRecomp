/*
 * $8D:D303 save_menu_slot_picker_loop, RTL, 16-bit A, 16-bit X and Y.
 * Save menu slot picker loop.
 *
 * Interactive save menu slot picker loop for script opcode `0x8C`. Reads SRAM at `$30:6001`, handles joypad D-pad input
 * to cycle slot index `$0B3B`, and redraws the save dialog window.
 *
 * Drafted from the asm by tools/c-to-rom/draft.mts; the description is the knowledge entry's (likely).
 */
#include "soe.h"
#include "soe_ram.h"

void sprite_tile_vram_dma_enqueue_bind(soe_regs r);   /* $90:CFB8 */
void oam_finalize_and_blank_unused_bind(soe_regs r);   /* $80:8FEE */
void joypad_button_typematic_repeat_bind(soe_regs r);   /* $80:8838 */
void play_sound_bind(soe_regs r);   /* $8C:82DC */

SOE_ENTRY_DB(save_menu_slot_picker_loop, 0x8CAFD0, 0x8CAFEB, 0x8DD94F, 0x8DDF07, 0x8DCF1A, 0x8DD4EF, 0x8DD8D9)

SOE_BIND(save_menu_slot_picker_loop, 0x8DD303, RTL)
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
    uint16_t saved_a_5;

    for (;;) {
        SOE_AT_LOOP(0xD303, r);
        ABS16(r, JOYPAD_REPEAT_DELAY_ADDR) = 0x000Fu;
        ABS16(r, JOYPAD_REPEAT_RATE_ADDR) = 5u;
        r->a = 0xA98Bu;
        r->x = 8u;
        soe_nz16(r, r->x);
        sprite_tile_vram_dma_enqueue_bind(soe_pass(r));
        r->a = ABS16(r, VALID_SAVE_SLOTS_MASK_ADDR) & 0x000Fu;
        soe_nz16(r, r->a);
        if (r->a != 0) {
            SOE_AT(0xD321);
            r->a = LONG16(0x306001u) & 7u;
            soe_nz16(r, r->a);
        }
        SOE_AT(0xD328);
        ABS16(r, ACTIVE_SAVE_SLOT_ADDR) = r->a;
        soe_call_rtl(0x8DD475u, r);   /* shop_menu_render_price_digits */
        soe_call_rtl(0x8CAFD0u, r);   /* dialogue_window_vram_blit_fullscreen */
        for (;;) {
            SOE_AT_LOOP(0xD333, r);
            soe_call_rtl(0x8DD4B5u, r);   /* ring_menu_draw_equipment_submenu_cursor */
            oam_finalize_and_blank_unused_bind(soe_pass(r));
            soe_call_rtl(0x8CB63Bu, r);   /* wait_for_vblank_with_engine_tick */
            r->a = ABS16(r, JOYPAD1_HELD_ADDR) & 0xDF00u;
            soe_nz16(r, r->a);
            joypad_button_typematic_repeat_bind(soe_pass(r));
            soe_bit_imm(r, r->a, 0x0A00u);
            if ((r->a & 0x0A00u) == 0) {
                SOE_AT(0xD375);
                soe_bit_imm(r, r->a, 0x0500u);
                if ((r->a & 0x0500u) == 0) {
                    SOE_AT(0xD3A1);
                    if ((r->a & 0x8000u) != 0) {
                        break;
                    }
                    SOE_AT(0xD3A6);
                    SOE_AT(0xD44F);
                    soe_bit_imm(r, r->a, 0x4000u);
                    if ((r->a & 0x4000u) == 0) {
                        SOE_AT(0xD455);
                    } else {
                        SOE_AT(0xD454);
                        return;
                    }
                } else {
                    SOE_AT(0xD37A);
                    soe_call_rtl(0x8DD491u, r);   /* equipment_menu_render_description_box_frame */
                    r->a = (ABS16(r, ACTIVE_SAVE_SLOT_ADDR) + 2u) & 7u;
                    ABS16(r, ACTIVE_SAVE_SLOT_ADDR) = r->a;
                    saved_a_2 = r->a;
                    SOE_PUSH(0xD389, saved_a_2);
                    saved_x_2 = r->x;
                    saved_y_2 = r->y;
                    r->a = 3u;
                    soe_nz16(r, r->a);
                    play_sound_bind(soe_pass(r));
                    r->a = saved_a_2;
                    r->x = saved_x_2;
                    r->y = saved_y_2;
                    soe_nz16(r, r->a);
                    soe_call_rtl(0x8DD475u, r);   /* shop_menu_render_price_digits */
                    soe_call_rtl(0x8CAFD0u, r);   /* dialogue_window_vram_blit_fullscreen */
                }
            } else {
                SOE_AT(0xD34E);
                soe_call_rtl(0x8DD491u, r);   /* equipment_menu_render_description_box_frame */
                r->a = (ABS16(r, ACTIVE_SAVE_SLOT_ADDR) - 2u) & 7u;
                ABS16(r, ACTIVE_SAVE_SLOT_ADDR) = r->a;
                saved_a = r->a;
                SOE_PUSH(0xD35D, saved_a);
                saved_x = r->x;
                saved_y = r->y;
                r->a = 3u;
                soe_nz16(r, r->a);
                play_sound_bind(soe_pass(r));
                r->a = saved_a;
                r->x = saved_x;
                r->y = saved_y;
                soe_nz16(r, r->a);
                soe_call_rtl(0x8DD475u, r);   /* shop_menu_render_price_digits */
                soe_call_rtl(0x8CAFD0u, r);   /* dialogue_window_vram_blit_fullscreen */
            }
        }
        SOE_AT(0xD3A9);
        saved_a_3 = r->a;
        SOE_PUSH(0xD3A9, saved_a_3);
        saved_x_3 = r->x;
        SOE_PUSH(0xD3AA, saved_x_3);
        saved_y_3 = r->y;
        SOE_PUSH(0xD3AB, saved_y_3);
        r->a = 0x0012u;
        soe_nz16(r, r->a);
        play_sound_bind(soe_pass(r));
        r->x = ABS16(r, ACTIVE_SAVE_SLOT_ADDR);
        SOE_LOAD(0xD3B6, r->x);
        r->a = ROM16(0x8DD458u + r->x);
        soe_bit16(r, r->a, ABS16(r, VALID_SAVE_SLOTS_MASK_ADDR));
        r->y = saved_y_3;
        if (r->p & SOE_Z) {
            goto at_D411;
        }
        SOE_AT(0xD3C2);
        soe_call_rtl(0x8EE56Au, r);   /* menu_open_delay_frames_and_input_flush */
        soe_call_rtl(0x8CAFEBu, r);   /* dialogue_window_arrow_cursor_draw */
        saved_a_4 = DP16(r, 0x22u);
        SOE_PUSH(0xD3CC, saved_a_4);
        saved_a_5 = DP16(r, 0x24u);
        SOE_PUSH(0xD3CF, saved_a_5);
        DP16(r, 0x22u) = 0xD460u;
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
            break;
        }
        SOE_AT(0xD3ED);
        soe_call_rtl(0x8EE56Au, r);   /* menu_open_delay_frames_and_input_flush */
        soe_call_rtl(0x8CAFEBu, r);   /* dialogue_window_arrow_cursor_draw */
        soe_call_rtl(0x8DCF1Au, r);   /* save_menu_slot_stats_formatter */
        ABS16(r, JOYPAD1_TRIGGERED_ADDR) = 0u;
        ABS16(r, AUDIO_TARGET_VOLUME_ADDR) = 0x800Fu;
        DP16(r, 0x24u) = saved_a_5;
        DP16(r, 0x22u) = saved_a_4;
        r->a = saved_a_4;
        soe_nz16(r, r->a);
    }
    SOE_AT(0xD40B);
    DP16(r, 0x24u) = saved_a_5;
    DP16(r, 0x22u) = saved_a_4;
at_D411:
    SOE_AT(0xD411);
    r->a = ABS16(r, ACTIVE_SAVE_SLOT_ADDR);
    r->p |= SOE_M;
    LONG8(0x306001u) = SOE_A8(r);
    r->p &= (uint8_t)~SOE_M;
    r->x = r->a;
    SOE_LOAD(0xD41C, r->x);
    ABS16(r, VALID_SAVE_SLOTS_MASK_ADDR) = ROM16(0x8DD458u + r->x) | ABS16(r, VALID_SAVE_SLOTS_MASK_ADDR);
    DP16(r, 0x2Eu) = ROM16(0xC4599Au + r->x);
    DP16(r, 0x30u) = 0x0030u;
    r->a = 0x0030u;
    soe_nz16(r, r->a);
    soe_call_rtl(0x8DB1D2u, r);   /* save_menu_sram_slot_checksum_and_validator */
    soe_call_rtl(0x8EE56Au, r);   /* menu_open_delay_frames_and_input_flush */
    soe_call_rtl(0x8CAFEBu, r);   /* dialogue_window_arrow_cursor_draw */
    soe_call_rtl(0x8DD4EFu, r);   /* save_menu_slot_management_formatter */
    ABS16(r, JOYPAD1_TRIGGERED_ADDR) = 0u;
    ABS16(r, AUDIO_TARGET_VOLUME_ADDR) = 0x800Fu;
    r->a = 0x800Fu;
    soe_nz16(r, r->a);
    soe_call_rtl(0x8DD8D9u, r);   /* sub_8DD8D9 */
}
