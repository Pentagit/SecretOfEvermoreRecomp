/*
 * $8C:BE28 pause_menu_loop, RTL, 16-bit A, 16-bit X and Y.
 * In-game pause menu loop.
 *
 * Handles the in-game pause menu display, icon rendering, and joypad unpause listening loop.
 *
 * Drafted from the asm by tools/c-to-rom/draft.mts; the description is the knowledge entry's (likely).
 */
#include "soe.h"
#include "soe_ram.h"

void sprite_tile_vram_dma_enqueue_bind(soe_regs r);   /* $90:CFB8 */
void oam_finalize_and_blank_unused_bind(soe_regs r);   /* $80:8FEE */
void joypad_acknowledge_or_clear_buttons_bind(soe_regs r);   /* $80:8597 */

SOE_ENTRY_DB(pause_menu_loop, 0x8CC3F8, 0x8CBF01, 0x8CC16C)

SOE_BIND(pause_menu_loop, 0x8CBE28, RTL)
{
    SOE_AT(0xBE28);
    ABS16(r, JOYPAD_REPEAT_DELAY_ADDR) = 0x000Fu;
    ABS16(r, JOYPAD_REPEAT_RATE_ADDR) = 5u;
    r->a = 0xAB0Bu;
    r->x = 0u;
    soe_nz16(r, r->x);
    sprite_tile_vram_dma_enqueue_bind(soe_pass(r));
    r->a = 0xA98Bu;
    r->x = 2u;
    soe_nz16(r, r->x);
    sprite_tile_vram_dma_enqueue_bind(soe_pass(r));
    for (;;) {
        SOE_AT_LOOP(0xBE48, r);
        soe_call_rtl(0x8CBEB8u, r);   /* dialogue_window_render_item_list_sprites */
        soe_call_rtl(0x8CC3F8u, r);   /* count_quest_progress_flags */
        if (!(r->p & SOE_Z)) {
            SOE_AT(0xBE52);
            soe_call_rtl(0x8CBE9Bu, r);   /* shop_menu_draw_title_header_icon */
        }
        SOE_AT(0xBE56);
        oam_finalize_and_blank_unused_bind(soe_pass(r));
        soe_call_rtl(0x8CB63Bu, r);   /* wait_for_vblank_with_engine_tick */
        r->a = ABS16(r, JOYPAD1_HELD_ADDR) & 0x5010u;
        soe_nz16(r, r->a);
        if (r->a != 0) {
            SOE_AT(0xBE66);
            joypad_acknowledge_or_clear_buttons_bind(soe_pass(r));
            soe_bit_imm(r, r->a, 0x0010u);
            if ((r->a & 0x0010u) != 0) {
                SOE_AT(0xBE6F);
                soe_call_rtl(0x8CC3F8u, r);   /* count_quest_progress_flags */
                if (!(r->p & SOE_Z)) {
                    break;
                }
            }
            SOE_AT(0xBE95);
            soe_bit_imm(r, r->a, 0x5000u);
            if ((r->a & 0x5000u) != 0) {
                goto at_BE9A;
            }
        }
    }
    SOE_AT(0xBE75);
    soe_call_rtl(0x8EE56Au, r);   /* menu_open_delay_frames_and_input_flush */
    oam_finalize_and_blank_unused_bind(soe_pass(r));
    soe_call_rtl(0x8CB63Bu, r);   /* wait_for_vblank_with_engine_tick */
    soe_call_rtl(0x8CAF23u, r);   /* dialogue_window_flush_to_vram */
    soe_call_rtl(0x8CBF01u, r);   /* pause_menu_sound_and_options_window_formatter */
    ABS16(r, JOYPAD1_TRIGGERED_ADDR) = 0u;
    ABS16(r, AUDIO_TARGET_VOLUME_ADDR) = 0x800Fu;
    r->a = 0x800Fu;
    soe_nz16(r, r->a);
    soe_call_rtl(0x8CC16Cu, r);   /* sub_8CC16C */
    return;
at_BE9A:
    SOE_AT(0xBE9A);
}
