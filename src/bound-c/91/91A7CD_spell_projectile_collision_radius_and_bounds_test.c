/*
 * $91:A7CD spell_projectile_collision_radius_and_bounds_test, RTS, 16-bit A, 16-bit X and Y.
 * Tests spell projectile contact radii against room boundaries and target entity bounds.
 *
 * Low confidence — Tests spell projectile contact radii against room boundaries and target entity bounds.
 *
 * Drafted from the asm by tools/c-to-rom/draft.mts; the description is the knowledge entry's (guess).
 */
#include "soe.h"
#include "soe_ram.h"

SOE_ENTRY_DB(spell_projectile_collision_radius_and_bounds_test, 0x8FC824, 0x9080D2, 0x9081BD)

SOE_BIND(spell_projectile_collision_radius_and_bounds_test, 0x91A7CD, RTS)
{
    uint16_t saved_y;

    SOE_AT(0xA7CD);
    r->a = ABSI16(r, 0x001Au, r->y);
    if (r->a == 0) {
        SOE_AT(0xA7E9);
        r->a = (uint16_t)(ABSI16(r, 0x0014u, r->y) + 2u);
        ABSI16(r, 0x0014u, r->y) = r->a;
        soe_nz16(r, r->a);
        soe_carry(r, true);
        return;
    }
    SOE_AT(0xA7D2);
    if (r->a == 0x0011u) {
        SOE_AT(0xA7D7);
        ABSI16(r, 0x001Au, r->y) = (uint16_t)(r->a - 1u);
        ABSI16(r, 0x0016u, r->y) = 0xFF20u;
        ABSI16(r, 0x0018u, r->y) = 0xFF20u;
        r->a = 0xFF20u;
        soe_nz16(r, r->a);
        soe_carry(r, true);
        return;
    }
    SOE_AT(0xA7F3);
    ABSI16(r, 0x001Au, r->y) = (uint16_t)(r->a - 1u);
    DP16(r, 0x10u) = r->y;
    ABSI16(r, 0x0016u, r->y) += 0x000Eu;
    soe_carry(r, false);
    r->a = soe_adc16(r, ABSI16(r, 0x0018u, r->y), 0x000Eu);
    ABSI16(r, 0x0018u, r->y) = r->a;
    for (;;) {
        SOE_AT_LOOP(0xA80D, r);
        r->a = ABSI16(r, 0x002Eu, r->y);
        if (r->a == 0) {
            SOE_AT(0xA83D);
            r->y = DP16(r, 0x10u);
            soe_nz16(r, r->y);
            soe_carry(r, false);
            return;
        }
        SOE_AT(0xA812);
        saved_y = r->y;
        SOE_PUSH(0xA812, saved_y);
        r->y = r->a;
        soe_nz16(r, r->y);
        soe_call_rtl(0x8FC824u, r);   /* spell_screen_projection_with_elevation */
        r->x = DP16(r, 0x10u);
        DP16(r, 0x02u) = (uint16_t)(ABSI16(r, 0x0016u, r->x) + DP16(r, 0x02u));
        soe_carry(r, false);
        r->a = soe_adc16(r, ABSI16(r, 0x0018u, r->x), DP16(r, 0x04u));
        DP16(r, 0x04u) = r->a;
        DP16(r, 0x06u) = 0xC030u;
        r->a = 0xC030u;
        r->y = r->x;
        soe_nz16(r, r->y);
        soe_call_rtl(0x9080D2u, r);   /* entity_anim_frame_advance_step */
        soe_call_rtl(0x9081BDu, r);   /* anim_record_draw_sprite_to_oam */
        r->y = (uint16_t)(saved_y + 2u);
        soe_nz16(r, r->y);
    }
}
