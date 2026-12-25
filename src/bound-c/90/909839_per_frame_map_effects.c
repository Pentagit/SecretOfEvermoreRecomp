/*
 * $90:9839 per_frame_map_effects, RTL, 16-bit A, 16-bit X and Y.
 * Per-frame map effects.
 *
 * Family reload, cut grass, screen shake offsets ($90:98A5) and the $7E23C9 state (static: REA/Ghidra spike v0.201.7,
 * guess)
 *
 * Drafted from the asm by tools/c-to-rom/draft.mts; the description is the knowledge entry's (guess).
 */
#include "soe.h"
#include "soe_ram.h"

void screen_shake_jitter_bind(soe_regs r);   /* $90:98A5 */

SOE_ENTRY_DB(per_frame_map_effects, 0x90A41C, 0x9098A5, 0x9098FA)

SOE_BIND(per_frame_map_effects, 0x909839, RTL)
{
    uint16_t before;

    SOE_AT(0x9839);
    soe_call_rtl(0x90CBB3u, r);   /* reload_families_when_a_script_changes_map_palett */
    soe_call_rtl(0x90A41Cu, r);   /* raster_irq_timer_poll_countdown */
    soe_call_rtl(0x90A1B4u, r);   /* map_anim_tile_channel_tick_and_vram_stream */
    soe_call_rtl(0x90A6EFu, r);   /* cuttable_grass_drain_pending_swaps */
    screen_shake_jitter_bind(soe_pass(r));
    r->a = RAM16(WEATHER_EFFECT_STATE_ADDR);
    soe_nz16(r, r->a);
    if (r->a != 0) {
        SOE_AT(0x9853);
        if (r->p & SOE_N) {
            SOE_AT(0x986B);
            RAM16(WEATHER_EFFECT_STATE_ADDR) = r->d;
            r->a = r->d;
            soe_nz16(r, r->a);
            soe_call_rtl(0x808E52u, r);   /* obj_tile_lru_cache_reclaim_orphaned_slots */
        } else {
            SOE_AT(0x9855);
            r->a--;
            soe_nz16(r, r->a);
            if (r->a == 0) {
                SOE_AT(0x985E);
                RAM16(WEATHER_EFFECT_STATE_ADDR) = 2u;
                r->a = 2u;
                soe_nz16(r, r->a);
                soe_call_rtl(0x91BDC4u, r);   /* ambient_weather_particles_init */
            } else {
                SOE_AT(0x9858);
                soe_call_rtl(0x91BE05u, r);   /* ambient_weather_particles_frame_tick */
            }
        }
    }
    SOE_AT(0x987A);
    soe_call_rtl(0x909E93u, r);   /* camera_viewport_overworld_scroll_and_clamp */
    r->a = RAM16(CAMERA_SCROLL_MODE_ADDR);
    before = r->a;
    r->a = (uint16_t)(before << 1);
    r->x = r->a;
    SOE_LOAD(0x9883, r->x);
    soe_nz16(r, r->x);
    soe_carry(r, (before & 0x8000u) != 0);
    soe_call_rts(0x900000u | LONG16(0x900000u | (0x8E68u + r->x)), r);
    soe_call_rts(0x9098FAu, r);   /* hud_compass_needle_update */
    soe_call_rts(0x90A4A6u, r);   /* hud_minimap_vram_blit */
}
