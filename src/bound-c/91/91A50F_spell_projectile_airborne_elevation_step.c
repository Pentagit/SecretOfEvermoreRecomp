/*
 * $91:A50F spell_projectile_airborne_elevation_step, RTS, 16-bit A, 16-bit X and Y.
 * Alchemy spell projectile airborne elevation and trajectory step.
 *
 * Advances the airborne trajectory of projectile-based alchemy spells, updating vertical elevation, calculating screen
 * coordinate projection, and playing trajectory audio.
 *
 * Drafted from the asm by tools/c-to-rom/draft.mts; the description is the knowledge entry's (likely).
 */
#include "soe.h"
#include "soe_ram.h"

void play_sound_bind(soe_regs r);   /* $8C:82DC */

SOE_ENTRY_DB(spell_projectile_airborne_elevation_step, 0x8FC824, 0x9080D2, 0x9081BD)

SOE_BIND(spell_projectile_airborne_elevation_step, 0x91A50F, RTS)
{
    uint16_t saved_y;

    SOE_AT(0xA50F);
    DP16(r, 0x6Cu) = r->y;
    r->y = ABS16(r, ENTITY_PTR_BOY_ADDR);
    soe_nz16(r, r->y);
    soe_call_rtl(0x8FC824u, r);   /* spell_screen_projection_with_elevation */
    r->y = DP16(r, 0x6Cu);
    ABSI16(r, 0x0016u, r->y) = DP16(r, 0x02u);
    soe_carry(r, true);
    r->a = soe_sbc16(r, DP16(r, 0x04u), 0x0014u);
    DP16(r, 0x04u) = r->a;
    ABSI16(r, 0x0018u, r->y) = r->a;
    r->a = ABSI16(r, 0x0022u, r->y);
    soe_cmp16(r, r->a, 0x0013u);
    if (r->a < 0x0013u) {
        SOE_AT(0xA532);
        r->a++;
        ABSI16(r, 0x0022u, r->y) = r->a;
        soe_nz16(r, r->a);
        soe_call_rtl(0x9080D2u, r);   /* entity_anim_frame_advance_step */
        r->a = ABSI16(r, 0x0026u, r->y);
        if ((r->a & 2u) != 0) {
            SOE_AT(0xA5AF);
            r->y = DP16(r, 0x6Cu);
            ABSI16(r, 0x001Eu, r->y) = r->d;
            r->a = (uint16_t)(ABSI16(r, 0x0014u, r->y) + 2u);
            ABSI16(r, 0x0014u, r->y) = r->a;
            soe_nz16(r, r->a);
            soe_carry(r, false);
            return;
        }
        SOE_AT(0xA542);
        DP16(r, 0x06u) = 0xC030u;
        r->a = 0xC030u;
        r->x = r->y;
        soe_nz16(r, r->x);
        soe_call_rtl(0x9081BDu, r);   /* anim_record_draw_sprite_to_oam */
        SOE_AT(0xA5AB);
        r->y = DP16(r, 0x6Cu);
        soe_nz16(r, r->y);
        soe_carry(r, false);
        return;
    }
    SOE_AT(0xA54E);
    DP16(r, 0x06u) = 0xC030u;
    r->a = 0xC030u;
    r->x = r->y;
    soe_nz16(r, r->x);
    soe_call_rtl(0x9081BDu, r);   /* anim_record_draw_sprite_to_oam */
    r->y = DP16(r, 0x6Cu);
    r->a = ABSI16(r, 0x001Eu, r->y);
    soe_cmp16(r, r->a, 0x0060u);
    if (r->a >= 0x0060u) {
        SOE_AT(0xA5A7);
        ABSI16(r, 0x0022u, r->y) = r->d;
        r->a = r->d;
        SOE_AT(0xA5AB);
        r->y = DP16(r, 0x6Cu);
        soe_nz16(r, r->y);
        soe_carry(r, false);
        return;
    }
    SOE_AT(0xA562);
    ABSI16(r, 0x001Eu, r->y) = (uint16_t)(r->a + 1u);
    r->db = 0x80u;
    r->a = ROM16(0x8C8362u + 0x0034u);
    r->x = 0x0034u;
    soe_nz16(r, r->a);
    if ((int16_t)r->a >= 0) {
        SOE_AT(0xA573);
        play_sound_bind(soe_pass(r));
    }
    SOE_AT(0xA577);
    r->db = 0x7Eu;
    r->y = DP16(r, 0x6Cu);
    soe_nz16(r, r->y);
    for (;;) {
        SOE_AT_LOOP(0xA57A, r);
        r->a = RAM16(0x002Eu + r->y);
        if (r->a == 0) {
            SOE_AT(0xA5AB);
            r->y = DP16(r, 0x6Cu);
            soe_nz16(r, r->y);
            soe_carry(r, false);
            return;
        }
        SOE_AT(0xA57F);
        saved_y = r->y;
        SOE_PUSH(0xA57F, saved_y);
        r->y = r->a;
        soe_nz16(r, r->y);
        soe_call_rtl(0x8FC824u, r);   /* spell_screen_projection_with_elevation */
        DP16(r, 0x3Eu) = DP16(r, 0x02u);
        DP16(r, 0x40u) = DP16(r, 0x04u);
        DP16(r, 0x06u) = 0x0034u;
        r->y = DP16(r, 0x6Cu);
        DP16(r, 0x46u) = RAM16(0x0016u + r->y);
        r->a = RAM16(0x0018u + r->y);
        DP16(r, 0x48u) = r->a;
        soe_nz16(r, r->a);
        soe_call_rtl(0x91CB9Au, r);   /* render_alchemy_particle_spray_to_oam */
        r->y = (uint16_t)(saved_y + 2u);
        soe_nz16(r, r->y);
    }
}
