/*
 * $91:BE05 ambient_weather_particles_frame_tick, RTL, 16-bit A, 16-bit X and Y.
 * Ambient weather particle physics and screen-wrap simulation tick.
 *
 * Advances the ambient weather particle engine by one simulation frame. Ticks gravity and fall physics (`$91:BE42`),
 * horizontal wind drift (`$91:BF56`), screen boundary wrapping (`$91:C0BA`), foreground collision/depth sorting
 * (`$91:C11F`), and commits active particles to OAM (`$91:C15B`). Alternates particle double-buffer base `$14EE ^= $80`
 * and synchronizes particle tracking coordinates from camera scroll registers `$010E` and `$0110`.
 *
 * Drafted from the asm by tools/c-to-rom/draft.mts; the description is the knowledge entry's (confirmed).
 */
#include "soe.h"
#include "soe_ram.h"

void spell_projectile_boundary_reflection_physics_bind(soe_regs r);   /* $91:C0BA */

SOE_OWN_DB(ambient_weather_particles_frame_tick)

SOE_BIND(ambient_weather_particles_frame_tick, 0x91BE05, RTL)
{
    uint8_t caller_db;

    SOE_AT(0xBE05);
    caller_db = r->db;
    r->db = 0x7Eu;
    soe_nz8(r, 0x7Eu);
    soe_call_rts(0x91BE42u, r);   /* projectile_bounding_box_offset_and_translate */
    soe_call_rts(0x91BF56u, r);   /* projectile_homing_trajectory_and_jitter_tick */
    spell_projectile_boundary_reflection_physics_bind(soe_pass(r));
    soe_call_rts(0x91C11Fu, r);   /* weather_particle_tile_dma_upload */
    soe_call_rts(0x91C15Bu, r);   /* weather_particle_random_coordinate_roll */
    r->a = RAM16(WEATHER_PARTICLE_SLOT_INDEX_ADDR) ^ 0x0080u;
    RAM16(WEATHER_PARTICLE_SLOT_INDEX_ADDR) = r->a;
    soe_cmp16(r, r->a, RAM16(WEATHER_PARTICLE_BUFFER_ADDR));
    if (r->a != RAM16(WEATHER_PARTICLE_BUFFER_ADDR)) {
        SOE_AT(0xBE40);
        r->db = caller_db;
        soe_nz8(r, caller_db);
        return;
    }
    SOE_AT(0xBE28);
    RAM16(WEATHER_CAMERA_PREV_X_ADDR) = RAM16(WEATHER_CAMERA_CURR_X_ADDR);
    RAM16(WEATHER_CAMERA_CURR_X_ADDR) = RAM16(PPU_SHADOW_BG1HOFS_ADDR);
    RAM16(WEATHER_PARTICLE_PREV_Y_ADDR) = RAM16(WEATHER_PARAMS_ALIGN_PAD_ADDR);
    r->a = RAM16(PPU_SHADOW_BG1VOFS_ADDR);
    RAM16(WEATHER_PARAMS_ALIGN_PAD_ADDR) = r->a;
    SOE_AT(0xBE40);
    r->db = caller_db;
    soe_nz8(r, caller_db);
}
