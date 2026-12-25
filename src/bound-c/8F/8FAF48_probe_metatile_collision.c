/*
 * $8F:AF48 — probe_metatile_collision (RTL)
 */

#include "soe.h"

void camera_frustum_cull_test_bind(soe_regs r);   /* $90:9545 */
void tile_property_at_pixel_xy_bind(soe_regs r);   /* $90:9815 */
void elevation_plane_transition_gate_bind(soe_regs r);   /* $8F:A946 */
void entity_collision_check_bind(soe_regs r);   /* $8F:B46D */
void update_entity_plane_bind(soe_regs r);   /* $8F:A914 */

SOE_ENTRY_DB(probe_metatile_collision, 0x909561, 0x8FB46D)

/* The body is a draft (tools/c-to-rom/draft.mts --replace): the hand-written one was off where the recordings do not go
 * (the recomp's bind check: registers, flags or clocks). */
SOE_BIND(probe_metatile_collision, 0x8FAF48, RTL)
{
    SOE_AT(0xAF48);
    DP16(r, 0x44u) = ABSI16(r, 0x0018u, r->y);
    r->a = ABSI16(r, 0x0010u, r->y);
    r->p = (uint8_t)((r->p & ~SOE_N) | ((int16_t)r->a < 0 ? SOE_N : 0));
    if ((r->a & 0x0800u) == 0) {
        SOE_AT(0xAF55);
        if ((r->a & 0x0480u) == 0) {
            SOE_AT(0xAF8E);
            r->x = DP16(r, 0x46u);
            r->y = DP16(r, 0x48u);
            soe_nz16(r, r->y);
            tile_property_at_pixel_xy_bind(soe_pass(r));
            elevation_plane_transition_gate_bind(soe_pass(r));
            if (!(r->p & SOE_C)) {
                SOE_AT(0xAFAB);
                r->y = DP16(r, 0x4Cu);
                soe_nz16(r, r->y);
                return;
            }
            SOE_AT(0xAF9C);
            soe_call_rtl(0x909561u, r);   /* entity_screen_tile_projection */
            if (!(r->p & SOE_C)) {
                SOE_AT(0xAFAB);
                r->y = DP16(r, 0x4Cu);
                soe_nz16(r, r->y);
                return;
            }
            SOE_AT(0xAFA2);
            entity_collision_check_bind(soe_pass(r));
            if (!(r->p & SOE_C)) {
                SOE_AT(0xAFAB);
                r->y = DP16(r, 0x4Cu);
                soe_nz16(r, r->y);
                return;
            }
            SOE_AT(0xAFA8);
            r->y = DP16(r, 0x4Cu);
            soe_nz16(r, r->y);
            return;
        }
        SOE_AT(0xAF5A);
        soe_bit_imm(r, r->a, 0x0400u);
        if ((r->a & 0x0400u) == 0) {
            SOE_AT(0xAF77);
            r->x = DP16(r, 0x46u);
            r->y = DP16(r, 0x48u);
            soe_nz16(r, r->y);
            tile_property_at_pixel_xy_bind(soe_pass(r));
            elevation_plane_transition_gate_bind(soe_pass(r));
            if (!(r->p & SOE_C)) {
                SOE_AT(0xAFAB);
                r->y = DP16(r, 0x4Cu);
                soe_nz16(r, r->y);
                return;
            }
            SOE_AT(0xAF85);
            soe_call_rtl(0x909561u, r);   /* entity_screen_tile_projection */
            if (!(r->p & SOE_C)) {
                SOE_AT(0xAFAB);
                r->y = DP16(r, 0x4Cu);
                soe_nz16(r, r->y);
                return;
            }
            SOE_AT(0xAF8B);
            r->y = DP16(r, 0x4Cu);
            soe_nz16(r, r->y);
            return;
        }
        SOE_AT(0xAF5F);
        camera_frustum_cull_test_bind(soe_pass(r));
        if (!(r->p & SOE_C)) {
            SOE_AT(0xAFAB);
            r->y = DP16(r, 0x4Cu);
            soe_nz16(r, r->y);
            return;
        }
        SOE_AT(0xAF65);
    }
    SOE_AT(0xAF67);
    r->x = DP16(r, 0x46u);
    r->y = DP16(r, 0x48u);
    soe_nz16(r, r->y);
    tile_property_at_pixel_xy_bind(soe_pass(r));
    update_entity_plane_bind(soe_pass(r));
    r->y = DP16(r, 0x4Cu);
    soe_nz16(r, r->y);
    soe_carry(r, true);
}
