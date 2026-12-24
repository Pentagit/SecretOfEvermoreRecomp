/*
 * $90:9876 render_map_overlay_compass_hud, RTL, 16-bit A, 16-bit X and Y.
 * Map overlay dispatcher, compass needle positioning, and minimap HUD tick.
 *
 * Top-level map overlay and navigation HUD tick engine. Dispatches weather particle updates via `$90:9E93`, indexes the
 * map layer renderer jump table at `$8E68,x` based on `$7E:241F`, calculates compass needle rotation and positioning via
 * `$90:98FA`, and commits updated radar tiles to VRAM via `$90:A4A6`. Full disassembly and clean C reconstruction:
 * `docs/disassembly/ui/minimap-radar.md`.
 *
 * Drafted from the asm by tools/c-to-rom/draft.mts; the description is the knowledge entry's (confirmed).
 */
#include "soe.h"
#include "soe_ram.h"

SOE_ENTRY_DB(render_map_overlay_compass_hud, 0x9098FA)

SOE_BIND(render_map_overlay_compass_hud, 0x909876, RTL)
{
    uint16_t before;

    SOE_AT(0x9876);
    DP16(r, 0xC5u) = 0u;
    DP16(r, 0xC7u) = 0u;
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
