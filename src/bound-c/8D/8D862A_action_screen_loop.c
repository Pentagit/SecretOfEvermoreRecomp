/*
 * $8D:862A action_screen_loop, RTL, 16-bit A, 16-bit X and Y.
 * Action screen (ring item "Action"): its loop.
 *
 * Draws the Action screen every frame (markers, box borders, buttons, words) and moves its four settings: how aggressive
 * the AI plays each character and how far it charges. B goes to the next row (order in `$0D11`: 0, 2, 4, 6), Y or Start
 * leaves.
 *
 * Drafted from the asm by tools/c-to-rom/draft.mts; the description is the knowledge entry's (confirmed).
 */
#include "soe.h"
#include "soe_ram.h"

void sprite_tile_vram_dma_enqueue_bind(soe_regs r);   /* $90:CFB8 */
void anim_record_init_from_script_ref_bind(soe_regs r);   /* $90:817B */
void oam_finalize_and_blank_unused_bind(soe_regs r);   /* $80:8FEE */
void joypad_button_typematic_repeat_bind(soe_regs r);   /* $80:8838 */
void play_sound_bind(soe_regs r);   /* $8C:82DC */

SOE_ENTRY_DB(action_screen_loop, 0x90817B, 0x8D87DA)

SOE_BIND(action_screen_loop, 0x8D862A, RTL)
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

    SOE_AT(0x862A);
    r->a = 0xAA6Bu;
    r->x = 0u;
    soe_nz16(r, r->x);
    sprite_tile_vram_dma_enqueue_bind(soe_pass(r));
    r->a = 0xA8CBu;
    r->x = 2u;
    soe_nz16(r, r->x);
    sprite_tile_vram_dma_enqueue_bind(soe_pass(r));
    ABS16(r, AUX_ANIM_CHAN_1_ADDR + 0x0Cu) = 2u;
    r->a = 0xA98Bu;
    r->x = 8u;
    soe_nz16(r, r->x);
    sprite_tile_vram_dma_enqueue_bind(soe_pass(r));
    r->x = 0x56C6u;
    r->y = 0x0868u;
    soe_nz16(r, r->y);
    anim_record_init_from_script_ref_bind(soe_pass(r));
    ABS16(r, JOYPAD_REPEAT_DELAY_ADDR) = 0x000Fu;
    ABS16(r, JOYPAD_REPEAT_RATE_ADDR) = 5u;
    r->a = ABS16(r, RING_MENU_CALLER_ACTOR_ADDR);
    soe_cmp16(r, r->a, 0x4F37u);
    if (r->a != 0x4F37u) {
        goto at_8674;
    }
    SOE_AT(0x866C);
    ABS16(r, RING_MENU_CALLER_CHAR_INDEX_ADDR) = 2u;
    r->a = 2u;
    soe_nz16(r, r->a);
    goto at_867A;
at_8674:
    SOE_AT(0x8674);
    ABS16(r, RING_MENU_CALLER_CHAR_INDEX_ADDR) = 0u;
    r->a = 0u;
    soe_nz16(r, r->a);
at_867A:
    SOE_AT_LOOP(0x867A, r);
    soe_call_rtl(0x8D87DAu, r);   /* action_screen_markers_draw */
    soe_call_rtl(0x8D87B4u, r);   /* ring_menu_draw_weapon_stat_box_borders */
    soe_call_rtl(0x8D88BDu, r);   /* ring_menu_draw_weapon_submenu_cursor */
    soe_call_rtl(0x8D88F7u, r);   /* action_screen_labels_draw */
    oam_finalize_and_blank_unused_bind(soe_pass(r));
    soe_call_rtl(0x8CB63Bu, r);   /* wait_for_vblank_with_engine_tick */
    r->a = ABS16(r, JOYPAD1_HELD_ADDR) & 0xDF00u;
    soe_nz16(r, r->a);
    joypad_button_typematic_repeat_bind(soe_pass(r));
    if (r->p & SOE_Z) {
        goto at_867A;
    }
    SOE_AT(0x869E);
    r->a = ABS16(r, JOYPAD1_HELD_ADDR);
    r->p = (uint8_t)((r->p & ~SOE_N) | ((int16_t)r->a < 0 ? SOE_N : 0));
    if ((r->a & 0x0500u) == 0) {
        goto at_8720;
    }
    SOE_AT(0x86A6);
    saved_a = r->a;
    SOE_PUSH(0x86A6, saved_a);
    saved_x = r->x;
    SOE_PUSH(0x86A7, saved_x);
    saved_y = r->y;
    SOE_PUSH(0x86A8, saved_y);
    r->a = 3u;
    soe_nz16(r, r->a);
    play_sound_bind(soe_pass(r));
    r->x = ABS16(r, RING_MENU_CALLER_CHAR_INDEX_ADDR);
    SOE_LOAD(0x86B3, r->x);
    r->a = saved_a;
    r->y = saved_y;
    soe_nz16(r, r->x);
    switch (r->x) {
    case 0u: goto at_86C1;
    case 2u: goto at_86D3;
    case 4u: goto at_86E5;
    case 6u: goto at_8704;
    default: break;
    }
    soe_call_rtl(0x8D0000u | LONG16(0x8D0000u | (0x86B9u + r->x)), r);   /* a jump: the handler returns for this routine */
    return;
at_8704:
    SOE_AT(0x8704);
    DP16(r, 0x12u) = (uint16_t)(((ABS16(r, BOY_CHARGE_CAPACITY_ADDR + 1u) & 0x00FFu) + 1u) << 1);
    r->a = (uint16_t)(ABS16(r, DOG_STAMINA_RECOVERY_RATE_ADDR) + 2u);
    soe_cmp16(r, r->a, DP16(r, 0x12u));
    if ((int16_t)(r->a - DP16(r, 0x12u)) < 0) {
        goto at_871A;
    }
    SOE_AT(0x8717);
    goto at_867A;
at_871A:
    SOE_AT(0x871A);
    ABS16(r, DOG_STAMINA_RECOVERY_RATE_ADDR) = r->a;
    goto at_867A;
at_86E5:
    SOE_AT(0x86E5);
    r->x = ABS16(r, EQUIPPED_WEAPON_ADDR);
    SOE_LOAD(0x86E5, r->x);
    DP16(r, 0x12u) = (uint16_t)(((ABSI16(r, WEAPON_SKILL_FIST_ADDR + 1u, r->x) & 0x00FFu) + 1u) << 1);
    r->a = (uint16_t)(ABS16(r, ROOM_STEP_TRIGGER_ADDR) + 2u);
    soe_cmp16(r, r->a, DP16(r, 0x12u));
    if ((int16_t)(r->a - DP16(r, 0x12u)) < 0) {
        goto at_86FE;
    }
    SOE_AT(0x86FB);
    goto at_867A;
at_86FE:
    SOE_AT(0x86FE);
    ABS16(r, ROOM_STEP_TRIGGER_ADDR) = r->a;
    goto at_867A;
at_86D3:
    SOE_AT(0x86D3);
    r->a = (uint16_t)(ABS16(r, DOG_AI_AGGRESSION_SETTING_ADDR) + 1u);
    soe_cmp16(r, r->a, 7u);
    if ((int16_t)(r->a - 7u) < 0) {
        goto at_86DF;
    }
    SOE_AT(0x86DC);
    goto at_867A;
at_86DF:
    SOE_AT(0x86DF);
    ABS16(r, DOG_AI_AGGRESSION_SETTING_ADDR) = r->a;
    goto at_867A;
at_86C1:
    SOE_AT(0x86C1);
    r->a = (uint16_t)(ABS16(r, BOY_AI_AGGRESSION_SETTING_ADDR) + 1u);
    soe_cmp16(r, r->a, 7u);
    if ((int16_t)(r->a - 7u) < 0) {
        goto at_86CD;
    }
    SOE_AT(0x86CA);
    goto at_867A;
at_86CD:
    SOE_AT(0x86CD);
    ABS16(r, BOY_AI_AGGRESSION_SETTING_ADDR) = r->a;
    goto at_867A;
at_8720:
    SOE_AT(0x8720);
    if ((r->a & 0x0A00u) == 0) {
        goto at_877E;
    }
    SOE_AT(0x8725);
    saved_a_2 = r->a;
    SOE_PUSH(0x8725, saved_a_2);
    saved_x_2 = r->x;
    SOE_PUSH(0x8726, saved_x_2);
    saved_y_2 = r->y;
    SOE_PUSH(0x8727, saved_y_2);
    r->a = 3u;
    soe_nz16(r, r->a);
    play_sound_bind(soe_pass(r));
    r->x = ABS16(r, RING_MENU_CALLER_CHAR_INDEX_ADDR);
    SOE_LOAD(0x8732, r->x);
    r->a = saved_a_2;
    r->y = saved_y_2;
    soe_nz16(r, r->x);
    switch (r->x) {
    case 0u: goto at_8740;
    case 2u: goto at_874F;
    case 4u: goto at_875E;
    case 6u: goto at_876E;
    default: break;
    }
    soe_call_rtl(0x8D0000u | LONG16(0x8D0000u | (0x8738u + r->x)), r);   /* a jump: the handler returns for this routine */
    return;
at_876E:
    SOE_AT(0x876E);
    r->a = (uint16_t)(ABS16(r, DOG_STAMINA_RECOVERY_RATE_ADDR) - 2u);
    soe_nz16(r, r->a);
    if ((int16_t)r->a >= 0) {
        goto at_8778;
    }
    SOE_AT(0x8775);
    goto at_867A;
at_8778:
    SOE_AT(0x8778);
    ABS16(r, DOG_STAMINA_RECOVERY_RATE_ADDR) = r->a;
    goto at_867A;
at_875E:
    SOE_AT(0x875E);
    r->a = (uint16_t)(ABS16(r, ROOM_STEP_TRIGGER_ADDR) - 2u);
    soe_nz16(r, r->a);
    if ((int16_t)r->a >= 0) {
        goto at_8768;
    }
    SOE_AT(0x8765);
    goto at_867A;
at_8768:
    SOE_AT(0x8768);
    ABS16(r, ROOM_STEP_TRIGGER_ADDR) = r->a;
    goto at_867A;
at_874F:
    SOE_AT(0x874F);
    r->a = (uint16_t)(ABS16(r, DOG_AI_AGGRESSION_SETTING_ADDR) - 1u);
    soe_nz16(r, r->a);
    if ((int16_t)r->a >= 0) {
        goto at_8758;
    }
    SOE_AT(0x8755);
    goto at_867A;
at_8758:
    SOE_AT(0x8758);
    ABS16(r, DOG_AI_AGGRESSION_SETTING_ADDR) = r->a;
    goto at_867A;
at_8740:
    SOE_AT(0x8740);
    r->a = (uint16_t)(ABS16(r, BOY_AI_AGGRESSION_SETTING_ADDR) - 1u);
    soe_nz16(r, r->a);
    if ((int16_t)r->a >= 0) {
        goto at_8749;
    }
    SOE_AT(0x8746);
    goto at_867A;
at_8749:
    SOE_AT(0x8749);
    ABS16(r, BOY_AI_AGGRESSION_SETTING_ADDR) = r->a;
    goto at_867A;
at_877E:
    SOE_AT(0x877E);
    if ((r->a & 0x8000u) == 0) {
        goto at_879E;
    }
    SOE_AT(0x8783);
    saved_a_3 = r->a;
    SOE_PUSH(0x8783, saved_a_3);
    saved_x_3 = r->x;
    SOE_PUSH(0x8784, saved_x_3);
    saved_y_3 = r->y;
    SOE_PUSH(0x8785, saved_y_3);
    r->a = 0x0012u;
    soe_nz16(r, r->a);
    play_sound_bind(soe_pass(r));
    r->a = (ABS16(r, RING_MENU_CALLER_CHAR_INDEX_ADDR) + 2u) & 7u;
    ABS16(r, RING_MENU_CALLER_CHAR_INDEX_ADDR) = r->a;
    r->x = saved_x_3;
    r->y = saved_y_3;
    soe_nz16(r, r->a);
    goto at_867A;
at_879E:
    SOE_AT(0x879E);
    soe_bit_imm(r, r->a, 0x5000u);
    if ((r->a & 0x5000u) == 0) {
        goto at_87B1;
    }
    SOE_AT(0x87A3);
    saved_a_4 = r->a;
    SOE_PUSH(0x87A3, saved_a_4);
    saved_x_4 = r->x;
    SOE_PUSH(0x87A4, saved_x_4);
    saved_y_4 = r->y;
    SOE_PUSH(0x87A5, saved_y_4);
    r->a = 0x0012u;
    soe_nz16(r, r->a);
    play_sound_bind(soe_pass(r));
    r->a = saved_a_4;
    r->x = saved_x_4;
    r->y = saved_y_4;
    soe_nz16(r, r->a);
    return;
at_87B1:
    SOE_AT(0x87B1);
    goto at_867A;
}
