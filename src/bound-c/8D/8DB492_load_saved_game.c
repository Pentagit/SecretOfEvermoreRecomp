/*
 * $8D:B492 load_saved_game, RTL, 16-bit A, 16-bit X and Y.
 * Load path: load the chosen save and set up the field.
 *
 * The load path of a saved game: sets up the field, loads the chosen slot (`save_slot_load`, `$8D:B4FA`, the call at
 * `$8D:B4DD`), then asks for the saved Dog form and weapon to be applied as the first room loads (`DOG_FORM_REQUEST`,
 * `WEAPON_REQUEST`). The session start (`gameplay_session_subsystems_init`, from `$80:8C74`) runs after it. The Party
 * tab's two-boys code hooks the slot load (`second_load`, docs/2p/two-player-mode.md). Previously listed as alignment
 * padding, wrongly.
 *
 * Drafted from the asm by tools/c-to-rom/draft.mts; the description is the knowledge entry's (likely).
 */
#include "soe.h"
#include "soe_ram.h"

void wram_game_state_dma_zero_fill_bind(soe_regs r);   /* $80:8D4D */
void ring_menu_load_icon_palette_attributes_bind(soe_regs r);   /* $8D:A07F */
void font_metrics_table_setup_bind(soe_regs r);   /* $8C:9DAF */

SOE_ENTRY_DB(load_saved_game, 0x808D4D, 0x8CAB10, 0x8C9DAF)

SOE_BIND(load_saved_game, 0x8DB492, RTL)
{
    uint8_t saved_a;

    SOE_AT(0xB492);
    soe_set_a8(r, RAM8(ROOM_TRANSITION_AND_SCRIPT_FLAGS_22EB_ADDR) & 2u);
    saved_a = SOE_A8(r);
    SOE_PUSH(0xB49A, saved_a);
    soe_nz8(r, SOE_A8(r));
    wram_game_state_dma_zero_fill_bind(soe_pass(r));
    RAM16(TRANSITION_ENTER_DIRECTION_ADDR) = 0x000Fu;
    r->a = 0x000Fu;
    RAM8(ROOM_TRANSITION_AND_SCRIPT_FLAGS_22EB_ADDR) = saved_a;
    soe_set_a8(r, saved_a);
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
    soe_call_rtl(0x8DB4FAu, r);   /* save_slot_load */
    RAM16(ROOM_METATILE_DESCRIPTOR_PTR_ADDR) = RAM16(DOG_FORM_INDEX_ADDR);
    RAM16(ROOM_TILESET_GRAPHIC_BANK_ADDR) = ABS16(r, EQUIPPED_WEAPON_ADDR);
    ABS16(r, STATUS_EFFECTS_FRAME_COUNTER_ADDR) = 1u;
    r->a = 1u;
    soe_nz16(r, r->a);
    soe_call_rtl(0x8EE4E2u, r);   /* enter_room */
}
