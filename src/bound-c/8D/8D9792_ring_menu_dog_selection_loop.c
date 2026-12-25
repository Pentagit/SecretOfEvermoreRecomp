/*
 * $8D:9792 ring_menu_dog_selection_loop, RTL, 16-bit A, 16-bit X and Y.
 * Dog ring menu navigation and icon rotation loop.
 *
 * Main interaction loop for the Dog companion ring menu, handling collar selection and dog combat behavior settings, and
 * switching back to the Boy ring menu on navigation inputs.
 *
 * Drafted from the asm by tools/c-to-rom/draft.mts; the description is the knowledge entry's (likely).
 */
#include "soe.h"
#include "soe_ram.h"

void sprite_tile_vram_dma_enqueue_bind(soe_regs r);   /* $90:CFB8 */
void oam_finalize_and_blank_unused_bind(soe_regs r);   /* $80:8FEE */
void joypad_button_typematic_repeat_bind(soe_regs r);   /* $80:8838 */
void play_sound_bind(soe_regs r);   /* $8C:82DC */

SOE_ENTRY_DB(ring_menu_dog_selection_loop, 0x9080CE, 0x8CB6C5, 0x8CAFD0, 0x8D99FE, 0x8CAF2B, 0x8C9E03, 0x8CB647, 0x80858C, 0x8D8C26, 0x8D91AF)

SOE_BIND(ring_menu_dog_selection_loop, 0x8D9792, RTL)
{
    uint16_t saved_a;
    uint16_t saved_x;
    uint16_t saved_y;
    uint16_t saved_a_2;
    uint16_t saved_x_2;
    uint16_t saved_y_2;

    SOE_AT(0x9792);
    ABS16(r, JOYPAD_REPEAT_DELAY_ADDR) = 0x000Fu;
    ABS16(r, JOYPAD_REPEAT_RATE_ADDR) = 5u;
    ABS16(r, RING_MENU_AVAILABLE_CATEGORIES_MASK_ADDR) = 0u;
    r->a = RAM16(WEAPONS_OWNED_FLAGS_1_ADDR);
    if ((r->a & 2u) == 0) {
        goto at_97C2;
    }
    SOE_AT(0x97AA);
    r->a = ROM16(0x8E8226u);
    r->x = r->a;
    r->y = 0x06B3u;
    soe_nz16(r, r->y);
    soe_call_rtl(0x9080CEu, r);   /* anim_vm_tick */
    ABS16(r, RING_ICON_SLOTS_ADDR + 0x1Cu) = 2u;
    ABS16(r, RING_MENU_AVAILABLE_CATEGORIES_MASK_ADDR) |= 1u;
at_97C2:
    SOE_AT(0x97C2);
    r->a = RAM16(WEAPONS_OWNED_FLAGS_1_ADDR);
    if ((r->a & 4u) == 0) {
        goto at_97E3;
    }
    SOE_AT(0x97CB);
    r->a = ROM16(0x8E822Eu);
    r->x = r->a;
    r->y = 0x06C3u;
    soe_nz16(r, r->y);
    soe_call_rtl(0x9080CEu, r);   /* anim_vm_tick */
    ABS16(r, RING_ICON_SLOTS_ADDR + 0x2Cu) = 2u;
    ABS16(r, RING_MENU_AVAILABLE_CATEGORIES_MASK_ADDR) |= 2u;
at_97E3:
    SOE_AT(0x97E3);
    r->a = RAM16(WEAPONS_OWNED_FLAGS_1_ADDR);
    if ((r->a & 8u) == 0) {
        goto at_9804;
    }
    SOE_AT(0x97EC);
    r->a = ROM16(0x8E8236u);
    r->x = r->a;
    r->y = 0x06D3u;
    soe_nz16(r, r->y);
    soe_call_rtl(0x9080CEu, r);   /* anim_vm_tick */
    ABS16(r, RING_ICON_SLOTS_ADDR + 0x3Cu) = 2u;
    ABS16(r, RING_MENU_AVAILABLE_CATEGORIES_MASK_ADDR) |= 4u;
at_9804:
    SOE_AT(0x9804);
    r->a = RAM16(WEAPONS_OWNED_FLAGS_1_ADDR);
    if ((r->a & 0x0010u) == 0) {
        goto at_9825;
    }
    SOE_AT(0x980D);
    r->a = ROM16(0x8E823Eu);
    r->x = r->a;
    r->y = 0x06E3u;
    soe_nz16(r, r->y);
    soe_call_rtl(0x9080CEu, r);   /* anim_vm_tick */
    ABS16(r, RING_ICON_SLOTS_ADDR + 0x4Cu) = 2u;
    ABS16(r, RING_MENU_AVAILABLE_CATEGORIES_MASK_ADDR) |= 8u;
at_9825:
    SOE_AT(0x9825);
    r->a = 0xAA8Bu;
    r->x = 2u;
    soe_nz16(r, r->a);
    sprite_tile_vram_dma_enqueue_bind(soe_pass(r));
    r->a = 0xA98Bu;
    r->x = 8u;
    soe_nz16(r, r->a);
    sprite_tile_vram_dma_enqueue_bind(soe_pass(r));
    DP16(r, 0x24u) = 0x00C4u;
    r->x = ABS16(r, EQUIPPED_WEAPON_ADDR);
    SOE_LOAD(0x983E, r->x);
    r->a = ROM16(0x8D99E2u + r->x);
    ABS16(r, RING_MENU_CALLER_CHAR_INDEX_ADDR) = r->a;
    r->x = r->a;
    SOE_LOAD(0x9848, r->x);
    DP16(r, 0x04u) = ROM16(0x8D99D2u + r->x);
    DP16(r, 0x02u) = 1u;
    DP16(r, 0x06u) = 0x0014u;
    DP16(r, 0x08u) = 4u;
    r->a = 4u;
    soe_nz16(r, r->a);
    soe_call_rtl(0x8CB6C5u, r);   /* menu_selection_cursor_card_border_stamp */
    soe_call_rtl(0x8CAFD0u, r);   /* dialogue_window_vram_blit_fullscreen */
    soe_call_rts(0x8D99FEu, r);   /* dog_ring_menu_update_item_slot */
    ABS16(r, RING_ICON_SLOTS_ADDR + 0x0Cu) = 4u;
    ABS16(r, ALCHEMY_MENU_ACTIVE_FORMULA_ADDR) = 0xFFFFu;
    r->a = 0xFFFFu;
    soe_nz16(r, r->a);
at_989E:
    SOE_AT_LOOP(0x989E, r);
    r->y = 0x0435u;
    soe_nz16(r, r->y);
    soe_call_rtl(0x8CAF2Bu, r);   /* window_tilemap_buffer_init */
    r->x = ABS16(r, RING_MENU_CALLER_CHAR_INDEX_ADDR);
    SOE_LOAD(0x98A5, r->x);
    r->x = ROM16(0x8D99DAu + r->x);
    SOE_LOAD(0x98AC, r->x);
    DP16(r, 0x22u) = ROM16(0xC459F8u + r->x);
    DP16(r, 0x12u) = ROM16(0xC459C0u + r->x);
    r->x = ROM16(0xC459A4u + r->x);
    SOE_LOAD(0x98BD, r->x);
    r->a = RAM16(r->x);
    soe_bit16(r, r->a, DP16(r, 0x12u));
    if (r->p & SOE_Z) {
        goto at_9877;
    }
    SOE_AT(0x98C6);
    DP16(r, 0x24u) = 0x00C4u;
    r->a = 0x00C4u;
    r->y = 0x0435u;
    soe_nz16(r, r->y);
    soe_call_rtl(0x8C9E03u, r);   /* dialogue_format_and_append_line */
at_9877:
    SOE_AT_LOOP(0x9877, r);
    soe_call_rts(0x8D9AA1u, r);   /* ring_menu_cursor_directional_rotation_step */
    soe_call_rtl(0x8D9A44u, r);   /* ring_menu_draw_dog_alchemy_cursor */
    soe_call_rtl(0x8D9A7Eu, r);   /* ring_menu_draw_cursor_sprite */
    oam_finalize_and_blank_unused_bind(soe_pass(r));
    soe_call_rtl(0x8CB63Bu, r);   /* wait_for_vblank_with_engine_tick */
    r->a = ABS16(r, JOYPAD1_HELD_ADDR);
    soe_nz16(r, r->a);
    if (r->a != 0) {
        goto at_98D4;
    }
    SOE_AT(0x988F);
    joypad_button_typematic_repeat_bind(soe_pass(r));
    r->a = ABS16(r, RING_MENU_CALLER_CHAR_INDEX_ADDR);
    soe_cmp16(r, r->a, ABS16(r, ALCHEMY_MENU_ACTIVE_FORMULA_ADDR));
    if (r->a == ABS16(r, ALCHEMY_MENU_ACTIVE_FORMULA_ADDR)) {
        goto at_9877;
    }
    SOE_AT(0x989B);
    ABS16(r, ALCHEMY_MENU_ACTIVE_FORMULA_ADDR) = r->a;
    goto at_989E;
at_98D4:
    SOE_AT(0x98D4);
    r->a &= 0xDF10u;
    soe_nz16(r, r->a);
    joypad_button_typematic_repeat_bind(soe_pass(r));
    if ((r->a & 0x0A00u) == 0) {
        goto at_993A;
    }
    SOE_AT(0x98E0);
    r->a = ABS16(r, RING_MENU_CALLER_CHAR_INDEX_ADDR);
    soe_nz16(r, r->a);
    if (r->a == 0) {
        goto at_9877;
    }
    SOE_AT(0x98E5);
    ABS16(r, ALCHEMY_MENU_ACTIVE_FORMULA_ADDR) = r->a;
    r->x = r->a;
    SOE_LOAD(0x98E8, r->x);
    ABS16(r, RING_MENU_CALLER_CHAR_INDEX_ADDR) = (uint16_t)(r->a - 2u);
    DP16(r, 0x04u) = ROM16(0x8D99D2u + r->x);
    DP16(r, 0x02u) = 1u;
    DP16(r, 0x06u) = 0x0014u;
    DP16(r, 0x08u) = 4u;
    r->a = 4u;
    soe_nz16(r, r->a);
    soe_call_rtl(0x8CB647u, r);   /* window_box_frame_render */
    soe_call_rts(0x8D99FEu, r);   /* dog_ring_menu_update_item_slot */
    r->x = ABS16(r, RING_MENU_CALLER_CHAR_INDEX_ADDR);
    SOE_LOAD(0x990A, r->x);
    DP16(r, 0x04u) = ROM16(0x8D99D2u + r->x);
    DP16(r, 0x02u) = 1u;
    DP16(r, 0x06u) = 0x0014u;
    DP16(r, 0x08u) = 4u;
    r->a = 4u;
    soe_nz16(r, r->a);
    soe_call_rtl(0x8CB6C5u, r);   /* menu_selection_cursor_card_border_stamp */
    soe_call_rtl(0x8CAFD0u, r);   /* dialogue_window_vram_blit_fullscreen */
    saved_a = r->a;
    saved_x = r->x;
    saved_y = r->y;
    r->a = 3u;
    soe_nz16(r, r->a);
    play_sound_bind(soe_pass(r));
    r->a = saved_a;
    r->x = saved_x;
    r->y = saved_y;
    soe_nz16(r, r->a);
    goto at_9877;
at_993A:
    SOE_AT(0x993A);
    if ((r->a & 0x0500u) == 0) {
        goto at_999F;
    }
    SOE_AT(0x993F);
    r->a = ABS16(r, RING_MENU_CALLER_CHAR_INDEX_ADDR);
    soe_cmp16(r, r->a, 6u);
    if (r->a != 6u) {
        goto at_994A;
    }
    SOE_AT(0x9947);
    goto at_9877;
at_994A:
    SOE_AT(0x994A);
    ABS16(r, ALCHEMY_MENU_ACTIVE_FORMULA_ADDR) = r->a;
    r->x = r->a;
    SOE_LOAD(0x994D, r->x);
    ABS16(r, RING_MENU_CALLER_CHAR_INDEX_ADDR) = (uint16_t)(r->a + 2u);
    DP16(r, 0x04u) = ROM16(0x8D99D2u + r->x);
    DP16(r, 0x02u) = 1u;
    DP16(r, 0x06u) = 0x0014u;
    DP16(r, 0x08u) = 4u;
    r->a = 4u;
    soe_nz16(r, r->a);
    soe_call_rtl(0x8CB647u, r);   /* window_box_frame_render */
    soe_call_rts(0x8D99FEu, r);   /* dog_ring_menu_update_item_slot */
    r->x = ABS16(r, RING_MENU_CALLER_CHAR_INDEX_ADDR);
    SOE_LOAD(0x996F, r->x);
    DP16(r, 0x04u) = ROM16(0x8D99D2u + r->x);
    DP16(r, 0x02u) = 1u;
    DP16(r, 0x06u) = 0x0014u;
    DP16(r, 0x08u) = 4u;
    r->a = 4u;
    soe_nz16(r, r->a);
    soe_call_rtl(0x8CB6C5u, r);   /* menu_selection_cursor_card_border_stamp */
    soe_call_rtl(0x8CAFD0u, r);   /* dialogue_window_vram_blit_fullscreen */
    saved_a_2 = r->a;
    saved_x_2 = r->x;
    saved_y_2 = r->y;
    r->a = 3u;
    soe_nz16(r, r->a);
    play_sound_bind(soe_pass(r));
    r->a = saved_a_2;
    r->x = saved_x_2;
    r->y = saved_y_2;
    soe_nz16(r, r->a);
    goto at_9877;
at_999F:
    SOE_AT(0x999F);
    soe_bit_imm(r, r->a, 0x0010u);
    if ((r->a & 0x0010u) == 0) {
        goto at_99C9;
    }
    SOE_AT(0x99A4);
    soe_call_rtl(0x8EE56Au, r);   /* menu_open_delay_frames_and_input_flush */
    oam_finalize_and_blank_unused_bind(soe_pass(r));
    soe_call_rtl(0x80858Cu, r);   /* wait_for_nmi */
    soe_call_rtl(0x8CAF23u, r);   /* dialogue_window_flush_to_vram */
    soe_call_rtl(0x8D896Cu, r);   /* ring_menu_character_stats_card_render */
    soe_call_rtl(0x8D8C26u, r);   /* ring_menu_dog_stats_line_formatter */
    ABS16(r, JOYPAD1_TRIGGERED_ADDR) = 0u;
    ABS16(r, AUDIO_TARGET_VOLUME_ADDR) = 0x800Fu;
    r->a = 0x800Fu;
    soe_nz16(r, r->a);
    soe_call_rtl(0x8D91AFu, r);   /* ring_menu_boy_selection_loop */
    return;
at_99C9:
    SOE_AT(0x99C9);
    soe_bit_imm(r, r->a, 0x5000u);
    if ((r->a & 0x5000u) != 0) {
        goto at_99D1;
    }
    SOE_AT(0x99CE);
    goto at_9877;
at_99D1:
    SOE_AT(0x99D1);
}
