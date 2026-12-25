/*
 * $91:C69B spell_aoe_blast_radius_expansion_step, RTS, 16-bit A, 16-bit X and Y.
 * Alchemy spell area-of-effect blast radius expansion step.
 *
 * Per-frame expansion step for area-of-effect spell explosions (e.g. Fireball, Nitro), expanding the radial damage
 * hitbox outward and updating particle frames.
 *
 * Drafted from the asm by tools/c-to-rom/draft.mts; the description is the knowledge entry's (likely).
 */
#include "soe.h"
#include "soe_ram.h"

void play_sound_bind(soe_regs r);   /* $8C:82DC */

SOE_ENTRY_DB(spell_aoe_blast_radius_expansion_step, 0x9080D2, 0x9081BD)

SOE_BIND(spell_aoe_blast_radius_expansion_step, 0x91C69B, RTS)
{
    uint16_t saved_y;

    SOE_AT(0xC69B);
    r->a = ABSI16(r, 0x0022u, r->y);
    if (r->a == 0) {
        SOE_AT(0xC6A6);
        DP16(r, 0x20u) = r->y;
        soe_carry(r, true);
        r->a = soe_sbc16(r, ABSI16(r, 0x001Au, r->y), 0x0014u);
        if (r->p & SOE_N) {
            SOE_AT(0xC6B6);
            soe_carry(r, false);
            r->a = soe_adc16(r, ABSI16(r, 0x001Cu, r->y), ABSI16(r, 0x0016u, r->y));
            soe_cmp16(r, r->a, 0x0081u);
            if (r->a >= 0x0081u) {
                SOE_AT(0xC733);
                r->a = (uint16_t)(ABSI16(r, 0x0014u, r->y) + 2u);
                ABSI16(r, 0x0014u, r->y) = r->a;
                SOE_AT(0xC73B);
                r->y = DP16(r, 0x20u);
                soe_nz16(r, r->y);
                soe_carry(r, false);
                return;
            }
            SOE_AT(0xC6C2);
            ABSI16(r, 0x001Cu, r->y) = r->a;
            ABSI16(r, 0x001Au, r->y) = ABSI16(r, 0x0018u, r->y);
            r->db = 0x80u;
            r->a = ROM16(0x8C8362u + 0x008Eu);
            r->x = 0x008Eu;
            soe_nz16(r, r->a);
            if ((int16_t)r->a >= 0) {
                SOE_AT(0xC6D8);
                play_sound_bind(soe_pass(r));
            }
            SOE_AT(0xC6DC);
            r->db = 0x7Eu;
            r->y = DP16(r, 0x20u);
            r->x = RAM16(0x002Eu + r->y);
            SOE_LOAD(0xC6E2, r->x);
            r->a = RAM16(0x0016u + r->x) | 1u;
            RAM16(0x0016u + r->x) = r->a;
            SOE_AT(0xC73B);
            r->y = DP16(r, 0x20u);
            soe_nz16(r, r->y);
            soe_carry(r, false);
            return;
        }
        SOE_AT(0xC6B1);
        ABSI16(r, 0x001Au, r->y) = r->a;
        SOE_AT(0xC6EE);
        DP16(r, 0x06u) = ABSI16(r, 0x001Au, r->y);
        r->a = ABSI16(r, 0x001Cu, r->y);
        soe_nz16(r, r->a);
        soe_call_rtl(0x80B01Du, r);   /* math_fixed_point_sin_cos_multiply */
        DP16(r, 0x0Eu) = DP16(r, 0x02u);
        r->a = DP16(r, 0x04u);
        DP16(r, 0x10u) = r->a;
        soe_nz16(r, r->a);
        for (;;) {
            SOE_AT_LOOP(0xC702, r);
            r->a = ABSI16(r, 0x002Eu, r->y);
            if (r->a == 0) {
                SOE_AT(0xC73B);
                r->y = DP16(r, 0x20u);
                soe_nz16(r, r->y);
                soe_carry(r, false);
                return;
            }
            SOE_AT(0xC707);
            r->x = r->a;
            SOE_LOAD(0xC707, r->x);
            DP16(r, 0x02u) = (uint16_t)(ABSI16(r, 0x001Au, r->x) - DP16(r, 0x59u) + DP16(r, 0x0Eu));
            soe_carry(r, true);
            r->a = soe_sbc16(r, (uint16_t)(ABSI16(r, 0x001Cu, r->x) - DP16(r, 0x5Bu)), DP16(r, 0x10u));
            DP16(r, 0x04u) = r->a;
            DP16(r, 0x06u) = 0xC030u;
            saved_y = r->y;
            SOE_PUSH(0xC723, saved_y);
            r->a = 0xC030u;
            r->y = DP16(r, 0x20u);
            soe_nz16(r, r->y);
            soe_call_rtl(0x9080D2u, r);   /* entity_anim_frame_advance_step */
            soe_call_rtl(0x9081BDu, r);   /* anim_record_draw_sprite_to_oam */
            r->y = (uint16_t)(saved_y + 2u);
            soe_nz16(r, r->y);
        }
    } else {
        SOE_AT(0xC6A0);
        r->a--;
        ABSI16(r, 0x0022u, r->y) = r->a;
        soe_nz16(r, r->a);
        soe_carry(r, false);
    }
}
