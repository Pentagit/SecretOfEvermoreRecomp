/*
 * $80:D22D hud_window_oam_setup, RTS, 16-bit A, 16-bit X and Y.
 * HUD and dialogue window Low OAM layout and attributes setup.
 *
 * Master setup routine for dialogue and HUD window border sprites in Low OAM. Initializes horizontal 64-sprite layout
 * via `$80:D508`, applies tile indices, and commits palette and layer priority flags.
 *
 * Drafted from the asm by tools/c-to-rom/draft.mts; the description is the knowledge entry's (confirmed).
 */
#include "soe.h"
#include "soe_ram.h"

SOE_BIND(hud_window_oam_setup, 0x80D22D, RTS)
{
    SOE_AT(0xD22D);
    soe_call_rts(0x80D508u, r);   /* oam_init_hud_window_sprite_grid */
    soe_call_rts(0x80D537u, r);   /* low_oam_hud_window_attribute_fill */
    soe_call_rts(0x80D23Au, r);   /* mode7_compass_and_horizon_hud_sprite_render */
    soe_call_rts(0x80D58Bu, r);   /* mode7_flight_hud_indicator_oam_formatter */
}
