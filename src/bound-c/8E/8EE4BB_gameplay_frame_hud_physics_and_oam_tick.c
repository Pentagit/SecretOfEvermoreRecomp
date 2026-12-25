/*
 * $8E:E4BB gameplay_frame_hud_physics_and_oam_tick, RTL, 16-bit A, 16-bit X and Y.
 * Gameplay frame physics, compass HUD, and OAM finalizer.
 *
 * Composite gameplay frame processor. Ticks background cutscenes (`$8C:C6CB`), updates compass HUD overlay (`$90:9876`),
 * renders Mode 7 vehicle cockpit sprites (`$8F:C61E`), steps entity physics (`$80:96BB`), blanks unused sprite slots in
 * OAM (`$80:8FEE`), and executes the field spare-time idle loop (`$8F:9817`).
 *
 * Drafted from the asm by tools/c-to-rom/draft.mts; the description is the knowledge entry's (confirmed).
 */
#include "soe.h"
#include "soe_ram.h"

void oam_finalize_and_blank_unused_bind(soe_regs r);   /* $80:8FEE */

SOE_OWN_DB(gameplay_frame_hud_physics_and_oam_tick)

SOE_BIND(gameplay_frame_hud_physics_and_oam_tick, 0x8EE4BB, RTL)
{
    uint8_t caller_db;
    uint16_t saved_x;
    uint16_t saved_y;
    uint16_t saved_a;

    SOE_AT(0xE4BB);
    caller_db = r->db;
    r->db = 0x8Eu;
    saved_x = r->x;
    saved_y = r->y;
    r->a = DP16(r, 0x7Eu);
    saved_a = r->a;
    SOE_PUSH(0xE4C2, saved_a);
    soe_nz16(r, r->a);
    soe_call_rtl(0x8CC6CBu, r);   /* field_transient_effects_and_particles_oam_render */
    soe_call_rtl(0x909876u, r);   /* render_map_overlay_compass_hud */
    soe_call_rtl(0x8FC61Eu, r);   /* mode7_vehicle_cockpit_overlay_sprites */
    soe_call_rtl(0x8096BBu, r);   /* update_entity_physics */
    oam_finalize_and_blank_unused_bind(soe_pass(r));
    soe_call_rtl(0x8F9817u, r);   /* field_spare_time_loop */
    DP16(r, 0x7Eu) = saved_a;
    r->db = caller_db;
    r->a = saved_a;
    r->x = saved_x;
    r->y = saved_y;
    soe_nz8(r, caller_db);
}
