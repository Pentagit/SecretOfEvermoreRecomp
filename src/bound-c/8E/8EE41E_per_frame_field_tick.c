/*
 * $8E:E41E per_frame_field_tick, RTL, 16-bit A, 16-bit X and Y.
 * Per-frame field tick.
 *
 * Bumps the 32-bit frame counter $0B19, runs the per-frame subsystems, then map effects ($90:9839) and the entity draw
 * pass ($8F:C61E); 7 callers (static: REA/Ghidra spike v0.201.7, likely)
 *
 * Drafted from the asm by tools/c-to-rom/draft.mts; the description is the knowledge entry's (likely).
 */
#include "soe.h"
#include "soe_ram.h"

void audio_master_volume_fade_tick_bind(soe_regs r);   /* $8E:E5FC */
void audio_music_fade_step_bind(soe_regs r);   /* $8C:8619 */
void field_cutscene_dialogue_sound_cleanup_bind(soe_regs r);   /* $8F:89A3 */
void dialogue_queue_tick_bind(soe_regs r);   /* $8C:C436 */
void screen_flash_effect_timer_tick_bind(soe_regs r);   /* $90:98ED */
void oam_finalize_and_blank_unused_bind(soe_regs r);   /* $80:8FEE */

SOE_OWN_DB(per_frame_field_tick)

SOE_BIND(per_frame_field_tick, 0x8EE41E, RTL)
{
    uint8_t caller_db;
    uint16_t saved_x;
    uint16_t saved_y;
    uint16_t saved_a;

    SOE_AT(0xE41E);
    caller_db = r->db;
    r->db = 0x8Eu;
    saved_x = r->x;
    saved_y = r->y;
    r->a = DP16(r, 0x7Eu);
    saved_a = r->a;
    SOE_PUSH(0xE425, saved_a);
    soe_nz16(r, r->a);
    soe_call_rtl(0x8CF121u, r);   /* joypad_sequence_matcher */
    r->a = RAM16(GAMEPLAY_FLAGS_22EA_ADDR);
    if ((r->a & 8u) != 0) {
        SOE_AT(0xE433);
        r->a = RAM16(JOYPAD1_HELD_ADDR);
        if ((r->a & 0x1000u) != 0) {
            SOE_AT(0xE43B);
            RAM16(GAMEPLAY_FLAGS_22EA_ADDR) |= 0x0020u;
        }
    }
    SOE_AT(0xE446);
    RAM16(FIELD_FRAME_COUNTER_ADDR)++;
    if (RAM16(FIELD_FRAME_COUNTER_ADDR) == 0) {
        SOE_AT(0xE44B);
        RAM16(FIELD_FRAME_COUNTER_ADDR + 2u)++;
    }
    SOE_AT(0xE44E);
    r->a = RAM16(PLAYER_DAMAGE_REACTION_ACTOR_ADDR);
    soe_nz16(r, r->a);
    if (r->a != 0) {
        SOE_AT(0xE453);
        soe_cmp16(r, r->a, 0xFFFFu);
        if (r->a == 0xFFFFu) {
            goto at_E470;
        }
        SOE_AT(0xE458);
        soe_call_rtl(0x8EE124u, r);   /* field_cutscene_freeze_init_and_entities_deactivate */
    }
    SOE_AT(0xE45C);
    soe_call_rtl(0x8CCFFDu, r);   /* script_scheduler_pass */
    soe_call_rtl(0x91C73Fu, r);   /* spell_barrier_shield_state_machine_dispatcher */
    soe_call_rtl(0x8FAFAEu, r);   /* entity_physics_and_gravity_tick */
    soe_call_rtl(0x91BB95u, r);   /* entities_active_list_dirty_refresh */
    soe_call_rtl(0x8F9535u, r);   /* field_ambient_animation_and_screen_effects_tick */
at_E470:
    SOE_AT(0xE470);
    audio_master_volume_fade_tick_bind(soe_pass(r));
    audio_music_fade_step_bind(soe_pass(r));
    field_cutscene_dialogue_sound_cleanup_bind(soe_pass(r));
    soe_call_rtl(0x8CC6CBu, r);   /* field_transient_effects_and_particles_oam_render */
    soe_call_rtl(0x909839u, r);   /* per_frame_map_effects */
    r->a = RAM16(RING_MENU_ALCH_ALIGN_PAD_ADDR);
    soe_nz16(r, r->a);
    if (r->a != 0) {
        SOE_AT(0xE489);
        r->y = 0x0DEBu;
        soe_nz16(r, r->y);
        soe_call_rtl(0x9080D2u, r);   /* entity_anim_frame_advance_step */
    }
    SOE_AT(0xE490);
    soe_call_rtl(0x8FC61Eu, r);   /* mode7_vehicle_cockpit_overlay_sprites */
    soe_call_rtl(0x9198EEu, r);   /* alchemy_all_slots_frame_tick */
    soe_call_rtl(0x90DB9Eu, r);   /* entity_shadow_oam_sprite_render */
    soe_call_rtl(0x90D7DDu, r);   /* particle_emitter_timeline_step_and_palette_lerp */
    dialogue_queue_tick_bind(soe_pass(r));
    soe_call_rtl(0x8096BBu, r);   /* update_entity_physics */
    screen_flash_effect_timer_tick_bind(soe_pass(r));
    oam_finalize_and_blank_unused_bind(soe_pass(r));
    soe_call_rtl(0x8F9817u, r);   /* field_spare_time_loop */
    DP16(r, 0x7Eu) = saved_a;
    r->db = caller_db;
    r->a = saved_a;
    r->x = saved_x;
    r->y = saved_y;
    soe_nz8(r, caller_db);
}
