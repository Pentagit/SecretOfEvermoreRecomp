/*
 * $8C:A7C6 dialogue_text_typewriter_render_and_input_wait, RTL, 16-bit A, 16-bit X and Y.
 * Dialogue typewriter stream render and input advance wait loop.
 *
 * Core typewriter dialogue printing routine. Decodes text glyphs, renders bitmap characters into the dialogue box
 * buffer, plays character click audio effects, and waits for player button confirmation.
 *
 * Drafted from the asm by tools/c-to-rom/draft.mts; the description is the knowledge entry's (likely).
 */
#include "soe.h"
#include "soe_ram.h"

#define RDMPYL      0x4216u
#define WRMPYA      0x4202u

void joypad_button_typematic_repeat_bind(soe_regs r);   /* $80:8838 */
void play_sound_bind(soe_regs r);   /* $8C:82DC */
void joypad_acknowledge_or_clear_buttons_bind(soe_regs r);   /* $80:8597 */

SOE_ENTRY_DB(dialogue_text_typewriter_render_and_input_wait, 0x8CA5A2, 0x8EE41E, 0x8CA928)

SOE_BIND(dialogue_text_typewriter_render_and_input_wait, 0x8CA7C6, RTL)
{
    uint16_t pulled;
    uint16_t io_value;
    uint16_t saved_x;
    uint16_t saved_a;
    uint16_t saved_word;
    uint16_t saved_word_2;
    uint16_t saved_a_2;
    uint16_t saved_x_2;
    uint16_t saved_y;
    uint16_t saved_a_3;
    uint16_t io_value_2;
    uint16_t saved_a_4;
    uint16_t saved_x_3;
    uint16_t saved_y_2;
    uint16_t saved_a_5;
    uint16_t io_value_4;
    uint16_t saved_a_6;
    uint16_t saved_x_4;
    uint16_t saved_y_3;
    uint16_t saved_a_7;

    SOE_AT(0xA7C6);
    r->x = ABS16(r, DIALOGUE_TOKEN_CALL_DEPTH_ADDR);
    if (r->x != 0) {
        SOE_AT(0xA7CE);
        DP16(r, 0x8Eu) = r->y;
        ABS16(r, JOYPAD_REPEAT_DELAY_ADDR) = 0x000Fu;
        ABS16(r, JOYPAD_REPEAT_RATE_ADDR) = 5u;
        DP16(r, 0x02u) = r->a;
        soe_db_write16(r, WRMPYA, r->a | 0x0400u);
        io_value = soe_db_read16(r, RDMPYL);
        soe_carry(r, false);
        r->a = soe_adc16(r, 4u, io_value);
        r->x = r->a;
        soe_nz16(r, r->x);
        for (;;) {
            SOE_AT_LOOP(0xA7EC, r);
            DP16(r, 0x48u) = ABSI16(r, DIALOGUE_TOKEN_CALL_DEPTH_ADDR, r->x) & 0x00FFu;
            DP16(r, 0x46u) = ABSI16(r, DIALOGUE_TOKEN_CALL_DEPTH_ADDR, r->x) >> 8;
            saved_x = r->x;
            SOE_PUSH(0xA7FD, saved_x);
            saved_a = DP16(r, 0x02u);
            SOE_PUSH(0xA800, saved_a);
            r->a = ABSI16(r, DIALOGUE_CTRL_STATE_ADDR, r->x);
            r->y = DP16(r, 0x8Eu);
            soe_nz16(r, r->y);
            soe_call_rtl(0x8CA5A2u, r);   /* font_glyph_bitmap_blit */
            do {
                SOE_AT_LOOP(0xA80A, r);
                saved_word = DP16(r, 0x22u);
                SOE_PUSH(0xA80A, saved_word);
                saved_word_2 = DP16(r, 0x24u);
                SOE_PUSH(0xA80C, saved_word_2);
                soe_call_rtl(0x8EE41Eu, r);   /* per_frame_field_tick */
                DP16(r, 0x24u) = saved_word_2;
                DP16(r, 0x22u) = saved_word;
                r->a = ABS16(r, JOYPAD1_HELD_ADDR) & 0xDF00u;
                soe_nz16(r, r->a);
                joypad_button_typematic_repeat_bind(soe_pass(r));
            } while (r->p & SOE_Z);
            SOE_AT(0xA824);
            DP16(r, 0x02u) = saved_a;
            r->x = saved_x;
            r->p = (uint8_t)((r->p & ~SOE_N) | ((int16_t)r->x < 0 ? SOE_N : 0));
            if ((r->a & 0x0A00u) == 0) {
                SOE_AT(0xA880);
                if ((r->a & 0x0500u) == 0) {
                    SOE_AT(0xA8DA);
                    soe_bit_imm(r, r->a, 0x4000u);
                    if ((r->a & 0x4000u) != 0) {
                        break;
                    }
                    SOE_AT(0xA8EB);
                    soe_bit_imm(r, r->a, 0x8000u);
                    if ((r->a & 0x8000u) != 0) {
                        goto at_A8F3;
                    }
                    SOE_AT(0xA8F0);
                } else {
                    SOE_AT(0xA885);
                    saved_a_4 = r->a;
                    SOE_PUSH(0xA885, saved_a_4);
                    saved_x_3 = r->x;
                    SOE_PUSH(0xA886, saved_x_3);
                    saved_y_2 = r->y;
                    SOE_PUSH(0xA887, saved_y_2);
                    r->a = 3u;
                    soe_nz16(r, r->a);
                    play_sound_bind(soe_pass(r));
                    r->a = (uint16_t)(DP16(r, 0x02u) + 1u);
                    r->x = saved_x_3;
                    r->y = saved_y_2;
                    soe_cmp16(r, r->a, ABS16(r, DIALOGUE_TOKEN_CALL_DEPTH_ADDR));
                    if ((int16_t)(r->a - ABS16(r, DIALOGUE_TOKEN_CALL_DEPTH_ADDR)) >= 0) {
                        SOE_AT(0xA89A);
                        r->a = ABS16(r, DIALOGUE_CTRL_STATE_ADDR);
                        if ((r->a & 2u) == 0) {
                            SOE_AT(0xA8AA);
                            r->a = 0u;
                        } else {
                            SOE_AT(0xA8A2);
                            ABS16(r, DIALOGUE_TOKEN_CALL_DEPTH_ADDR) = 0u;
                            r->a = 0xFFFEu;
                            soe_nz16(r, r->a);
                            soe_carry(r, false);
                            return;
                        }
                    }
                    SOE_AT(0xA8AD);
                    saved_a_5 = r->a;
                    SOE_PUSH(0xA8AD, saved_a_5);
                    DP16(r, 0x48u) = ABSI16(r, DIALOGUE_TOKEN_CALL_DEPTH_ADDR, r->x) & 0x00FFu;
                    DP16(r, 0x46u) = ABSI16(r, DIALOGUE_TOKEN_CALL_DEPTH_ADDR, r->x) >> 8;
                    r->a = ABSI16(r, DIALOGUE_CTRL_STATE_ADDR, r->x);
                    soe_nz16(r, r->a);
                    soe_call_rtl(0x8CA928u, r);   /* dialogue_glyph_decode_and_width_lookup */
                    DP16(r, 0x02u) = saved_a_5;
                    soe_db_write16(r, WRMPYA, saved_a_5 | 0x0400u);
                    io_value_4 = soe_db_read16(r, RDMPYL);
                    soe_carry(r, false);
                    r->a = soe_adc16(r, 4u, io_value_4);
                    r->x = r->a;
                    soe_nz16(r, r->x);
                }
            } else {
                SOE_AT(0xA82D);
                saved_a_2 = r->a;
                SOE_PUSH(0xA82D, saved_a_2);
                saved_x_2 = r->x;
                SOE_PUSH(0xA82E, saved_x_2);
                saved_y = r->y;
                SOE_PUSH(0xA82F, saved_y);
                r->a = 3u;
                soe_nz16(r, r->a);
                play_sound_bind(soe_pass(r));
                r->a = (uint16_t)(DP16(r, 0x02u) - 1u);
                r->x = saved_x_2;
                r->y = saved_y;
                if ((int16_t)r->a < 0) {
                    SOE_AT(0xA83F);
                    r->a = ABS16(r, DIALOGUE_CTRL_STATE_ADDR);
                    if ((r->a & 2u) == 0) {
                        SOE_AT(0xA84F);
                        r->a = (uint16_t)(ABS16(r, DIALOGUE_TOKEN_CALL_DEPTH_ADDR) - 1u);
                    } else {
                        SOE_AT(0xA847);
                        ABS16(r, DIALOGUE_TOKEN_CALL_DEPTH_ADDR) = 0u;
                        r->a = 0xFFFFu;
                        soe_nz16(r, r->a);
                        soe_carry(r, false);
                        return;
                    }
                }
                SOE_AT(0xA853);
                saved_a_3 = r->a;
                SOE_PUSH(0xA853, saved_a_3);
                DP16(r, 0x48u) = ABSI16(r, DIALOGUE_TOKEN_CALL_DEPTH_ADDR, r->x) & 0x00FFu;
                DP16(r, 0x46u) = ABSI16(r, DIALOGUE_TOKEN_CALL_DEPTH_ADDR, r->x) >> 8;
                r->a = ABSI16(r, DIALOGUE_CTRL_STATE_ADDR, r->x);
                soe_nz16(r, r->a);
                soe_call_rtl(0x8CA928u, r);   /* dialogue_glyph_decode_and_width_lookup */
                DP16(r, 0x02u) = saved_a_3;
                soe_db_write16(r, WRMPYA, saved_a_3 | 0x0400u);
                io_value_2 = soe_db_read16(r, RDMPYL);
                soe_carry(r, false);
                r->a = soe_adc16(r, 4u, io_value_2);
                r->x = r->a;
                soe_nz16(r, r->x);
            }
        }
        SOE_AT(0xA8DF);
        joypad_acknowledge_or_clear_buttons_bind(soe_pass(r));
        ABS16(r, DIALOGUE_TOKEN_CALL_DEPTH_ADDR) = 0u;
        r->a = 0xFFFFu;
        soe_nz16(r, r->a);
        soe_carry(r, true);
        return;
    at_A8F3:
        SOE_AT(0xA8F3);
        saved_a_6 = r->a;
        SOE_PUSH(0xA8F3, saved_a_6);
        saved_x_4 = r->x;
        SOE_PUSH(0xA8F4, saved_x_4);
        saved_y_3 = r->y;
        SOE_PUSH(0xA8F5, saved_y_3);
        r->a = 0x0012u;
        soe_nz16(r, r->a);
        play_sound_bind(soe_pass(r));
        r->a = 0xFFF0u;
        r->x = saved_x_4;
        r->y = saved_y_3;
        soe_nz16(r, r->a);
        joypad_acknowledge_or_clear_buttons_bind(soe_pass(r));
        DP16(r, 0x48u) = ABSI16(r, DIALOGUE_TOKEN_CALL_DEPTH_ADDR, r->x) & 0x00FFu;
        DP16(r, 0x46u) = ABSI16(r, DIALOGUE_TOKEN_CALL_DEPTH_ADDR, r->x) >> 8;
        saved_a_7 = DP16(r, 0x02u);
        SOE_PUSH(0xA91A, saved_a_7);
        r->a = ABSI16(r, DIALOGUE_CTRL_STATE_ADDR, r->x);
        soe_nz16(r, r->a);
        soe_call_rtl(0x8CA928u, r);   /* dialogue_glyph_decode_and_width_lookup */
        SOE_AT(0xA922);
        ABS16(r, DIALOGUE_TOKEN_CALL_DEPTH_ADDR) = 0u;
        r->a = saved_a_7;
        soe_nz16(r, r->a);
        soe_carry(r, false);
        return;
    }
    SOE_AT(0xA7CB);
    SOE_AT(0xA922);
    pulled = soe_pull16(0x8CA922u);
    ABS16(r, DIALOGUE_TOKEN_CALL_DEPTH_ADDR) = 0u;
    r->a = pulled;
    soe_nz16(r, r->a);
    soe_carry(r, false);
}
