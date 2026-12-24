/*
 * $91:A8B5 spell_projectile_screen_anchor_and_oam_dispatch, RTS, 16-bit A, 16-bit X and Y.
 * Updates spell projectile animation frame sequence, calculates elevation, and dispatches to OAM draw.
 *
 * Low confidence — Updates spell projectile animation frame sequence, calculates elevation, and dispatches to OAM draw.
 *
 * Drafted from the asm by tools/c-to-rom/draft.mts; the description is the knowledge entry's (guess).
 */
#include "soe.h"
#include "soe_ram.h"

SOE_ENTRY_DB(spell_projectile_screen_anchor_and_oam_dispatch, 0x9080D2, 0x8FC824)

SOE_BIND(spell_projectile_screen_anchor_and_oam_dispatch, 0x91A8B5, RTS)
{
    uint16_t saved_y;
    uint16_t saved_y_2;

    SOE_AT(0xA8B5);
    r->a = ABS16(r, JOYPAD1_TRIGGERED_ADDR);
    soe_cmp16(r, r->a, 5u);
    if (r->a != 5u) {
        SOE_AT(0xA8BD);
        if (r->p & SOE_C) {
            SOE_AT(0xA8BF);
            r->a = ABS16(r, DYNAMIC_COLLISION_OVERRIDE_COUNT_ADDR);
            soe_nz16(r, r->a);
            if (r->a != 0) {
                SOE_AT(0xA8C4);
                soe_call_rtl(0x9080D2u, r);   /* entity_anim_frame_advance_step */
                r->x = ABSI16(r, 0x0014u, r->y);
                SOE_LOAD(0xA8C8, r->x);
                if (LONG16(0x910002u + r->x) == 0) {
                    SOE_AT(0xA8DF);
                    saved_y = r->y;
                    SOE_PUSH(0xA8DF, saved_y);
                    r->a = ABSI16(r, 0x002Eu, r->y);
                    r->y = r->a;
                    soe_nz16(r, r->y);
                    soe_call_rtl(0x8FC824u, r);   /* spell_screen_projection_with_elevation */
                    r->x = ABSI16(r, 0x0014u, saved_y);
                    SOE_LOAD(0xA8E9, r->x);
                    ABS16(r, SPELL_PROJECTILE_ORIGIN_X_ADDR) = (uint16_t)(LONG16(0x910004u + r->x) + DP16(r, 0x02u));
                    soe_carry(r, false);
                    r->a = soe_adc16(r, LONG16(0x910006u + r->x), DP16(r, 0x04u));
                    ABS16(r, SPELL_PROJECTILE_ORIGIN_Y_ADDR) = r->a;
                    r->y = saved_y;
                } else {
                    SOE_AT(0xA8D1);
                    ABS16(r, SPELL_PROJECTILE_ORIGIN_X_ADDR) = 0x0080u;
                    ABS16(r, SPELL_PROJECTILE_ORIGIN_Y_ADDR) = 0x0070u;
                }
                SOE_AT(0xA900);
                r->a = ABSI16(r, 0x0007u, r->y);
                soe_nz16(r, r->a);
                if (r->a == 0) {
                    SOE_AT(0xA912);
                    soe_carry(r, false);
                    return;
                }
                SOE_AT(0xA905);
                DP16(r, 0x27u) = r->a;
                r->a = ABSI16(r, 0x0006u, r->y);
                DP16(r, 0x26u) = r->a;
                saved_y_2 = r->y;
                SOE_PUSH(0xA90C, saved_y_2);
                soe_nz16(r, r->a);
                soe_call_rtl(0x91A924u, r);   /* spell_projectile_oam_sprite_render */
                r->y = saved_y_2;
                soe_nz16(r, r->y);
                SOE_AT(0xA912);
                soe_carry(r, false);
                return;
            }
        }
    }
    SOE_AT(0xA914);
    ABS16(r, DYNAMIC_COLLISION_OVERRIDE_COUNT_ADDR) = r->d;
    soe_carry(r, false);
    r->a = soe_adc16(r, ABSI16(r, 0x0014u, r->y), 8u);
    ABSI16(r, 0x0014u, r->y) = r->a;
    soe_carry(r, true);
}
