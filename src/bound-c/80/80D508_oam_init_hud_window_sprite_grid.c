/*
 * $80:D508 oam_init_hud_window_sprite_grid, RTS, 16-bit A, 16-bit X and Y.
 * HUD window 64-sprite Low OAM horizontal grid layout.
 *
 * Initializes a 64-sprite horizontal grid in Low OAM starting at `$7E:ACBE` for dialogue and HUD window borders. Sets
 * data bank to `$7E`, and invokes 16-sprite coordinate generator `$80:D524` four consecutive times to space 64 sprites
 * evenly across the screen.
 *
 * Drafted from the asm by tools/c-to-rom/draft.mts; the description is the knowledge entry's (confirmed).
 */
#include "soe.h"
#include "soe_ram.h"

SOE_OWN_DB(oam_init_hud_window_sprite_grid)

SOE_BIND(oam_init_hud_window_sprite_grid, 0x80D508, RTS)
{
    uint8_t caller_db;

    SOE_AT(0xD508);
    caller_db = r->db;
    r->db = 0x7Eu;
    r->a = 0xACBEu;
    r->y = 0xACBEu;
    soe_nz16(r, r->y);
    r->p |= SOE_M;
    soe_call_rts(0x80D524u, r);   /* oam_ramp_sprite_x_coordinates_16px */
    soe_call_rts(0x80D524u, r);   /* oam_ramp_sprite_x_coordinates_16px */
    soe_call_rts(0x80D524u, r);   /* oam_ramp_sprite_x_coordinates_16px */
    soe_call_rts(0x80D524u, r);   /* oam_ramp_sprite_x_coordinates_16px */
    r->db = caller_db;
    soe_nz8(r, caller_db);
    r->p &= (uint8_t)~SOE_M;
}
