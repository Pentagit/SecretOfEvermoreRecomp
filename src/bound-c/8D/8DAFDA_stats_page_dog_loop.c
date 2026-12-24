/*
 * $8D:AFDA stats_page_dog_loop, RTL, 16-bit A, 16-bit X and Y.
 * Stats page: the Dog's, its drawing and buttons.
 *
 * Runs while the Dog's stats page is up: the collar's icon and a bar per stat. R changes to the Boy's page
 * (`stats_page_boy_loop`), Y or Start returns to whoever opened it.
 *
 * Drafted from the asm by tools/c-to-rom/draft.mts; the description is the knowledge entry's (confirmed).
 */
#include "soe.h"
#include "soe_ram.h"

void sprite_tile_vram_dma_enqueue_bind(soe_regs r);   /* $90:CFB8 */
void anim_record_init_from_script_ref_bind(soe_regs r);   /* $90:817B */
void alchemy_target_cursor_draw_bind(soe_regs r);   /* $8D:B1B5 */
void oam_finalize_and_blank_unused_bind(soe_regs r);   /* $80:8FEE */
void joypad_acknowledge_or_clear_buttons_bind(soe_regs r);   /* $80:8597 */

SOE_ENTRY_DB(stats_page_dog_loop, 0x90817B, 0x9080D2, 0x9081BD, 0x8DA0E9, 0x8DA6F6)

SOE_BIND(stats_page_dog_loop, 0x8DAFDA, RTL)
{
    SOE_AT(0xAFDA);
    r->a = 0xAAABu;
    r->x = 0x000Au;
    soe_nz16(r, r->x);
    sprite_tile_vram_dma_enqueue_bind(soe_pass(r));
    r->a = 0xAACBu;
    r->x = 8u;
    soe_nz16(r, r->x);
    sprite_tile_vram_dma_enqueue_bind(soe_pass(r));
    r->a = 0xC3ABu;
    r->x = 4u;
    soe_nz16(r, r->x);
    sprite_tile_vram_dma_enqueue_bind(soe_pass(r));
    r->a = 0xA98Bu;
    r->x = 6u;
    soe_nz16(r, r->x);
    sprite_tile_vram_dma_enqueue_bind(soe_pass(r));
    ABSI16(r, 0x0016u, 0x0D63u) = 0x008Du;
    ABSI16(r, 0x0014u, 0x0D63u) = 0x0078u;
    ABSI16(r, 0x0012u, 0x0D63u) = 0x00FFu;
    ABSI16(r, 0x000Cu, 0x0D63u) = 0x000Au;
    r->a = 0x000Au;
    r->x = 0x56DEu;
    r->y = 0x0D63u;
    soe_nz16(r, r->x);
    anim_record_init_from_script_ref_bind(soe_pass(r));
    ABSI16(r, 0x0016u, 0x0D7Bu) = 0x0098u;
    ABSI16(r, 0x0014u, 0x0D7Bu) = 0x0078u;
    ABSI16(r, 0x0012u, 0x0D7Bu) = 0x00C7u;
    ABSI16(r, 0x000Cu, 0x0D7Bu) = 0x000Au;
    r->a = 0x000Au;
    r->x = 0x56DEu;
    r->y = 0x0D7Bu;
    soe_nz16(r, r->x);
    anim_record_init_from_script_ref_bind(soe_pass(r));
    ABSI16(r, 0x0016u, 0x0DC3u) = 0x00A3u;
    ABSI16(r, 0x0014u, 0x0DC3u) = 0x0078u;
    ABSI16(r, 0x0012u, 0x0DC3u) = 0x0063u;
    ABSI16(r, 0x000Cu, 0x0DC3u) = 0x000Au;
    r->a = 0x000Au;
    r->x = 0x56DEu;
    r->y = 0x0DC3u;
    soe_nz16(r, r->x);
    anim_record_init_from_script_ref_bind(soe_pass(r));
    ABSI16(r, 0x0016u, 0x0DABu) = 0x00AEu;
    ABSI16(r, 0x0014u, 0x0DABu) = 0x0078u;
    ABSI16(r, 0x0012u, 0x0DABu) = 0x0064u;
    ABSI16(r, 0x000Cu, 0x0DABu) = 0x000Au;
    r->a = 0x000Au;
    r->x = 0x56DEu;
    r->y = 0x0DABu;
    soe_nz16(r, r->x);
    anim_record_init_from_script_ref_bind(soe_pass(r));
    ABSI16(r, 0x0016u, 0x0D93u) = 0x00B9u;
    ABSI16(r, 0x0014u, 0x0D93u) = 0x0078u;
    ABSI16(r, 0x0012u, 0x0D93u) = 0x0064u;
    ABSI16(r, 0x000Cu, 0x0D93u) = 0x000Au;
    r->a = 0x000Au;
    r->x = 0x56DEu;
    r->y = 0x0D93u;
    soe_nz16(r, r->x);
    anim_record_init_from_script_ref_bind(soe_pass(r));
    r->x = ABS16(r, EQUIPPED_HELMET_ADDR);
    SOE_LOAD(0xB0AC, r->x);
    if (r->x != 0) {
        SOE_AT(0xB0B1);
        r->x = ROM16(0xC40008u + r->x);
        SOE_LOAD(0xB0B5, r->x);
        r->x = ROM16(0x8E8000u + r->x);
        SOE_LOAD(0xB0BA, r->x);
        r->x = LONG16(0x8E0002u + r->x);
        ABSI16(r, 0x000Cu, 0x06C3u) = 4u;
        r->a = 4u;
        r->y = 0x06C3u;
        soe_nz16(r, r->a);
        anim_record_init_from_script_ref_bind(soe_pass(r));
    }
    SOE_AT(0xB0CD);
    ABSI16(r, 0x000Cu, 0x06E3u) = 8u;
    r->a = 8u;
    r->x = 0x56E2u;
    r->y = 0x06E3u;
    soe_nz16(r, r->a);
    anim_record_init_from_script_ref_bind(soe_pass(r));
    for (;;) {
        SOE_AT_LOOP(0xB0DD, r);
        r->a = ABS16(r, DOG_STATS_ADDR + 0x19u);
        r->y = 0x0D63u;
        soe_cmp16(r, r->a, 0x00FFu);
        if ((int16_t)(r->a - 0x00FFu) >= 0) {
            SOE_AT(0xB0E8);
            r->a = 0x00FFu;
            soe_nz16(r, r->a);
        }
        SOE_AT(0xB0EB);
        ABSI16(r, 0x0010u, r->y) = r->a;
        soe_call_rtl(0x9080D2u, r);   /* entity_anim_frame_advance_step */
        r->a = ABS16(r, DOG_STATS_ADDR + 0x1Bu);
        r->y = 0x0D7Bu;
        soe_cmp16(r, r->a, 0x00C7u);
        if ((int16_t)(r->a - 0x00C7u) >= 0) {
            SOE_AT(0xB0FD);
            r->a = 0x00C7u;
            soe_nz16(r, r->a);
        }
        SOE_AT(0xB100);
        ABSI16(r, 0x0010u, r->y) = r->a;
        soe_call_rtl(0x9080D2u, r);   /* entity_anim_frame_advance_step */
        r->a = ABS16(r, DOG_STATS_ADDR + 0x1Du);
        r->y = 0x0DC3u;
        soe_cmp16(r, r->a, 0x0063u);
        if ((int16_t)(r->a - 0x0063u) >= 0) {
            SOE_AT(0xB112);
            r->a = 0x0063u;
            soe_nz16(r, r->a);
        }
        SOE_AT(0xB115);
        ABSI16(r, 0x0010u, r->y) = r->a;
        soe_call_rtl(0x9080D2u, r);   /* entity_anim_frame_advance_step */
        r->a = ABS16(r, DOG_STATS_ADDR + 0x1Fu);
        r->y = 0x0DABu;
        soe_cmp16(r, r->a, 0x0064u);
        if ((int16_t)(r->a - 0x0064u) >= 0) {
            SOE_AT(0xB127);
            r->a = 0x0064u;
            soe_nz16(r, r->a);
        }
        SOE_AT(0xB12A);
        ABSI16(r, 0x0010u, r->y) = r->a;
        soe_call_rtl(0x9080D2u, r);   /* entity_anim_frame_advance_step */
        r->a = ABS16(r, DOG_STATS_ADDR + 0x21u);
        r->y = 0x0D93u;
        soe_cmp16(r, r->a, 0x0064u);
        if ((int16_t)(r->a - 0x0064u) >= 0) {
            SOE_AT(0xB13C);
            r->a = 0x0064u;
            soe_nz16(r, r->a);
        }
        SOE_AT(0xB13F);
        ABSI16(r, 0x0010u, r->y) = r->a;
        soe_call_rtl(0x9080D2u, r);   /* entity_anim_frame_advance_step */
        r->a = ABS16(r, EQUIPPED_HELMET_ADDR);
        if (r->a != 0) {
            SOE_AT(0xB14B);
            DP16(r, 0x02u) = 0x0084u;
            DP16(r, 0x04u) = 0x0030u;
            DP16(r, 0x06u) = 0x0030u;
            r->a = 0x0030u;
            r->y = 0x06C3u;
            soe_nz16(r, r->a);
            soe_call_rtl(0x9080D2u, r);   /* entity_anim_frame_advance_step */
            soe_call_rtl(0x9081BDu, r);   /* anim_record_draw_sprite_to_oam */
        }
        SOE_AT(0xB165);
        r->y = 0x06E3u;
        soe_nz16(r, r->y);
        soe_call_rtl(0x9080D2u, r);   /* entity_anim_frame_advance_step */
        alchemy_target_cursor_draw_bind(soe_pass(r));
        oam_finalize_and_blank_unused_bind(soe_pass(r));
        soe_call_rtl(0x8CB63Bu, r);   /* wait_for_vblank_with_engine_tick */
        r->a = ABS16(r, JOYPAD1_HELD_ADDR) & 0x5010u;
        soe_nz16(r, r->a);
        joypad_acknowledge_or_clear_buttons_bind(soe_pass(r));
        soe_bit_imm(r, r->a, 0x0010u);
        if ((r->a & 0x0010u) != 0) {
            break;
        }
        SOE_AT(0xB1AC);
        soe_bit_imm(r, r->a, 0x5000u);
        if ((r->a & 0x5000u) != 0) {
            SOE_AT(0xB1B4);
            return;
        }
        SOE_AT(0xB1B1);
    }
    SOE_AT(0xB187);
    soe_call_rtl(0x8EE56Au, r);   /* menu_open_delay_frames_and_input_flush */
    oam_finalize_and_blank_unused_bind(soe_pass(r));
    soe_call_rtl(0x8CB63Bu, r);   /* wait_for_vblank_with_engine_tick */
    soe_call_rtl(0x8CAF23u, r);   /* dialogue_window_flush_to_vram */
    DP16(r, 0x4Cu) = 0x4E89u;
    r->a = 0x4E89u;
    soe_nz16(r, r->a);
    soe_call_rtl(0x8DA0E9u, r);   /* status_menu_boy_stats_screen_formatter */
    ABS16(r, JOYPAD1_TRIGGERED_ADDR) = 0u;
    ABS16(r, AUDIO_TARGET_VOLUME_ADDR) = 0x800Fu;
    r->a = 0x800Fu;
    soe_nz16(r, r->a);
    soe_call_rtl(0x8DA6F6u, r);   /* stats_page_boy_loop */
}
