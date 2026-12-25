/*
 * $8D:D8D9 sub_8DD8D9, RTL, 16-bit A, 16-bit X and Y.
 * CDL subroutine.
 *
 * CDL-identified subroutine entry point in ROM at $8D:D8D9.
 *
 * Drafted from the asm by tools/c-to-rom/draft.mts; the description is the knowledge entry's (confirmed).
 */
#include "soe.h"
#include "soe_ram.h"

void sprite_tile_vram_dma_enqueue_bind(soe_regs r);   /* $90:CFB8 */
void oam_finalize_and_blank_unused_bind(soe_regs r);   /* $80:8FEE */
void joypad_button_typematic_repeat_bind(soe_regs r);   /* $80:8838 */
void play_sound_bind(soe_regs r);   /* $8C:82DC */

SOE_ENTRY_DB(sub_8DD8D9, 0x8CAFD0)

SOE_BIND(sub_8DD8D9, 0x8DD8D9, RTL)
{
    uint16_t saved_a;
    uint16_t saved_x;
    uint16_t saved_y;

    SOE_AT(0xD8D9);
    ABS16(r, JOYPAD_REPEAT_DELAY_ADDR) = 0x000Fu;
    ABS16(r, JOYPAD_REPEAT_RATE_ADDR) = 5u;
    r->a = 0xA98Bu;
    r->x = 8u;
    soe_nz16(r, r->x);
    sprite_tile_vram_dma_enqueue_bind(soe_pass(r));
    r->a = ABS16(r, VALID_SAVE_SLOTS_MASK_ADDR) & 0x000Fu;
    soe_nz16(r, r->a);
    if (r->a != 0) {
        SOE_AT(0xD8F7);
        r->a = LONG16(0x306001u) & 7u;
        soe_nz16(r, r->a);
    }
    SOE_AT(0xD8FE);
    ABS16(r, ACTIVE_SAVE_SLOT_ADDR) = r->a;
    soe_call_rtl(0x8DD475u, r);   /* shop_menu_render_price_digits */
    soe_call_rtl(0x8CAFD0u, r);   /* dialogue_window_vram_blit_fullscreen */
    do {
        SOE_AT_LOOP(0xD909, r);
        soe_call_rtl(0x8DD932u, r);   /* equip_menu_draw_armor_header_icon */
        oam_finalize_and_blank_unused_bind(soe_pass(r));
        soe_call_rtl(0x8CB63Bu, r);   /* wait_for_vblank_with_engine_tick */
        r->a = ABS16(r, JOYPAD1_HELD_ADDR) & 0xD000u;
        soe_nz16(r, r->a);
        joypad_button_typematic_repeat_bind(soe_pass(r));
        soe_bit_imm(r, r->a, 0xD000u);
    } while ((r->a & 0xD000u) == 0);
    SOE_AT(0xD924);
    saved_a = r->a;
    SOE_PUSH(0xD924, saved_a);
    saved_x = r->x;
    SOE_PUSH(0xD925, saved_x);
    saved_y = r->y;
    SOE_PUSH(0xD926, saved_y);
    r->a = 0x0012u;
    soe_nz16(r, r->a);
    play_sound_bind(soe_pass(r));
    r->a = saved_a;
    r->x = saved_x;
    r->y = saved_y;
    soe_nz16(r, r->a);
}
