/*
 * $8D:DF07 save_menu_yes_no_confirmation_prompt, RTL, 16-bit A, 16-bit X and Y.
 * Save menu Yes/No confirmation dialog prompt loop.
 *
 * Interactive modal prompt confirming whether to overwrite an existing save slot or load a selected save file. Toggles
 * cursor state between Yes (0) and No (2) and returns carry set on affirmative confirmation.
 *
 * Drafted from the asm by tools/c-to-rom/draft.mts; the description is the knowledge entry's (likely).
 */
#include "soe.h"
#include "soe_ram.h"

void sprite_tile_vram_dma_enqueue_bind(soe_regs r);   /* $90:CFB8 */
void oam_finalize_and_blank_unused_bind(soe_regs r);   /* $80:8FEE */
void joypad_acknowledge_or_clear_buttons_bind(soe_regs r);   /* $80:8597 */
void play_sound_bind(soe_regs r);   /* $8C:82DC */

SOE_BIND(save_menu_yes_no_confirmation_prompt, 0x8DDF07, RTL)
{
    uint16_t saved_a;
    uint16_t saved_x;
    uint16_t saved_y;
    uint16_t saved_a_2;
    uint16_t saved_x_2;
    uint16_t saved_y_2;

    SOE_AT(0xDF07);
    ABS16(r, SAVE_PROMPT_YES_NO_SELECTION_ADDR) = 0u;
    ABS16(r, JOYPAD_REPEAT_DELAY_ADDR) = 0x000Fu;
    ABS16(r, JOYPAD_REPEAT_RATE_ADDR) = 5u;
    r->a = 0xAA6Bu;
    r->x = 0u;
    soe_nz16(r, r->x);
    sprite_tile_vram_dma_enqueue_bind(soe_pass(r));
    r->a = 0xAACBu;
    r->x = 2u;
    soe_nz16(r, r->x);
    sprite_tile_vram_dma_enqueue_bind(soe_pass(r));
    r->a = 0xAD0Bu;
    r->x = 4u;
    soe_nz16(r, r->x);
    sprite_tile_vram_dma_enqueue_bind(soe_pass(r));
    r->x = ABS16(r, ACTIVE_SAVE_SLOT_ADDR);
    SOE_LOAD(0xDF34, r->x);
    r->x = ROM16(0xC4599Au + r->x);
    SOE_LOAD(0xDF3B, r->x);
    r->x = LONG16(0x3002E7u + r->x);
    SOE_LOAD(0xDF40, r->x);
    r->a = ROM16(0x8DDFADu + r->x);
    r->x = 6u;
    soe_nz16(r, r->x);
    sprite_tile_vram_dma_enqueue_bind(soe_pass(r));
    for (;;) {
        SOE_AT_LOOP(0xDF4C, r);
        soe_call_rtl(0x8DDFBBu, r);   /* status_menu_draw_weapon_level_icons */
        soe_call_rtl(0x8DE020u, r);   /* save_menu_yes_no_cursor_highlight_draw */
        soe_call_rtl(0x8DE083u, r);   /* status_menu_draw_selection_cursor */
        oam_finalize_and_blank_unused_bind(soe_pass(r));
        soe_call_rtl(0x8CB63Bu, r);   /* wait_for_vblank_with_engine_tick */
        r->a = ABS16(r, JOYPAD1_HELD_ADDR) & 0xCF00u;
        soe_nz16(r, r->a);
        if (r->a != 0) {
            SOE_AT(0xDF68);
            joypad_acknowledge_or_clear_buttons_bind(soe_pass(r));
            if ((r->a & 0x0F00u) == 0) {
                SOE_AT(0xDF8A);
                if ((r->a & 0x8000u) != 0) {
                    break;
                }
                SOE_AT(0xDFA3);
                soe_bit_imm(r, r->a, 0x4000u);
                if ((r->a & 0x4000u) != 0) {
                    SOE_AT(0xDFAB);
                    soe_carry(r, false);
                    return;
                }
                SOE_AT(0xDFA8);
            } else {
                SOE_AT(0xDF71);
                saved_a = r->a;
                SOE_PUSH(0xDF71, saved_a);
                saved_x = r->x;
                SOE_PUSH(0xDF72, saved_x);
                saved_y = r->y;
                SOE_PUSH(0xDF73, saved_y);
                r->a = 3u;
                soe_nz16(r, r->a);
                play_sound_bind(soe_pass(r));
                r->a = ABS16(r, SAVE_PROMPT_YES_NO_SELECTION_ADDR) ^ 2u;
                ABS16(r, SAVE_PROMPT_YES_NO_SELECTION_ADDR) = r->a;
                r->x = saved_x;
                r->y = saved_y;
                soe_nz16(r, r->a);
            }
        }
    }
    SOE_AT(0xDF8F);
    r->a = ABS16(r, SAVE_PROMPT_YES_NO_SELECTION_ADDR);
    soe_nz16(r, r->a);
    if (r->a != 0) {
        SOE_AT(0xDFAB);
        soe_carry(r, false);
        return;
    }
    SOE_AT(0xDF94);
    saved_a_2 = r->a;
    SOE_PUSH(0xDF94, saved_a_2);
    saved_x_2 = r->x;
    SOE_PUSH(0xDF95, saved_x_2);
    saved_y_2 = r->y;
    SOE_PUSH(0xDF96, saved_y_2);
    r->a = 0x0012u;
    soe_nz16(r, r->a);
    play_sound_bind(soe_pass(r));
    r->a = saved_a_2;
    r->x = saved_x_2;
    r->y = saved_y_2;
    soe_nz16(r, r->a);
    soe_carry(r, true);
}
