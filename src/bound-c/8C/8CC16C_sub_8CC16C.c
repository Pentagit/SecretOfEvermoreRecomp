/*
 * $8C:C16C sub_8CC16C, RTL, 16-bit A, 16-bit X and Y.
 * CDL subroutine.
 *
 * CDL-identified subroutine entry point in ROM at $8C:C16C.
 *
 * Drafted from the asm by tools/c-to-rom/draft.mts; the description is the knowledge entry's (confirmed).
 */
#include "soe.h"
#include "soe_ram.h"

void sprite_tile_vram_dma_enqueue_bind(soe_regs r);   /* $90:CFB8 */
void oam_finalize_and_blank_unused_bind(soe_regs r);   /* $80:8FEE */
void joypad_button_typematic_repeat_bind(soe_regs r);   /* $80:8838 */
void play_sound_bind(soe_regs r);   /* $8C:82DC */

SOE_ENTRY_DB(sub_8CC16C, 0x8CC41B, 0x8CBC42, 0x8CBE28)

SOE_BIND(sub_8CC16C, 0x8CC16C, RTL)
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

    SOE_AT(0xC16C);
    ABS16(r, JOYPAD_REPEAT_DELAY_ADDR) = 0x000Fu;
    ABS16(r, JOYPAD_REPEAT_RATE_ADDR) = 5u;
    r->a = 0xA98Bu;
    r->x = 2u;
    soe_nz16(r, r->x);
    sprite_tile_vram_dma_enqueue_bind(soe_pass(r));
    r->a = 0xAB0Bu;
    r->x = 0u;
    soe_nz16(r, r->x);
    sprite_tile_vram_dma_enqueue_bind(soe_pass(r));
    r->a = 0xAA6Bu;
    r->x = 4u;
    soe_nz16(r, r->x);
    sprite_tile_vram_dma_enqueue_bind(soe_pass(r));
    ABS16(r, SAVE_PROMPT_YES_NO_SELECTION_ADDR) = 0u;
    ABS16(r, QUEST_MENU_LATCHED_SELECTION_ADDR) = 0xFFFFu;
    r->a = 0xFFFFu;
    soe_nz16(r, r->a);
    for (;;) {
        SOE_AT_LOOP(0xC19F, r);
        soe_call_rts(0x8CC331u, r);   /* status_menu_alchemy_formula_icon_slot_draw */
        soe_call_rtl(0x8CC2C7u, r);   /* alchemy_menu_draw_selection_marker */
        soe_call_rtl(0x8CC41Bu, r);   /* sum_collected_chest_flags_tally */
        if (!(r->p & SOE_Z)) {
            SOE_AT(0xC1AC);
            soe_call_rtl(0x8CC2AAu, r);   /* alchemy_menu_draw_title_header_icon */
        }
        SOE_AT(0xC1B0);
        oam_finalize_and_blank_unused_bind(soe_pass(r));
        soe_call_rtl(0x8CB63Bu, r);   /* wait_for_vblank_with_engine_tick */
        if (ABS16(r, JOYPAD1_HELD_ADDR) == 0) {
            SOE_AT(0xC1BD);
            r->a = ABS16(r, SAVE_PROMPT_YES_NO_SELECTION_ADDR);
            soe_cmp16(r, r->a, ABS16(r, QUEST_MENU_LATCHED_SELECTION_ADDR));
            if (r->a != ABS16(r, QUEST_MENU_LATCHED_SELECTION_ADDR)) {
                SOE_AT(0xC1C5);
                ABS16(r, QUEST_MENU_LATCHED_SELECTION_ADDR) = r->a;
                soe_call_rtl(0x8CC38Bu, r);   /* alchemy_menu_render_quest_progress_text */
            }
        }
        SOE_AT(0xC1CC);
        r->a = ABS16(r, JOYPAD1_HELD_ADDR) & 0x5F20u;
        soe_nz16(r, r->a);
        joypad_button_typematic_repeat_bind(soe_pass(r));
        soe_bit_imm(r, r->a, 0x0020u);
        if ((r->a & 0x0020u) != 0) {
            SOE_AT(0xC1DB);
            soe_call_rtl(0x8CC41Bu, r);   /* sum_collected_chest_flags_tally */
            if (!(r->p & SOE_Z)) {
                break;
            }
        }
        SOE_AT(0xC201);
        if ((r->a & 0x0800u) == 0) {
            SOE_AT(0xC22F);
            if ((r->a & 0x0400u) == 0) {
                SOE_AT(0xC25C);
                if ((r->a & 0x0100u) == 0) {
                    SOE_AT(0xC27F);
                    if ((r->a & 0x0200u) == 0) {
                        SOE_AT(0xC2A1);
                        soe_bit_imm(r, r->a, 0x5000u);
                        if ((r->a & 0x5000u) == 0) {
                            SOE_AT(0xC2A7);
                        } else {
                            SOE_AT(0xC2A6);
                            return;
                        }
                    } else {
                        SOE_AT(0xC284);
                        saved_a_4 = r->a;
                        SOE_PUSH(0xC284, saved_a_4);
                        saved_x_4 = r->x;
                        SOE_PUSH(0xC285, saved_x_4);
                        saved_y_4 = r->y;
                        SOE_PUSH(0xC286, saved_y_4);
                        r->a = 3u;
                        soe_nz16(r, r->a);
                        play_sound_bind(soe_pass(r));
                        r->a = (uint16_t)(ABS16(r, SAVE_PROMPT_YES_NO_SELECTION_ADDR) - 2u);
                        r->x = saved_x_4;
                        r->y = saved_y_4;
                        soe_nz16(r, r->a);
                        if ((int16_t)r->a < 0) {
                            SOE_AT(0xC298);
                            r->a = 0x0022u;
                            soe_nz16(r, r->a);
                        }
                        SOE_AT(0xC29B);
                        ABS16(r, SAVE_PROMPT_YES_NO_SELECTION_ADDR) = r->a;
                    }
                } else {
                    SOE_AT(0xC261);
                    saved_a_3 = r->a;
                    SOE_PUSH(0xC261, saved_a_3);
                    saved_x_3 = r->x;
                    SOE_PUSH(0xC262, saved_x_3);
                    saved_y_3 = r->y;
                    SOE_PUSH(0xC263, saved_y_3);
                    r->a = 3u;
                    soe_nz16(r, r->a);
                    play_sound_bind(soe_pass(r));
                    r->a = (uint16_t)(ABS16(r, SAVE_PROMPT_YES_NO_SELECTION_ADDR) + 2u);
                    r->x = saved_x_3;
                    r->y = saved_y_3;
                    soe_cmp16(r, r->a, 0x0023u);
                    if ((int16_t)(r->a - 0x0023u) >= 0) {
                        SOE_AT(0xC278);
                        r->a = r->d;
                        soe_nz16(r, r->a);
                    }
                    SOE_AT(0xC279);
                    ABS16(r, SAVE_PROMPT_YES_NO_SELECTION_ADDR) = r->a;
                }
            } else {
                SOE_AT(0xC234);
                saved_a_2 = r->a;
                SOE_PUSH(0xC234, saved_a_2);
                saved_x_2 = r->x;
                SOE_PUSH(0xC235, saved_x_2);
                saved_y_2 = r->y;
                SOE_PUSH(0xC236, saved_y_2);
                r->a = 3u;
                soe_nz16(r, r->a);
                play_sound_bind(soe_pass(r));
                r->a = (uint16_t)(ABS16(r, SAVE_PROMPT_YES_NO_SELECTION_ADDR) + 4u);
                r->x = saved_x_2;
                r->y = saved_y_2;
                soe_cmp16(r, r->a, 0x0024u);
                if ((int16_t)(r->a - 0x0024u) >= 0) {
                    SOE_AT(0xC24D);
                    r->a = (ABS16(r, SAVE_PROMPT_YES_NO_SELECTION_ADDR) & 2u) ^ 2u;
                    soe_nz16(r, r->a);
                }
                SOE_AT(0xC256);
                ABS16(r, SAVE_PROMPT_YES_NO_SELECTION_ADDR) = r->a;
            }
        } else {
            SOE_AT(0xC206);
            saved_a = r->a;
            SOE_PUSH(0xC206, saved_a);
            saved_x = r->x;
            SOE_PUSH(0xC207, saved_x);
            saved_y = r->y;
            SOE_PUSH(0xC208, saved_y);
            r->a = 3u;
            soe_nz16(r, r->a);
            play_sound_bind(soe_pass(r));
            r->a = (uint16_t)(ABS16(r, SAVE_PROMPT_YES_NO_SELECTION_ADDR) - 4u);
            r->x = saved_x;
            r->y = saved_y;
            soe_nz16(r, r->a);
            if ((int16_t)r->a < 0) {
                SOE_AT(0xC21C);
                DP16(r, 0x12u) = ABS16(r, SAVE_PROMPT_YES_NO_SELECTION_ADDR) & 2u;
                r->a = 0x0022u ^ DP16(r, 0x12u);
                soe_nz16(r, r->a);
            }
            SOE_AT(0xC229);
            ABS16(r, SAVE_PROMPT_YES_NO_SELECTION_ADDR) = r->a;
        }
    }
    SOE_AT(0xC1E1);
    soe_call_rtl(0x8EE56Au, r);   /* menu_open_delay_frames_and_input_flush */
    oam_finalize_and_blank_unused_bind(soe_pass(r));
    soe_call_rtl(0x8CB63Bu, r);   /* wait_for_vblank_with_engine_tick */
    soe_call_rtl(0x8CAF23u, r);   /* dialogue_window_flush_to_vram */
    soe_call_rtl(0x8CBC42u, r);   /* pause_menu_window_init */
    ABS16(r, JOYPAD1_TRIGGERED_ADDR) = 0u;
    ABS16(r, AUDIO_TARGET_VOLUME_ADDR) = 0x800Fu;
    r->a = 0x800Fu;
    soe_nz16(r, r->a);
    soe_call_rtl(0x8CBE28u, r);   /* pause_menu_loop */
}
