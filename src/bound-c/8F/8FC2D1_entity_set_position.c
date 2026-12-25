/* Reconstructed from Secret of Evermore (USA) [$8FC2D1..$8FC376].
 * Verification: Gate G1 (reference + fuzzed wram, regs, P).
 */

#include "soe.h"

void tile_property_at_pixel_xy_bind(soe_regs r);   /* $90:9815 */
void update_entity_plane_bind(soe_regs r);   /* $8F:A914 */
void entity_set_position_with_z_bind(soe_regs r);   /* $8F:C2E4 */

static inline void set_nz16(soe_regs r, uint16_t v) {
    r->p = (uint8_t)((r->p & ~(SOE_FLAG_N | SOE_FLAG_Z)) |
                     (v == 0 ? SOE_FLAG_Z : 0) |
                     ((v & 0x8000u) ? SOE_FLAG_N : 0));
}

static inline void cmp16(soe_regs r, uint16_t a, uint16_t b) {
    uint16_t d = (uint16_t)(a - b);
    r->p = (uint8_t)((r->p & ~(SOE_FLAG_N | SOE_FLAG_Z | SOE_FLAG_C)) |
                     (a >= b ? SOE_FLAG_C : 0) |
                     (d == 0 ? SOE_FLAG_Z : 0) |
                     ((d & 0x8000u) ? SOE_FLAG_N : 0));
}

SOE_ENTRY_DB(entity_set_position, 0x8FC2E4)

/* The body is a draft (tools/c-to-rom/draft.mts --replace): the hand-written one was off where the recordings do not go
 * (the recomp's bind check: registers, flags or clocks). */
SOE_BIND(entity_set_position, 0x8FC2D1, RTL)
{
    SOE_AT(0xC2D1);
    r->y = DP16(r, 0x4Cu);
    r->a = ABSI16(r, 0x0018u, r->y);
    DP16(r, 0x44u) = r->a;
    r->x = DP16(r, 0x46u);
    r->y = DP16(r, 0x48u);
    soe_nz16(r, r->y);
    tile_property_at_pixel_xy_bind(soe_pass(r));
    update_entity_plane_bind(soe_pass(r));
    entity_set_position_with_z_bind(soe_pass(r));
}
