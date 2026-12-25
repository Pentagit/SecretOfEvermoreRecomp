/*
 * $8D:91AF ring_menu_boy_selection_loop, RTL, 16-bit A, 16-bit X and Y.
 * Boy ring menu navigation and icon rotation loop.
 *
 * Main interaction loop for the Boy character ring menu, handling item/weapon/alchemy icon rotation, animation updates
 * via anim_vm_tick, and switching to the Dog ring menu on shoulder or vertical inputs.
 *
 * Drafted from the asm by tools/c-to-rom/draft.mts; the description is the knowledge entry's (likely).
 */
#include "soe.h"
#include "soe_ram.h"

void sprite_tile_vram_dma_enqueue_bind(soe_regs r);   /* $90:CFB8 */
void oam_finalize_and_blank_unused_bind(soe_regs r);   /* $80:8FEE */
void joypad_button_typematic_repeat_bind(soe_regs r);   /* $80:8838 */
void play_sound_bind(soe_regs r);   /* $8C:82DC */

SOE_ENTRY_DB(ring_menu_boy_selection_loop, 0x9080CE, 0x8CB6C5, 0x8CAFD0, 0x8D9423, 0x8CAF2B, 0x8C9E03, 0x8CB647, 0x80858C, 0x8D8DFF, 0x8D9713, 0x8D8FD6, 0x8D9792)

SOE_BIND(ring_menu_boy_selection_loop, 0x8D91AF, RTL)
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

    SOE_AT(0x91AF);
    ABS16(r, JOYPAD_REPEAT_DELAY_ADDR) = 0x000Fu;
    ABS16(r, JOYPAD_REPEAT_RATE_ADDR) = 5u;
    ABS16(r, RING_MENU_AVAILABLE_CATEGORIES_MASK_ADDR) = 0u;
    r->a = RAM16(WEAPONS_OWNED_FLAGS_0_ADDR);
    if ((r->a & 2u) == 0) {
        goto at_91DF;
    }
    SOE_AT(0x91C7);
    r->a = ROM16(0x8E81E6u);
    r->x = r->a;
    r->y = 0x06B3u;
    soe_nz16(r, r->y);
    soe_call_rtl(0x9080CEu, r);   /* anim_vm_tick */
    ABS16(r, RING_ICON_SLOTS_ADDR + 0x1Cu) = 2u;
    ABS16(r, RING_MENU_AVAILABLE_CATEGORIES_MASK_ADDR) |= 1u;
at_91DF:
    SOE_AT(0x91DF);
    r->a = RAM16(WEAPONS_OWNED_FLAGS_0_ADDR);
    if ((r->a & 4u) == 0) {
        goto at_9200;
    }
    SOE_AT(0x91E8);
    r->a = ROM16(0x8E81EEu);
    r->x = r->a;
    r->y = 0x06C3u;
    soe_nz16(r, r->y);
    soe_call_rtl(0x9080CEu, r);   /* anim_vm_tick */
    ABS16(r, RING_ICON_SLOTS_ADDR + 0x2Cu) = 2u;
    ABS16(r, RING_MENU_AVAILABLE_CATEGORIES_MASK_ADDR) |= 2u;
at_9200:
    SOE_AT(0x9200);
    r->a = RAM16(WEAPONS_OWNED_FLAGS_0_ADDR);
    if ((r->a & 8u) == 0) {
        goto at_9221;
    }
    SOE_AT(0x9209);
    r->a = ROM16(0x8E81F6u);
    r->x = r->a;
    r->y = 0x06D3u;
    soe_nz16(r, r->y);
    soe_call_rtl(0x9080CEu, r);   /* anim_vm_tick */
    ABS16(r, RING_ICON_SLOTS_ADDR + 0x3Cu) = 2u;
    ABS16(r, RING_MENU_AVAILABLE_CATEGORIES_MASK_ADDR) |= 4u;
at_9221:
    SOE_AT(0x9221);
    r->a = RAM16(WEAPONS_OWNED_FLAGS_0_ADDR);
    if ((r->a & 0x0010u) == 0) {
        goto at_9242;
    }
    SOE_AT(0x922A);
    r->a = ROM16(0x8E81FEu);
    r->x = r->a;
    r->y = 0x06E3u;
    soe_nz16(r, r->y);
    soe_call_rtl(0x9080CEu, r);   /* anim_vm_tick */
    ABS16(r, RING_ICON_SLOTS_ADDR + 0x4Cu) = 2u;
    ABS16(r, RING_MENU_AVAILABLE_CATEGORIES_MASK_ADDR) |= 8u;
at_9242:
    SOE_AT(0x9242);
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
    SOE_LOAD(0x925B, r->x);
    r->a = ROM16(0x8D9407u + r->x);
    ABS16(r, RING_MENU_CALLER_CHAR_INDEX_ADDR) = r->a;
    r->x = r->a;
    SOE_LOAD(0x9265, r->x);
    DP16(r, 0x04u) = ROM16(0x8D93EFu + r->x);
    DP16(r, 0x02u) = 1u;
    DP16(r, 0x06u) = 0x0014u;
    DP16(r, 0x08u) = 4u;
    r->a = 4u;
    soe_nz16(r, r->a);
    soe_call_rtl(0x8CB6C5u, r);   /* menu_selection_cursor_card_border_stamp */
    soe_call_rtl(0x8CAFD0u, r);   /* dialogue_window_vram_blit_fullscreen */
    soe_call_rts(0x8D9423u, r);   /* action_ring_menu_update_item_slot */
    ABS16(r, RING_ICON_SLOTS_ADDR + 0x0Cu) = 4u;
    ABS16(r, ALCHEMY_MENU_ACTIVE_FORMULA_ADDR) = 0xFFFFu;
    r->a = 0xFFFFu;
    soe_nz16(r, r->a);
at_92BB:
    SOE_AT_LOOP(0x92BB, r);
    r->y = 0x0435u;
    soe_nz16(r, r->y);
    soe_call_rtl(0x8CAF2Bu, r);   /* window_tilemap_buffer_init */
    r->x = ABS16(r, RING_MENU_CALLER_CHAR_INDEX_ADDR);
    SOE_LOAD(0x92C2, r->x);
    r->x = ROM16(0x8D93FFu + r->x);
    SOE_LOAD(0x92C9, r->x);
    DP16(r, 0x22u) = ROM16(0xC459F8u + r->x);
    DP16(r, 0x12u) = ROM16(0xC459C0u + r->x);
    r->x = ROM16(0xC459A4u + r->x);
    SOE_LOAD(0x92DA, r->x);
    r->a = RAM16(r->x);
    soe_bit16(r, r->a, DP16(r, 0x12u));
    if (r->p & SOE_Z) {
        goto at_9294;
    }
    SOE_AT(0x92E3);
    DP16(r, 0x24u) = 0x00C4u;
    r->a = 0x00C4u;
    r->y = 0x0435u;
    soe_nz16(r, r->y);
    soe_call_rtl(0x8C9E03u, r);   /* dialogue_format_and_append_line */
at_9294:
    SOE_AT_LOOP(0x9294, r);
    soe_call_rts(0x8D9AA1u, r);   /* ring_menu_cursor_directional_rotation_step */
    soe_call_rtl(0x8D946Du, r);   /* ring_menu_draw_action_submenu_cursor */
    soe_call_rtl(0x8D9A7Eu, r);   /* ring_menu_draw_cursor_sprite */
    oam_finalize_and_blank_unused_bind(soe_pass(r));
    soe_call_rtl(0x8CB63Bu, r);   /* wait_for_vblank_with_engine_tick */
    r->a = ABS16(r, JOYPAD1_HELD_ADDR);
    soe_nz16(r, r->a);
    if (r->a != 0) {
        goto at_92F1;
    }
    SOE_AT(0x92AC);
    joypad_button_typematic_repeat_bind(soe_pass(r));
    r->a = ABS16(r, RING_MENU_CALLER_CHAR_INDEX_ADDR);
    soe_cmp16(r, r->a, ABS16(r, ALCHEMY_MENU_ACTIVE_FORMULA_ADDR));
    if (r->a == ABS16(r, ALCHEMY_MENU_ACTIVE_FORMULA_ADDR)) {
        goto at_9294;
    }
    SOE_AT(0x92B8);
    ABS16(r, ALCHEMY_MENU_ACTIVE_FORMULA_ADDR) = r->a;
    goto at_92BB;
at_92F1:
    SOE_AT(0x92F1);
    r->a &= 0xDF10u;
    soe_nz16(r, r->a);
    joypad_button_typematic_repeat_bind(soe_pass(r));
    if ((r->a & 0x0A00u) == 0) {
        goto at_9357;
    }
    SOE_AT(0x92FD);
    r->a = ABS16(r, RING_MENU_CALLER_CHAR_INDEX_ADDR);
    soe_nz16(r, r->a);
    if (r->a == 0) {
        goto at_9294;
    }
    SOE_AT(0x9302);
    ABS16(r, ALCHEMY_MENU_ACTIVE_FORMULA_ADDR) = r->a;
    r->x = r->a;
    SOE_LOAD(0x9305, r->x);
    ABS16(r, RING_MENU_CALLER_CHAR_INDEX_ADDR) = (uint16_t)(r->a - 2u);
    DP16(r, 0x04u) = ROM16(0x8D93EFu + r->x);
    DP16(r, 0x02u) = 1u;
    DP16(r, 0x06u) = 0x0014u;
    DP16(r, 0x08u) = 4u;
    r->a = 4u;
    soe_nz16(r, r->a);
    soe_call_rtl(0x8CB647u, r);   /* window_box_frame_render */
    soe_call_rts(0x8D9423u, r);   /* action_ring_menu_update_item_slot */
    r->x = ABS16(r, RING_MENU_CALLER_CHAR_INDEX_ADDR);
    SOE_LOAD(0x9327, r->x);
    DP16(r, 0x04u) = ROM16(0x8D93EFu + r->x);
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
    goto at_9294;
at_9357:
    SOE_AT(0x9357);
    if ((r->a & 0x0500u) == 0) {
        goto at_93BC;
    }
    SOE_AT(0x935C);
    r->a = ABS16(r, RING_MENU_CALLER_CHAR_INDEX_ADDR);
    soe_cmp16(r, r->a, 6u);
    if (r->a != 6u) {
        goto at_9367;
    }
    SOE_AT(0x9364);
    goto at_9294;
at_9367:
    SOE_AT(0x9367);
    ABS16(r, ALCHEMY_MENU_ACTIVE_FORMULA_ADDR) = r->a;
    r->x = r->a;
    SOE_LOAD(0x936A, r->x);
    ABS16(r, RING_MENU_CALLER_CHAR_INDEX_ADDR) = (uint16_t)(r->a + 2u);
    DP16(r, 0x04u) = ROM16(0x8D93EFu + r->x);
    DP16(r, 0x02u) = 1u;
    DP16(r, 0x06u) = 0x0014u;
    DP16(r, 0x08u) = 4u;
    r->a = 4u;
    soe_nz16(r, r->a);
    soe_call_rtl(0x8CB647u, r);   /* window_box_frame_render */
    soe_call_rts(0x8D9423u, r);   /* action_ring_menu_update_item_slot */
    r->x = ABS16(r, RING_MENU_CALLER_CHAR_INDEX_ADDR);
    SOE_LOAD(0x938C, r->x);
    DP16(r, 0x04u) = ROM16(0x8D93EFu + r->x);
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
    goto at_9294;
at_93BC:
    SOE_AT(0x93BC);
    soe_bit_imm(r, r->a, 0x0010u);
    if ((r->a & 0x0010u) == 0) {
        goto at_93E6;
    }
    SOE_AT(0x93C1);
    soe_call_rtl(0x8EE56Au, r);   /* menu_open_delay_frames_and_input_flush */
    oam_finalize_and_blank_unused_bind(soe_pass(r));
    soe_call_rtl(0x80858Cu, r);   /* wait_for_nmi */
    soe_call_rtl(0x8CAF23u, r);   /* dialogue_window_flush_to_vram */
    soe_call_rtl(0x8D896Cu, r);   /* ring_menu_character_stats_card_render */
    soe_call_rtl(0x8D8DFFu, r);   /* ring_menu_boy_stats_line_formatter */
    ABS16(r, JOYPAD1_TRIGGERED_ADDR) = 0u;
    ABS16(r, AUDIO_TARGET_VOLUME_ADDR) = 0x800Fu;
    SOE_AT(0x94A7);
    ABS16(r, JOYPAD_REPEAT_DELAY_ADDR) = 0x000Fu;
    ABS16(r, JOYPAD_REPEAT_RATE_ADDR) = 5u;
    ABS16(r, RING_MENU_AVAILABLE_CATEGORIES_MASK_ADDR) = 0u;
    r->a = RAM16(WEAPONS_OWNED_FLAGS_0_ADDR);
    if ((r->a & 0x0020u) == 0) {
        goto at_94D7;
    }
    SOE_AT(0x94BF);
    r->a = ROM16(0x8E8206u);
    r->x = r->a;
    r->y = 0x06B3u;
    soe_nz16(r, r->y);
    soe_call_rtl(0x9080CEu, r);   /* anim_vm_tick */
    ABS16(r, RING_ICON_SLOTS_ADDR + 0x1Cu) = 2u;
    ABS16(r, RING_MENU_AVAILABLE_CATEGORIES_MASK_ADDR) |= 1u;
at_94D7:
    SOE_AT(0x94D7);
    r->a = RAM16(WEAPONS_OWNED_FLAGS_0_ADDR);
    if ((r->a & 0x0040u) == 0) {
        goto at_94F8;
    }
    SOE_AT(0x94E0);
    r->a = ROM16(0x8E820Eu);
    r->x = r->a;
    r->y = 0x06C3u;
    soe_nz16(r, r->y);
    soe_call_rtl(0x9080CEu, r);   /* anim_vm_tick */
    ABS16(r, RING_ICON_SLOTS_ADDR + 0x2Cu) = 2u;
    ABS16(r, RING_MENU_AVAILABLE_CATEGORIES_MASK_ADDR) |= 2u;
at_94F8:
    SOE_AT(0x94F8);
    r->a = RAM16(WEAPONS_OWNED_FLAGS_0_ADDR);
    if ((r->a & 0x0080u) == 0) {
        goto at_9519;
    }
    SOE_AT(0x9501);
    r->a = ROM16(0x8E8216u);
    r->x = r->a;
    r->y = 0x06D3u;
    soe_nz16(r, r->y);
    soe_call_rtl(0x9080CEu, r);   /* anim_vm_tick */
    ABS16(r, RING_ICON_SLOTS_ADDR + 0x3Cu) = 2u;
    ABS16(r, RING_MENU_AVAILABLE_CATEGORIES_MASK_ADDR) |= 4u;
at_9519:
    SOE_AT(0x9519);
    r->a = RAM16(WEAPONS_OWNED_FLAGS_1_ADDR);
    if ((r->a & 1u) == 0) {
        goto at_953A;
    }
    SOE_AT(0x9522);
    r->a = ROM16(0x8E821Eu);
    r->x = r->a;
    r->y = 0x06E3u;
    soe_nz16(r, r->y);
    soe_call_rtl(0x9080CEu, r);   /* anim_vm_tick */
    ABS16(r, RING_ICON_SLOTS_ADDR + 0x4Cu) = 2u;
    ABS16(r, RING_MENU_AVAILABLE_CATEGORIES_MASK_ADDR) |= 8u;
at_953A:
    SOE_AT(0x953A);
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
    SOE_LOAD(0x9553, r->x);
    r->a = ROM16(0x8D96F7u + r->x);
    ABS16(r, RING_MENU_CALLER_CHAR_INDEX_ADDR) = r->a;
    r->x = r->a;
    SOE_LOAD(0x955D, r->x);
    DP16(r, 0x04u) = ROM16(0x8D96E7u + r->x);
    DP16(r, 0x02u) = 1u;
    DP16(r, 0x06u) = 0x0014u;
    DP16(r, 0x08u) = 4u;
    r->a = 4u;
    soe_nz16(r, r->a);
    soe_call_rtl(0x8CB6C5u, r);   /* menu_selection_cursor_card_border_stamp */
    soe_call_rtl(0x8CAFD0u, r);   /* dialogue_window_vram_blit_fullscreen */
    soe_call_rts(0x8D9713u, r);   /* boy_ring_menu_update_item_slot */
    ABS16(r, RING_ICON_SLOTS_ADDR + 0x0Cu) = 4u;
    ABS16(r, ALCHEMY_MENU_ACTIVE_FORMULA_ADDR) = 0xFFFFu;
    r->a = 0xFFFFu;
    soe_nz16(r, r->a);
at_95B3:
    SOE_AT_LOOP(0x95B3, r);
    r->y = 0x0435u;
    soe_nz16(r, r->y);
    soe_call_rtl(0x8CAF2Bu, r);   /* window_tilemap_buffer_init */
    r->x = ABS16(r, RING_MENU_CALLER_CHAR_INDEX_ADDR);
    SOE_LOAD(0x95BA, r->x);
    r->x = ROM16(0x8D96EFu + r->x);
    SOE_LOAD(0x95C1, r->x);
    DP16(r, 0x22u) = ROM16(0xC459F8u + r->x);
    DP16(r, 0x12u) = ROM16(0xC459C0u + r->x);
    r->x = ROM16(0xC459A4u + r->x);
    SOE_LOAD(0x95D2, r->x);
    r->a = RAM16(r->x);
    soe_bit16(r, r->a, DP16(r, 0x12u));
    if (r->p & SOE_Z) {
        goto at_958C;
    }
    SOE_AT(0x95DB);
    DP16(r, 0x24u) = 0x00C4u;
    r->a = 0x00C4u;
    r->y = 0x0435u;
    soe_nz16(r, r->y);
    soe_call_rtl(0x8C9E03u, r);   /* dialogue_format_and_append_line */
at_958C:
    SOE_AT_LOOP(0x958C, r);
    soe_call_rts(0x8D9AA1u, r);   /* ring_menu_cursor_directional_rotation_step */
    soe_call_rtl(0x8D9758u, r);   /* ring_menu_draw_boy_alchemy_cursor */
    soe_call_rtl(0x8D9A7Eu, r);   /* ring_menu_draw_cursor_sprite */
    oam_finalize_and_blank_unused_bind(soe_pass(r));
    soe_call_rtl(0x8CB63Bu, r);   /* wait_for_vblank_with_engine_tick */
    r->a = ABS16(r, JOYPAD1_HELD_ADDR);
    soe_nz16(r, r->a);
    if (r->a != 0) {
        goto at_95E9;
    }
    SOE_AT(0x95A4);
    joypad_button_typematic_repeat_bind(soe_pass(r));
    r->a = ABS16(r, RING_MENU_CALLER_CHAR_INDEX_ADDR);
    soe_cmp16(r, r->a, ABS16(r, ALCHEMY_MENU_ACTIVE_FORMULA_ADDR));
    if (r->a == ABS16(r, ALCHEMY_MENU_ACTIVE_FORMULA_ADDR)) {
        goto at_958C;
    }
    SOE_AT(0x95B0);
    ABS16(r, ALCHEMY_MENU_ACTIVE_FORMULA_ADDR) = r->a;
    goto at_95B3;
at_95E9:
    SOE_AT(0x95E9);
    r->a &= 0xDF10u;
    soe_nz16(r, r->a);
    joypad_button_typematic_repeat_bind(soe_pass(r));
    if ((r->a & 0x0A00u) == 0) {
        goto at_964F;
    }
    SOE_AT(0x95F5);
    r->a = ABS16(r, RING_MENU_CALLER_CHAR_INDEX_ADDR);
    soe_nz16(r, r->a);
    if (r->a == 0) {
        goto at_958C;
    }
    SOE_AT(0x95FA);
    ABS16(r, ALCHEMY_MENU_ACTIVE_FORMULA_ADDR) = r->a;
    r->x = r->a;
    SOE_LOAD(0x95FD, r->x);
    ABS16(r, RING_MENU_CALLER_CHAR_INDEX_ADDR) = (uint16_t)(r->a - 2u);
    DP16(r, 0x04u) = ROM16(0x8D96E7u + r->x);
    DP16(r, 0x02u) = 1u;
    DP16(r, 0x06u) = 0x0014u;
    DP16(r, 0x08u) = 4u;
    r->a = 4u;
    soe_nz16(r, r->a);
    soe_call_rtl(0x8CB647u, r);   /* window_box_frame_render */
    soe_call_rts(0x8D9713u, r);   /* boy_ring_menu_update_item_slot */
    r->x = ABS16(r, RING_MENU_CALLER_CHAR_INDEX_ADDR);
    SOE_LOAD(0x961F, r->x);
    DP16(r, 0x04u) = ROM16(0x8D96E7u + r->x);
    DP16(r, 0x02u) = 1u;
    DP16(r, 0x06u) = 0x0014u;
    DP16(r, 0x08u) = 4u;
    r->a = 4u;
    soe_nz16(r, r->a);
    soe_call_rtl(0x8CB6C5u, r);   /* menu_selection_cursor_card_border_stamp */
    soe_call_rtl(0x8CAFD0u, r);   /* dialogue_window_vram_blit_fullscreen */
    saved_a_3 = r->a;
    saved_x_3 = r->x;
    saved_y_3 = r->y;
    r->a = 3u;
    soe_nz16(r, r->a);
    play_sound_bind(soe_pass(r));
    r->a = saved_a_3;
    r->x = saved_x_3;
    r->y = saved_y_3;
    soe_nz16(r, r->a);
    goto at_958C;
at_964F:
    SOE_AT(0x964F);
    if ((r->a & 0x0500u) == 0) {
        goto at_96B4;
    }
    SOE_AT(0x9654);
    r->a = ABS16(r, RING_MENU_CALLER_CHAR_INDEX_ADDR);
    soe_cmp16(r, r->a, 6u);
    if (r->a != 6u) {
        goto at_965F;
    }
    SOE_AT(0x965C);
    goto at_958C;
at_965F:
    SOE_AT(0x965F);
    ABS16(r, ALCHEMY_MENU_ACTIVE_FORMULA_ADDR) = r->a;
    r->x = r->a;
    SOE_LOAD(0x9662, r->x);
    ABS16(r, RING_MENU_CALLER_CHAR_INDEX_ADDR) = (uint16_t)(r->a + 2u);
    DP16(r, 0x04u) = ROM16(0x8D96E7u + r->x);
    DP16(r, 0x02u) = 1u;
    DP16(r, 0x06u) = 0x0014u;
    DP16(r, 0x08u) = 4u;
    r->a = 4u;
    soe_nz16(r, r->a);
    soe_call_rtl(0x8CB647u, r);   /* window_box_frame_render */
    soe_call_rts(0x8D9713u, r);   /* boy_ring_menu_update_item_slot */
    r->x = ABS16(r, RING_MENU_CALLER_CHAR_INDEX_ADDR);
    SOE_LOAD(0x9684, r->x);
    DP16(r, 0x04u) = ROM16(0x8D96E7u + r->x);
    DP16(r, 0x02u) = 1u;
    DP16(r, 0x06u) = 0x0014u;
    DP16(r, 0x08u) = 4u;
    r->a = 4u;
    soe_nz16(r, r->a);
    soe_call_rtl(0x8CB6C5u, r);   /* menu_selection_cursor_card_border_stamp */
    soe_call_rtl(0x8CAFD0u, r);   /* dialogue_window_vram_blit_fullscreen */
    saved_a_4 = r->a;
    saved_x_4 = r->x;
    saved_y_4 = r->y;
    r->a = 3u;
    soe_nz16(r, r->a);
    play_sound_bind(soe_pass(r));
    r->a = saved_a_4;
    r->x = saved_x_4;
    r->y = saved_y_4;
    soe_nz16(r, r->a);
    goto at_958C;
at_96B4:
    SOE_AT(0x96B4);
    soe_bit_imm(r, r->a, 0x0010u);
    if ((r->a & 0x0010u) == 0) {
        goto at_96DE;
    }
    SOE_AT(0x96B9);
    soe_call_rtl(0x8EE56Au, r);   /* menu_open_delay_frames_and_input_flush */
    oam_finalize_and_blank_unused_bind(soe_pass(r));
    soe_call_rtl(0x80858Cu, r);   /* wait_for_nmi */
    soe_call_rtl(0x8CAF23u, r);   /* dialogue_window_flush_to_vram */
    soe_call_rtl(0x8D896Cu, r);   /* ring_menu_character_stats_card_render */
    soe_call_rtl(0x8D8FD6u, r);   /* status_menu_experience_and_stats_line_formatter */
    ABS16(r, JOYPAD1_TRIGGERED_ADDR) = 0u;
    ABS16(r, AUDIO_TARGET_VOLUME_ADDR) = 0x800Fu;
    r->a = 0x800Fu;
    soe_nz16(r, r->a);
    soe_call_rtl(0x8D9792u, r);   /* ring_menu_dog_selection_loop */
    return;
at_96DE:
    SOE_AT(0x96DE);
    soe_bit_imm(r, r->a, 0x5000u);
    if ((r->a & 0x5000u) != 0) {
        goto at_96E6;
    }
    SOE_AT(0x96E3);
    goto at_958C;
at_96E6:
    SOE_AT(0x96E6);
    return;
at_93E6:
    SOE_AT(0x93E6);
    soe_bit_imm(r, r->a, 0x5000u);
    if ((r->a & 0x5000u) != 0) {
        goto at_93EE;
    }
    SOE_AT(0x93EB);
    goto at_9294;
at_93EE:
    SOE_AT(0x93EE);
}
