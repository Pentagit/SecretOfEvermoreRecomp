/*
 * $8D:C233 sub_8DC233, RTL, 16-bit A, 16-bit X and Y.
 * CDL subroutine.
 *
 * CDL-identified subroutine entry point in ROM at $8D:C233.
 *
 * Drafted from the asm by tools/c-to-rom/draft.mts; the description is the knowledge entry's (confirmed).
 */
#include "soe.h"
#include "soe_ram.h"

void sprite_tile_vram_dma_enqueue_bind(soe_regs r);   /* $90:CFB8 */
void oam_finalize_and_blank_unused_bind(soe_regs r);   /* $80:8FEE */
void joypad_acknowledge_or_clear_buttons_bind(soe_regs r);   /* $80:8597 */

SOE_ENTRY_DB(sub_8DC233, 0x8DC321, 0x8DC803)

SOE_BIND(sub_8DC233, 0x8DC233, RTL)
{
    SOE_AT(0xC233);
    ABS16(r, JOYPAD_REPEAT_DELAY_ADDR) = 0x000Fu;
    ABS16(r, JOYPAD_REPEAT_RATE_ADDR) = 5u;
    r->a = 0xAA4Bu;
    r->x = 6u;
    soe_nz16(r, r->x);
    sprite_tile_vram_dma_enqueue_bind(soe_pass(r));
    r->a = 0xA98Bu;
    r->x = 0x000Au;
    soe_nz16(r, r->x);
    sprite_tile_vram_dma_enqueue_bind(soe_pass(r));
    DP16(r, 0x24u) = 0x00C4u;
    ABS16(r, RING_MENU_CALLER_CHAR_INDEX_ADDR) = 0u;
    ABS16(r, ALCHEMY_MENU_ACTIVE_FORMULA_ADDR) = 0xFFFFu;
    r->a = 0xFFFFu;
    soe_nz16(r, r->a);
    do {
        SOE_AT_LOOP(0xC261, r);
        soe_call_rts(0x8DC2BFu, r);   /* options_menu_controller_cursor_icon_draw */
        soe_call_rtl(0x8DC2A2u, r);   /* dialogue_menu_draw_page_header_icon */
        oam_finalize_and_blank_unused_bind(soe_pass(r));
        soe_call_rtl(0x8CB63Bu, r);   /* wait_for_vblank_with_engine_tick */
        r->a = ABS16(r, JOYPAD1_HELD_ADDR) & 0xD0F0u;
        soe_nz16(r, r->a);
    } while (r->a == 0);
    SOE_AT(0xC278);
    joypad_acknowledge_or_clear_buttons_bind(soe_pass(r));
    soe_bit_imm(r, r->a, 0x0030u);
    if ((r->a & 0x0030u) == 0) {
        SOE_AT(0xC2A1);
        return;
    }
    SOE_AT(0xC281);
    soe_call_rtl(0x8EE56Au, r);   /* menu_open_delay_frames_and_input_flush */
    oam_finalize_and_blank_unused_bind(soe_pass(r));
    soe_call_rtl(0x8CB63Bu, r);   /* wait_for_vblank_with_engine_tick */
    soe_call_rtl(0x8CAF23u, r);   /* dialogue_window_flush_to_vram */
    soe_call_rtl(0x8DC321u, r);   /* options_menu_controller_mapping_card_render */
    ABS16(r, JOYPAD1_TRIGGERED_ADDR) = 0u;
    ABS16(r, AUDIO_TARGET_VOLUME_ADDR) = 0x800Fu;
    r->a = 0x800Fu;
    soe_nz16(r, r->a);
    soe_call_rtl(0x8DC803u, r);   /* options_menu_selection_loop */
}
