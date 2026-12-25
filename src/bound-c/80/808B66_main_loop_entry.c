/*
 * $80:8B66 main_loop_entry, RTL, 16-bit A, 16-bit X and Y.
 * Main loop entry (the reset handler jumps here).
 *
 * Initializes battery SRAM check ($30:6001, $0B3B), establishes spinlock handshake with SPC700 ($8C:81FD), reads initial
 * room ID from ROM pointer $92:8002 into $0ADB, and calls enter_room $8E:E4E2. Then enters the continuous 60 Hz frame
 * execution loop at $80:8BB5 synchronized by wait_for_frame $80:858C.
 *
 * Drafted from the asm by tools/c-to-rom/draft.mts; the description is the knowledge entry's (confirmed).
 */
#include "soe.h"
#include "soe_ram.h"

void field_screen_ppu_layers_and_hud_vram_init_bind(soe_regs r);   /* $8E:E08B */
void strcpy_24bit_pointers_bind(soe_regs r);   /* $80:B149 */
void oam_finalize_and_blank_unused_bind(soe_regs r);   /* $80:8FEE */

SOE_ENTRY_DB(main_loop_entry, 0x808E9A, 0x8DC905, 0x8C81FD, 0x8EE08B, 0x808CB5, 0x8DC953, 0x80858C, 0x8DB492, 0x808CC9, 0x8D8000)

SOE_BIND(main_loop_entry, 0x808B66, RTL)
{
    SOE_AT(0x8B66);
    soe_call_rtl(0x808E9Au, r);   /* map_decompression_terrain_collision_words_dma */
    r->a = LONG16(0x306001u) & 7u;
    ABS16(r, ACTIVE_SAVE_SLOT_ADDR) = r->a;
    soe_nz16(r, r->a);
    soe_call_rtl(0x8DC905u, r);   /* sram_verify_all_save_slots */
    if (!(r->p & SOE_Z)) {
        goto at_8B9E;
    }
    SOE_AT(0x8B7C);
    RAM16(GAMEPLAY_FLAGS_22EA_ADDR) = 4u | RAM16(GAMEPLAY_FLAGS_22EA_ADDR);
    LONG16(0x306000u) = 1u;
    r->a = 0x0016u;
    r->x = 1u;
    r->y = ROM16(0xC459A2u + 1u) & 0x00FFu;
    soe_nz16(r, r->a);
    soe_call_rtl(0x8C81FDu, r);   /* apu_command_handshake */
at_8B9E:
    SOE_AT(0x8B9E);
    SOE_AT(0x8BB1);
    soe_call_rtl(0x80B394u, r);   /* boot_new_game_start_room */
at_8BB5:
    SOE_AT_LOOP(0x8BB5, r);
    soe_call_rtl(0x809685u, r);   /* init_entity_pool */
    field_screen_ppu_layers_and_hud_vram_init_bind(soe_pass(r));
    DP16(r, 0x22u) = 0x2210u;
    DP16(r, 0x24u) = 0x007Eu;
    DP16(r, 0x26u) = 0x60ABu;
    DP16(r, 0x28u) = 0x00C4u;
    r->a = 0x00C4u;
    soe_nz16(r, r->a);
    strcpy_24bit_pointers_bind(soe_pass(r));
    DP16(r, 0x22u) = 0x2234u;
    DP16(r, 0x24u) = 0x007Eu;
    DP16(r, 0x26u) = 0x8CADu;
    DP16(r, 0x28u) = 0x0080u;
    r->a = 0x0080u;
    soe_nz16(r, r->a);
    strcpy_24bit_pointers_bind(soe_pass(r));
    r->a = RAM16(ROOM_TRANSITION_AND_SCRIPT_FLAGS_22EB_ADDR);
    r->p = (uint8_t)((r->p & ~SOE_N) | ((int16_t)r->a < 0 ? SOE_N : 0));
    soe_bit_imm(r, r->a, 4u);
    if ((r->a & 4u) == 0) {
        goto at_8BF9;
    }
    SOE_AT(0x8BF6);
    goto at_8C70;
at_8BF9:
    SOE_AT(0x8BF9);
    r->a = RAM16(GAMEPLAY_FLAGS_22EA_ADDR);
    r->p = (uint8_t)((r->p & ~SOE_N) | ((int16_t)r->a < 0 ? SOE_N : 0));
    soe_bit_imm(r, r->a, 4u);
    if ((r->a & 4u) != 0) {
        goto at_8C02;
    }
    SOE_AT(0x8C2A);
    soe_call_rtl(0x808CB5u, r);   /* dialogue_and_font_subsystem_init */
    r->x = LONG16(0x306000u);
    r->a = 0x0016u;
    r->y = ROM16(0xC459A2u + r->x) & 0x00FFu;
    soe_nz16(r, r->a);
    soe_call_rtl(0x8C81FDu, r);   /* apu_command_handshake */
    soe_call_rtl(0x8DC953u, r);   /* title_screen_save_slot_stats_formatter */
    oam_finalize_and_blank_unused_bind(soe_pass(r));
    soe_call_rtl(0x80858Cu, r);   /* wait_for_nmi */
    r->a = 0x0015u;
    soe_nz16(r, r->a);
    soe_call_rtl(0x8C828Fu, r);   /* play_music_track */
    ABS16(r, JOYPAD1_TRIGGERED_ADDR) = 0u;
    ABS16(r, AUDIO_TARGET_VOLUME_ADDR) = 0x800Fu;
    r->a = 0x800Fu;
    soe_nz16(r, r->a);
    soe_call_rtl(0x8DCD5Eu, r);   /* save_menu_load_game_select_loop */
    if (!(r->p & SOE_C)) {
        goto at_8C70;
    }
    SOE_AT(0x8C64);
    soe_call_rtl(0x8EE592u, r);   /* room_transition_audio_fadeout_and_dsp_reset */
    field_screen_ppu_layers_and_hud_vram_init_bind(soe_pass(r));
    soe_call_rtl(0x8DB492u, r);   /* load_saved_game */
    return;
at_8C70:
    SOE_AT_LOOP(0x8C70, r);
    soe_call_rtl(0x8EE592u, r);   /* room_transition_audio_fadeout_and_dsp_reset */
    soe_call_rtl(0x808CC9u, r);   /* gameplay_session_subsystems_init */
    r->a = ROM16(0x928002u);
    ABS16(r, CURRENT_ROOM_ID_ADDR) = r->a;
    soe_nz16(r, r->a);
    soe_call_rtl(0x8EE4E2u, r);   /* enter_room */
    r->a = RAM16(ROOM_TRANSITION_AND_SCRIPT_FLAGS_22EB_ADDR);
    if ((r->a & 4u) == 0) {
        goto at_8C96;
    }
    SOE_AT(0x8C8C);
    r->a &= 0xFFFBu;
    RAM16(ROOM_TRANSITION_AND_SCRIPT_FLAGS_22EB_ADDR) = r->a;
    soe_nz16(r, r->a);
    goto at_8BB5;
at_8C96:
    SOE_AT(0x8C96);
    RAM16(ROOM_TRANSITION_AND_SCRIPT_FLAGS_22EB_ADDR) |= 2u;
    r->a = RAM16(GAMEPLAY_FLAGS_22EA_ADDR);
    r->p = (uint8_t)((r->p & ~SOE_N) | ((int16_t)r->a < 0 ? SOE_N : 0));
    soe_bit_imm(r, r->a, 0x0040u);
    if ((r->a & 0x0040u) == 0) {
        goto at_8C70;
    }
    SOE_AT(0x8CAA);
at_8C02:
    SOE_AT(0x8C02);
    soe_call_rtl(0x808CB5u, r);   /* dialogue_and_font_subsystem_init */
    soe_call_rtl(0x8D8000u, r);   /* title_screen_load_game_menu_layout_init */
    r->a = 0x0015u;
    soe_nz16(r, r->a);
    soe_call_rtl(0x8C828Fu, r);   /* play_music_track */
    ABS16(r, JOYPAD1_TRIGGERED_ADDR) = 0u;
    ABS16(r, AUDIO_TARGET_VOLUME_ADDR) = 0x800Fu;
    DP16(r, 0x22u) = 0x2210u;
    DP16(r, 0x24u) = 0x007Eu;
    r->a = 0x007Eu;
    soe_nz16(r, r->a);
    soe_call_rtl(0x8D82CBu, r);   /* menu_string_table_entry_lookup_or_fallback */
    goto at_8C70;
}
