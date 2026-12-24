/*
 * $8C:B81D dialogue_choice_joypad_cursor_loop, RTL, 16-bit A, 16-bit X and Y.
 * Process interactive typematic joypad navigation for dialogue choice and naming prompts.
 *
 * Runs the modal interactive joypad input loop for dialogue choices, targeting options, and name entry: - Arms typematic
 * auto-repeat registers (`$7E:0347 = 15`, `$7E:0349 = 5`). - Intercepts directional inputs to adjust cursor highlighting
 * and play tick SFX `0x0003`. - Handles selection confirmation (B button) with SFX `0x0040` and Start exit with chime
 * SFX `0x0012`. Full disassembly and clean C reconstruction: `docs/disassembly/ui/dialogue-choice-box.md`.
 *
 * Drafted from the asm by tools/c-to-rom/draft.mts; the description is the knowledge entry's (confirmed).
 */
#include "soe.h"
#include "soe_ram.h"

void string_length_count_null_terminated_bind(soe_regs r);   /* $80:B15A */
void sprite_tile_vram_dma_enqueue_bind(soe_regs r);   /* $90:CFB8 */
void oam_finalize_and_blank_unused_bind(soe_regs r);   /* $80:8FEE */
void joypad_button_typematic_repeat_bind(soe_regs r);   /* $80:8838 */
void play_sound_bind(soe_regs r);   /* $8C:82DC */

SOE_ENTRY_DB(dialogue_choice_joypad_cursor_loop, 0x80B15A, 0x8C9E03, 0x9080CE, 0x8CBA48, 0x8CBA1D, 0x908115, 0x8CB9A7, 0x8CB9D9, 0x80858C)

SOE_BIND(dialogue_choice_joypad_cursor_loop, 0x8CB81D, RTL)
{
    uint16_t saved_x;
    uint16_t saved_x_2;
    uint16_t saved_a;
    uint16_t saved_a_2;
    uint16_t saved_x_3;
    uint16_t saved_y;
    uint16_t saved_a_3;
    uint16_t saved_x_4;
    uint16_t saved_y_2;
    uint16_t saved_a_4;
    uint16_t saved_x_5;
    uint16_t saved_y_3;
    uint16_t saved_a_5;
    uint16_t saved_x_6;
    uint16_t saved_y_4;
    uint16_t saved_a_6;
    uint16_t saved_x_7;
    uint16_t saved_y_5;
    uint16_t saved_a_7;
    uint16_t saved_x_8;
    uint16_t saved_y_6;

    SOE_AT(0xB81D);
    ABSI16(r, 0x0036u, r->x) = r->a;
    ABS16(r, JOYPAD_REPEAT_DELAY_ADDR) = 0x000Fu;
    ABS16(r, JOYPAD_REPEAT_RATE_ADDR) = 5u;
    DP16(r, 0x8Eu) = r->y;
    saved_x = r->x;
    r->a = 5u;
    soe_nz16(r, r->a);
    string_length_count_null_terminated_bind(soe_pass(r));
    saved_x_2 = r->x;
    soe_carry(r, true);
    if (r->x != 0) {
        SOE_AT(0xB839);
        r->a = DP16(r, 0x22u);
        saved_a = r->a;
        SOE_PUSH(0xB83B, saved_a);
        r->y = DP16(r, 0x8Eu);
        soe_nz16(r, r->y);
        soe_call_rtl(0x8C9E03u, r);   /* dialogue_format_and_append_line */
        DP16(r, 0x22u) = saved_a;
    }
    SOE_AT(0xB845);
    r->a = 0xA8CBu;
    r->x = 6u;
    soe_nz16(r, r->x);
    sprite_tile_vram_dma_enqueue_bind(soe_pass(r));
    r->x = 0x56C6u;
    r->y = 0x0868u;
    soe_nz16(r, r->y);
    soe_call_rtl(0x9080CEu, r);   /* anim_vm_tick */
    r->x = 0x56C2u;
    r->y = 0x0858u;
    soe_nz16(r, r->y);
    soe_call_rtl(0x9080CEu, r);   /* anim_vm_tick */
    for (;;) {
        SOE_AT_LOOP(0xB863, r);
        r->a = saved_x;
        r->x = saved_x;
        soe_nz16(r, r->x);
        soe_call_rtl(0x8CBA48u, r);   /* ui_window_aspect_ratio_scaled_box_draw */
        r->y = DP16(r, 0x8Eu);
        soe_nz16(r, r->y);
        soe_call_rtl(0x8CBA1Du, r);   /* dialogue_choice_cursor_draw */
        soe_call_rtl(0x8096BBu, r);   /* update_entity_physics */
        oam_finalize_and_blank_unused_bind(soe_pass(r));
        soe_call_rtl(0x8CB63Bu, r);   /* wait_for_vblank_with_engine_tick */
        r->a = ABS16(r, JOYPAD1_HELD_ADDR) & 0xDF00u;
        soe_nz16(r, r->a);
        joypad_button_typematic_repeat_bind(soe_pass(r));
        if (!(r->p & SOE_Z)) {
            SOE_AT(0xB888);
            if ((r->a & 0x0200u) == 0) {
                SOE_AT(0xB8AB);
                if ((r->a & 0x0100u) == 0) {
                    SOE_AT(0xB8CF);
                    if ((r->a & 0x0800u) == 0) {
                        SOE_AT(0xB8F7);
                        if ((r->a & 0x0400u) == 0) {
                            SOE_AT(0xB922);
                            if ((r->a & 0x8000u) == 0) {
                                SOE_AT(0xB95E);
                                if ((r->a & 0x4000u) == 0) {
                                    SOE_AT(0xB985);
                                    soe_bit_imm(r, r->a, 0x1000u);
                                    if ((r->a & 0x1000u) != 0) {
                                        break;
                                    }
                                    SOE_AT(0xB98A);
                                    continue;
                                }
                            } else {
                                SOE_AT(0xB927);
                                r->y = 0x0858u;
                                soe_nz16(r, r->y);
                                soe_call_rtl(0x908115u, r);   /* animation_record_copy_script_pointer */
                                r->x = saved_x;
                                SOE_LOAD(0xB930, r->x);
                                r->x = ABSI16(r, 0x0036u, r->x);
                                SOE_LOAD(0xB934, r->x);
                                r->a = ROM16(0x8CB5F2u + r->x) & 0x00FFu;
                                soe_cmp16(r, r->a, 0x007Fu);
                                if (r->a != 0x007Fu) {
                                    SOE_AT(0xB941);
                                    soe_cmp16(r, r->a, 0x007Eu);
                                    if (r->a == 0x007Eu) {
                                        break;
                                    }
                                    SOE_AT(0xB946);
                                    saved_a_6 = r->a;
                                    SOE_PUSH(0xB946, saved_a_6);
                                    saved_x_7 = r->x;
                                    SOE_PUSH(0xB947, saved_x_7);
                                    saved_y_5 = r->y;
                                    SOE_PUSH(0xB948, saved_y_5);
                                    r->a = 0x0040u;
                                    soe_nz16(r, r->a);
                                    play_sound_bind(soe_pass(r));
                                    r->a = saved_a_6;
                                    r->x = saved_x_2;
                                    r->y = DP16(r, 0x8Eu);
                                    soe_nz16(r, r->x);
                                    soe_call_rtl(0x8CB9A7u, r);   /* dialogue_choice_character_append */
                                    saved_x_2 = r->x;
                                    continue;
                                }
                            }
                            SOE_AT(0xB963);
                            saved_a_7 = r->a;
                            SOE_PUSH(0xB963, saved_a_7);
                            saved_x_8 = r->x;
                            SOE_PUSH(0xB964, saved_x_8);
                            saved_y_6 = r->y;
                            SOE_PUSH(0xB965, saved_y_6);
                            r->a = 0x003Fu;
                            soe_nz16(r, r->a);
                            play_sound_bind(soe_pass(r));
                            r->a = saved_a_7;
                            r->x = saved_x_8;
                            r->y = 0x0858u;
                            soe_nz16(r, r->y);
                            soe_call_rtl(0x908115u, r);   /* animation_record_copy_script_pointer */
                            r->y = saved_x_2;
                            soe_nz16(r, r->y);
                            if (r->y != 0) {
                                SOE_AT(0xB97A);
                                r->x = DP16(r, 0x8Eu);
                                r->y--;
                                soe_nz16(r, r->x);
                                soe_call_rtl(0x8CB9D9u, r);   /* dialogue_choice_backspace_or_erase_glyph */
                            }
                            SOE_AT(0xB981);
                            saved_x_2 = r->y;
                            SOE_PUSH(0xB981, saved_x_2);
                        } else {
                            SOE_AT(0xB8FC);
                            saved_a_5 = r->a;
                            SOE_PUSH(0xB8FC, saved_a_5);
                            saved_x_6 = r->x;
                            SOE_PUSH(0xB8FD, saved_x_6);
                            saved_y_4 = r->y;
                            SOE_PUSH(0xB8FE, saved_y_4);
                            r->a = 3u;
                            soe_nz16(r, r->a);
                            play_sound_bind(soe_pass(r));
                            r->x = saved_x;
                            SOE_LOAD(0xB90B, r->x);
                            soe_carry(r, false);
                            r->a = soe_adc16(r, ABSI16(r, 0x0036u, r->x), ABSI16(r, 0x002Eu, r->x));
                            r->y = saved_y_4;
                            soe_cmp16(r, r->a, ABSI16(r, 0x0030u, r->x));
                            if ((int16_t)(r->a - ABSI16(r, 0x0030u, r->x)) >= 0) {
                                SOE_AT(0xB918);
                                soe_carry(r, true);
                                r->a = soe_sbc16(r, r->a, ABSI16(r, 0x0030u, r->x));
                            }
                            SOE_AT(0xB91C);
                            ABSI16(r, 0x0036u, r->x) = r->a;
                        }
                    } else {
                        SOE_AT(0xB8D4);
                        saved_a_4 = r->a;
                        SOE_PUSH(0xB8D4, saved_a_4);
                        saved_x_5 = r->x;
                        SOE_PUSH(0xB8D5, saved_x_5);
                        saved_y_3 = r->y;
                        SOE_PUSH(0xB8D6, saved_y_3);
                        r->a = 3u;
                        soe_nz16(r, r->a);
                        play_sound_bind(soe_pass(r));
                        r->x = saved_x;
                        SOE_LOAD(0xB8E3, r->x);
                        soe_carry(r, true);
                        r->a = soe_sbc16(r, ABSI16(r, 0x0036u, r->x), ABSI16(r, 0x002Eu, r->x));
                        r->y = saved_y_3;
                        if (r->p & SOE_N) {
                            SOE_AT(0xB8ED);
                            soe_carry(r, false);
                            r->a = soe_adc16(r, r->a, ABSI16(r, 0x0030u, r->x));
                        }
                        SOE_AT(0xB8F1);
                        ABSI16(r, 0x0036u, r->x) = r->a;
                    }
                } else {
                    SOE_AT(0xB8B0);
                    saved_a_3 = r->a;
                    SOE_PUSH(0xB8B0, saved_a_3);
                    saved_x_4 = r->x;
                    SOE_PUSH(0xB8B1, saved_x_4);
                    saved_y_2 = r->y;
                    SOE_PUSH(0xB8B2, saved_y_2);
                    r->a = 3u;
                    soe_nz16(r, r->a);
                    play_sound_bind(soe_pass(r));
                    r->x = saved_x;
                    SOE_LOAD(0xB8BF, r->x);
                    r->a = (uint16_t)(ABSI16(r, 0x0036u, r->x) + 1u);
                    r->y = saved_y_2;
                    soe_cmp16(r, r->a, 0x0048u);
                    if ((int16_t)(r->a - 0x0048u) >= 0) {
                        SOE_AT(0xB8C9);
                        r->a = r->d;
                        soe_nz16(r, r->a);
                    }
                    SOE_AT(0xB8CA);
                    ABSI16(r, 0x0036u, r->x) = r->a;
                }
            } else {
                SOE_AT(0xB88D);
                saved_a_2 = r->a;
                SOE_PUSH(0xB88D, saved_a_2);
                saved_x_3 = r->x;
                SOE_PUSH(0xB88E, saved_x_3);
                saved_y = r->y;
                SOE_PUSH(0xB88F, saved_y);
                r->a = 3u;
                soe_nz16(r, r->a);
                play_sound_bind(soe_pass(r));
                r->x = saved_x;
                SOE_LOAD(0xB89C, r->x);
                r->a = (uint16_t)(ABSI16(r, 0x0036u, r->x) - 1u);
                r->y = saved_y;
                soe_nz16(r, r->a);
                if ((int16_t)r->a < 0) {
                    SOE_AT(0xB8A3);
                    r->a = 0x0047u;
                    soe_nz16(r, r->a);
                }
                SOE_AT(0xB8A6);
                ABSI16(r, 0x0036u, r->x) = r->a;
            }
        }
    }
    SOE_AT(0xB98D);
    r->a = 0x0012u;
    soe_nz16(r, r->a);
    play_sound_bind(soe_pass(r));
    r->x = saved_x_2;
    r->y = saved_x;
    soe_nz16(r, r->y);
    oam_finalize_and_blank_unused_bind(soe_pass(r));
    soe_call_rtl(0x80858Cu, r);   /* wait_for_nmi */
    oam_finalize_and_blank_unused_bind(soe_pass(r));
    soe_call_rtl(0x80858Cu, r);   /* wait_for_nmi */
}
