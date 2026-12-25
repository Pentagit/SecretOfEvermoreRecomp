/*
 * $8D:A6F6 stats_page_boy_loop, RTL, 16-bit A, 16-bit X and Y.
 * Stats page: the Boy's, its drawing and buttons.
 *
 * Runs while the Boy's stats page is up: icons of his weapon and armour, a bar per stat, every frame. R changes to the
 * Dog's page (`status_menu_dog_stats_screen_formatter`, then `stats_page_dog_loop`), Y or Start returns to whoever
 * opened the page.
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

SOE_ENTRY_DB(stats_page_boy_loop, 0x90817B, 0x9080D2, 0x9081BD, 0x8DA9A0, 0x8DAFDA)

SOE_BIND(stats_page_boy_loop, 0x8DA6F6, RTL)
{
    SOE_AT(0xA6F6);
    r->a = 0xAAABu;
    r->x = 0x000Au;
    soe_nz16(r, r->x);
    sprite_tile_vram_dma_enqueue_bind(soe_pass(r));
    r->a = 0xAACBu;
    r->x = 8u;
    soe_nz16(r, r->x);
    sprite_tile_vram_dma_enqueue_bind(soe_pass(r));
    r->a = 0xAA8Bu;
    r->x = 2u;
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
    r->x = ABS16(r, EQUIPPED_WEAPON_ADDR);
    SOE_LOAD(0xA7D2, r->x);
    if (r->x != 0) {
        SOE_AT(0xA7D7);
        r->x = ROM16(0xC43874u + r->x);
        SOE_LOAD(0xA7DB, r->x);
        r->x = ROM16(0xC4001Eu + r->x);
        SOE_LOAD(0xA7E0, r->x);
        r->x = ROM16(0x8E8000u + r->x);
        SOE_LOAD(0xA7E5, r->x);
        r->x = LONG16(0x8E0002u + r->x);
        ABSI16(r, 0x000Cu, 0x06A3u) = 2u;
        r->a = 2u;
        r->y = 0x06A3u;
        soe_nz16(r, r->a);
        anim_record_init_from_script_ref_bind(soe_pass(r));
    }
    SOE_AT(0xA7F8);
    r->x = ABS16(r, EQUIPPED_ACCESSORY_ADDR);
    SOE_LOAD(0xA7F8, r->x);
    if (r->x != 0) {
        SOE_AT(0xA7FD);
        r->x = ROM16(0xC40008u + r->x);
        SOE_LOAD(0xA801, r->x);
        r->x = ROM16(0x8E8000u + r->x);
        SOE_LOAD(0xA806, r->x);
        r->x = LONG16(0x8E0002u + r->x);
        ABSI16(r, 0x000Cu, 0x06B3u) = 4u;
        r->a = 4u;
        r->y = 0x06B3u;
        soe_nz16(r, r->a);
        anim_record_init_from_script_ref_bind(soe_pass(r));
    }
    SOE_AT(0xA819);
    r->x = ABS16(r, EQUIPPED_BRACERS_ADDR);
    SOE_LOAD(0xA819, r->x);
    if (r->x != 0) {
        SOE_AT(0xA81E);
        r->x = ROM16(0xC40008u + r->x);
        SOE_LOAD(0xA822, r->x);
        r->x = ROM16(0x8E8000u + r->x);
        SOE_LOAD(0xA827, r->x);
        r->x = LONG16(0x8E0002u + r->x);
        ABSI16(r, 0x000Cu, 0x06C3u) = 4u;
        r->a = 4u;
        r->y = 0x06C3u;
        soe_nz16(r, r->a);
        anim_record_init_from_script_ref_bind(soe_pass(r));
    }
    SOE_AT(0xA83A);
    r->x = ABS16(r, EQUIPPED_BODY_ARMOR_ADDR);
    SOE_LOAD(0xA83A, r->x);
    if (r->x != 0) {
        SOE_AT(0xA83F);
        r->x = ROM16(0xC40008u + r->x);
        SOE_LOAD(0xA843, r->x);
        r->x = ROM16(0x8E8000u + r->x);
        SOE_LOAD(0xA848, r->x);
        r->x = LONG16(0x8E0002u + r->x);
        ABSI16(r, 0x000Cu, 0x06D3u) = 4u;
        r->a = 4u;
        r->y = 0x06D3u;
        soe_nz16(r, r->a);
        anim_record_init_from_script_ref_bind(soe_pass(r));
    }
    SOE_AT(0xA85B);
    ABSI16(r, 0x000Cu, 0x06E3u) = 8u;
    r->a = 8u;
    r->x = 0x56E2u;
    r->y = 0x06E3u;
    soe_nz16(r, r->a);
    anim_record_init_from_script_ref_bind(soe_pass(r));
    for (;;) {
        SOE_AT_LOOP(0xA86B, r);
        r->a = ABS16(r, BOY_STATS_ADDR + 0x19u);
        r->y = 0x0D63u;
        soe_cmp16(r, r->a, 0x00FFu);
        if ((int16_t)(r->a - 0x00FFu) >= 0) {
            SOE_AT(0xA876);
            r->a = 0x00FFu;
            soe_nz16(r, r->a);
        }
        SOE_AT(0xA879);
        ABSI16(r, 0x0010u, r->y) = r->a;
        soe_call_rtl(0x9080D2u, r);   /* entity_anim_frame_advance_step */
        r->a = ABS16(r, BOY_STATS_ADDR + 0x1Bu);
        r->y = 0x0D7Bu;
        soe_cmp16(r, r->a, 0x00C7u);
        if ((int16_t)(r->a - 0x00C7u) >= 0) {
            SOE_AT(0xA88B);
            r->a = 0x00C7u;
            soe_nz16(r, r->a);
        }
        SOE_AT(0xA88E);
        ABSI16(r, 0x0010u, r->y) = r->a;
        soe_call_rtl(0x9080D2u, r);   /* entity_anim_frame_advance_step */
        r->a = ABS16(r, BOY_STATS_ADDR + 0x1Du);
        r->y = 0x0DC3u;
        soe_cmp16(r, r->a, 0x0063u);
        if ((int16_t)(r->a - 0x0063u) >= 0) {
            SOE_AT(0xA8A0);
            r->a = 0x0063u;
            soe_nz16(r, r->a);
        }
        SOE_AT(0xA8A3);
        ABSI16(r, 0x0010u, r->y) = r->a;
        soe_call_rtl(0x9080D2u, r);   /* entity_anim_frame_advance_step */
        r->a = ABS16(r, BOY_STATS_ADDR + 0x1Fu);
        r->y = 0x0DABu;
        soe_cmp16(r, r->a, 0x0064u);
        if ((int16_t)(r->a - 0x0064u) >= 0) {
            SOE_AT(0xA8B5);
            r->a = 0x0064u;
            soe_nz16(r, r->a);
        }
        SOE_AT(0xA8B8);
        ABSI16(r, 0x0010u, r->y) = r->a;
        soe_call_rtl(0x9080D2u, r);   /* entity_anim_frame_advance_step */
        r->a = ABS16(r, BOY_STATS_ADDR + 0x21u);
        r->y = 0x0D93u;
        soe_cmp16(r, r->a, 0x0064u);
        if ((int16_t)(r->a - 0x0064u) >= 0) {
            SOE_AT(0xA8CA);
            r->a = 0x0064u;
            soe_nz16(r, r->a);
        }
        SOE_AT(0xA8CD);
        ABSI16(r, 0x0010u, r->y) = r->a;
        soe_call_rtl(0x9080D2u, r);   /* entity_anim_frame_advance_step */
        r->x = ABS16(r, EQUIPPED_WEAPON_ADDR);
        if (r->x != 0) {
            SOE_AT(0xA8D9);
            DP16(r, 0x02u) = 0x0084u;
            DP16(r, 0x04u) = 0x0030u;
            DP16(r, 0x06u) = 0x0030u;
            r->a = 0x0030u;
            r->y = 0x06A3u;
            soe_nz16(r, r->a);
            soe_call_rtl(0x9080D2u, r);   /* entity_anim_frame_advance_step */
            soe_call_rtl(0x9081BDu, r);   /* anim_record_draw_sprite_to_oam */
        }
        SOE_AT(0xA8F3);
        if (ABS16(r, EQUIPPED_ACCESSORY_ADDR) != 0) {
            SOE_AT(0xA8F8);
            DP16(r, 0x02u) = 0x0084u;
            DP16(r, 0x04u) = 0x0040u;
            DP16(r, 0x06u) = 0x0030u;
            r->a = 0x0030u;
            r->y = 0x06B3u;
            soe_nz16(r, r->a);
            soe_call_rtl(0x9080D2u, r);   /* entity_anim_frame_advance_step */
            soe_call_rtl(0x9081BDu, r);   /* anim_record_draw_sprite_to_oam */
        }
        SOE_AT(0xA912);
        if (ABS16(r, EQUIPPED_BRACERS_ADDR) != 0) {
            SOE_AT(0xA917);
            DP16(r, 0x02u) = 0x0084u;
            DP16(r, 0x04u) = 0x0050u;
            DP16(r, 0x06u) = 0x0030u;
            r->a = 0x0030u;
            r->y = 0x06C3u;
            soe_nz16(r, r->a);
            soe_call_rtl(0x9080D2u, r);   /* entity_anim_frame_advance_step */
            soe_call_rtl(0x9081BDu, r);   /* anim_record_draw_sprite_to_oam */
        }
        SOE_AT(0xA931);
        r->a = ABS16(r, EQUIPPED_BODY_ARMOR_ADDR);
        if (r->a != 0) {
            SOE_AT(0xA936);
            DP16(r, 0x02u) = 0x0084u;
            DP16(r, 0x04u) = 0x0060u;
            DP16(r, 0x06u) = 0x0030u;
            r->a = 0x0030u;
            r->y = 0x06D3u;
            soe_nz16(r, r->a);
            soe_call_rtl(0x9080D2u, r);   /* entity_anim_frame_advance_step */
            soe_call_rtl(0x9081BDu, r);   /* anim_record_draw_sprite_to_oam */
        }
        SOE_AT(0xA950);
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
        SOE_AT(0xA997);
        soe_bit_imm(r, r->a, 0x5000u);
        if ((r->a & 0x5000u) != 0) {
            SOE_AT(0xA99F);
            return;
        }
        SOE_AT(0xA99C);
    }
    SOE_AT(0xA972);
    soe_call_rtl(0x8EE56Au, r);   /* menu_open_delay_frames_and_input_flush */
    oam_finalize_and_blank_unused_bind(soe_pass(r));
    soe_call_rtl(0x8CB63Bu, r);   /* wait_for_vblank_with_engine_tick */
    soe_call_rtl(0x8CAF23u, r);   /* dialogue_window_flush_to_vram */
    DP16(r, 0x4Cu) = 0x4F37u;
    r->a = 0x4F37u;
    soe_nz16(r, r->a);
    soe_call_rtl(0x8DA9A0u, r);   /* status_menu_dog_stats_screen_formatter */
    ABS16(r, JOYPAD1_TRIGGERED_ADDR) = 0u;
    ABS16(r, AUDIO_TARGET_VOLUME_ADDR) = 0x800Fu;
    r->a = 0x800Fu;
    soe_nz16(r, r->a);
    soe_call_rtl(0x8DAFDAu, r);   /* stats_page_dog_loop */
}
