/*
 * $80:8CC9 gameplay_session_subsystems_init, RTL, 16-bit A, 16-bit X and Y.
 * Gameplay session and engine subsystems initializer.
 *
 * Master initialization routine for starting a new game or resuming a loaded save session, initializing memory buffers,
 * script VM state, combat tables, inventory structures, and map trigger systems.
 *
 * Drafted from the asm by tools/c-to-rom/draft.mts; the description is the knowledge entry's (likely).
 */
#include "soe.h"
#include "soe_ram.h"

void field_screen_ppu_layers_and_hud_vram_init_bind(soe_regs r);   /* $8E:E08B */
void wram_game_state_dma_zero_fill_bind(soe_regs r);   /* $80:8D4D */
void script_spawn_room_enter_script_bind(soe_regs r);   /* $8C:CE2A */
void ring_menu_load_icon_palette_attributes_bind(soe_regs r);   /* $8D:A07F */
void font_metrics_table_setup_bind(soe_regs r);   /* $8C:9DAF */

SOE_ENTRY_DB(gameplay_session_subsystems_init, 0x8EE08B, 0x808D4D, 0x8CAB10, 0x8C9DAF)

SOE_BIND(gameplay_session_subsystems_init, 0x808CC9, RTL)
{
    uint8_t saved_a;
    uint8_t saved_a_2;
    uint8_t saved_a_3;
    uint8_t saved_a_4;

    SOE_AT(0x8CC9);
    soe_call_rtl(0x809685u, r);   /* init_entity_pool */
    field_screen_ppu_layers_and_hud_vram_init_bind(soe_pass(r));
    saved_a = RAM8(ROOM_TRANSITION_MODE_ADDR) & 0x20u;
    SOE_PUSH(0x8CD9, saved_a);
    saved_a_2 = RAM8(GAMEPLAY_FLAGS_22EA_ADDR) & 4u;
    SOE_PUSH(0x8CE0, saved_a_2);
    saved_a_3 = RAM8(ROOM_TRANSITION_AND_SCRIPT_FLAGS_22EB_ADDR) & 4u;
    SOE_PUSH(0x8CE7, saved_a_3);
    soe_set_a8(r, RAM8(ROOM_TRANSITION_AND_SCRIPT_FLAGS_22EB_ADDR) & 2u);
    saved_a_4 = SOE_A8(r);
    SOE_PUSH(0x8CEE, saved_a_4);
    soe_nz8(r, SOE_A8(r));
    wram_game_state_dma_zero_fill_bind(soe_pass(r));
    script_spawn_room_enter_script_bind(soe_pass(r));
    RAM8(ROOM_TRANSITION_AND_SCRIPT_FLAGS_22EB_ADDR) = saved_a_4;
    RAM8(ROOM_TRANSITION_AND_SCRIPT_FLAGS_22EB_ADDR) = saved_a_3 | RAM8(ROOM_TRANSITION_AND_SCRIPT_FLAGS_22EB_ADDR);
    RAM8(GAMEPLAY_FLAGS_22EA_ADDR) = saved_a_2 | RAM8(GAMEPLAY_FLAGS_22EA_ADDR);
    soe_set_a8(r, saved_a | RAM8(ROOM_TRANSITION_MODE_ADDR));
    RAM8(ROOM_TRANSITION_MODE_ADDR) = SOE_A8(r);
    soe_nz8(r, SOE_A8(r));
    ring_menu_load_icon_palette_attributes_bind(soe_pass(r));
    soe_call_rtl(0x8FB1ACu, r);   /* combat_hitbox_tables_and_collision_init */
    soe_call_rtl(0x8F803Cu, r);   /* party_records_from_templates */
    soe_call_rtl(0x8E9A86u, r);   /* init_equipment_screen_slots */
    ABS16(r, GAME_BOOT_SIGNATURE_ADDR) = 0x19A4u;
    ABS16(r, NEW_GAME_INIT_FLAG_ADDR) = 0u;
    r->a = 0x19A4u;
    soe_nz16(r, r->a);
    soe_call_rtl(0x8C9DE7u, r);   /* dialogue_window_init_line_wrap_table */
    soe_call_rtl(0x91CC15u, r);   /* alchemy_inventory_slots_clear */
    soe_call_rtl(0x8CAB10u, r);   /* window_system_reset_and_buffers_clear */
    r->x = 0u;
    soe_nz16(r, r->x);
    font_metrics_table_setup_bind(soe_pass(r));
    ABS16(r, PLAYER_DAMAGE_REACTION_ACTOR_ADDR) = 0u;
}
