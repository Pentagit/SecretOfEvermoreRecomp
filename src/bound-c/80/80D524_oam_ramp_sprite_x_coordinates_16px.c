/*
 * $80:D524 oam_ramp_sprite_x_coordinates_16px, RTS, 8-bit A, 16-bit X and Y.
 * Low OAM 16-sprite horizontal coordinate 16px ramp generator.
 *
 * Generates a 16-step horizontal coordinate ramp (0, 16, 32..240 px) across 16 Low OAM sprite descriptors (4-byte
 * stride), establishing a continuous row of 16x16 window border tiles.
 *
 * Drafted from the asm by tools/c-to-rom/draft.mts; the description is the knowledge entry's (confirmed).
 */
#include "soe.h"
#include "soe_ram.h"

SOE_BIND(oam_ramp_sprite_x_coordinates_16px, 0x80D524, RTS)
{
    SOE_AT(0xD524);
    soe_set_a8(r, 0u);
    r->x = 0x0010u;
    soe_nz16(r, r->x);
    do {
        SOE_AT_LOOP(0xD529, r);
        ABSI8(r, DIRECT_PAGE_BLOCK_ADDR, r->y) = SOE_A8(r);
        soe_carry(r, false);
        soe_set_a8(r, soe_adc8(r, SOE_A8(r), 0x10u));
        r->x--;
        r->y += 4u;
        soe_nz16(r, r->x);
    } while (r->x != 0);
    SOE_AT(0xD536);
}
