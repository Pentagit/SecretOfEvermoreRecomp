/*
 * $91:A64D spell_hit_projectile_bounding_box_collision_tick, RTS, 16-bit A, 16-bit X and Y.
 * Spell projectile target bounding box collision test tick.
 *
 * Tests collision between active alchemy spell projectiles and entity hitboxes using axis-aligned bounding box
 * intersection tests ($8F:C84C), registering spell impacts.
 *
 * Drafted from the asm by tools/c-to-rom/draft.mts; the description is the knowledge entry's (likely).
 */
#include "soe.h"
#include "soe_ram.h"

void spell_hit_target_bounding_box_test_bind(soe_regs r);   /* $8F:C84C */

SOE_ENTRY_DB(spell_hit_projectile_bounding_box_collision_tick, 0x9080D2, 0x8FC84C, 0x9081F0)

SOE_BIND(spell_hit_projectile_bounding_box_collision_tick, 0x91A64D, RTS)
{
    uint16_t saved_y;

    SOE_AT(0xA64D);
    r->a = ABS16(r, CURRENT_ROOM_ID_ADDR);
    soe_cmp16(r, r->a, ABSI16(r, 0x0022u, r->y));
    if (r->a == ABSI16(r, 0x0022u, r->y)) {
        SOE_AT(0xA658);
        soe_call_rtl(0x9080D2u, r);   /* entity_anim_frame_advance_step */
        DP16(r, 0x0Cu) = r->x;
        DP16(r, 0x0Eu) = r->y;
        r->a = ABSI16(r, 0x0018u, r->y) & 0x01FEu;
        r->x = r->a;
        SOE_LOAD(0xA666, r->x);
        ABSI16(r, 0x0018u, r->y) = (uint16_t)(r->a + 8u);
        r->a = ROM16(0x8088A3u + r->x);
        if ((int16_t)r->a < 0) {
            SOE_AT(0xA67B);
            r->a = (uint16_t)(((((uint16_t)((r->a ^ 0xFFFFu) + 1u) >> 1) >> 4) - 1u) ^ 0xFFFFu);
        } else {
            SOE_AT(0xA674);
            r->a = r->a >> 5;
        }
        SOE_AT(0xA688);
        soe_carry(r, true);
        r->a = soe_sbc16(r, r->a, 0x000Eu);
        DP16(r, 0x10u) = r->a;
        r->y = ABSI16(r, 0x002Eu, r->y);
        DP16(r, 0x0Au) = r->y;
        r->a = ABSI16(r, 0x0084u, r->y);
        soe_nz16(r, r->a);
        if (r->a != 0) {
            SOE_AT(0xA699);
            DP16(r, 0x08u) = r->a;
            spell_hit_target_bounding_box_test_bind(soe_pass(r));
            soe_carry(r, false);
            r->a = soe_adc16(r, DP16(r, 0x04u), DP16(r, 0x10u));
            DP16(r, 0x04u) = r->a;
            DP16(r, 0x06u) = 0xC030u;
            r->a = 0xC030u;
            r->x = DP16(r, 0x0Cu);
            soe_nz16(r, r->x);
            soe_call_rtl(0x9081F0u, r);   /* sprite_multi_part_oam_sort_enqueue */
        }
        SOE_AT(0xA6B1);
        r->x = DP16(r, 0x0Au);
        SOE_LOAD(0xA6B3, r->x);
        r->y = DP16(r, 0x0Eu);
        r->a = ABSI16(r, 0x001Eu, r->y);
        soe_cmp16(r, r->a, 1u);
        if (r->a == 1u) {
            SOE_AT(0xA6FA);
            soe_carry(r, false);
            r->a = soe_adc16(r, ABSI16(r, 0x0016u, r->y), 0x000Cu);
            if (r->a >= 0x0B00u) {
                SOE_AT(0xA6F2);
                ABS16(r, 0x001Eu) = 2u;
            } else {
                SOE_AT(0xA706);
                ABSI16(r, 0x0016u, r->y) = r->a;
                saved_y = r->y;
                SOE_PUSH(0xA70C, saved_y);
                r->y = r->x;
                r->x = r->a & 0x01FEu;
                SOE_LOAD(0xA70E, r->x);
                r->a = ROM16(0x8088A3u + r->x);
                if ((int16_t)r->a < 0) {
                    SOE_AT(0xA719);
                    r->a = (uint16_t)(((((uint16_t)((r->a ^ 0xFFFFu) + 1u) >> 1) >> 1) - 1u) ^ 0xFFFFu);
                } else {
                    SOE_AT(0xA715);
                    r->a = r->a >> 2;
                }
                SOE_AT(0xA723);
                soe_carry(r, false);
                r->a = soe_adc16(r, r->a, 0x0410u);
                ABSI16(r, 0x001Eu, r->y) = r->a;
                r->y = saved_y;
                soe_nz16(r, r->y);
                SOE_AT(0xA72B);
                soe_carry(r, false);
                return;
            }
        } else {
            SOE_AT(0xA6BD);
            if (!(r->p & SOE_C)) {
                SOE_AT(0xA6DB);
                soe_carry(r, false);
                r->a = soe_adc16(r, ABSI16(r, 0x001Au, r->y), 6u);
                ABSI16(r, 0x001Au, r->y) = r->a;
                ABSI16(r, 0x0020u, r->x) = 0u;
                ABSI16(r, 0x001Eu, r->x) = r->a;
                soe_cmp16(r, r->a, 0x0410u);
                if (r->a >= 0x0410u) {
                    SOE_AT(0xA744);
                    r->a = (uint16_t)(ABSI16(r, 0x001Eu, r->y) + 1u);
                    ABSI16(r, 0x001Eu, r->y) = r->a;
                    soe_nz16(r, r->a);
                    SOE_AT(0xA72B);
                    soe_carry(r, false);
                    return;
                }
                SOE_AT(0xA6F0);
                SOE_AT(0xA72B);
                soe_carry(r, false);
                return;
            }
        }
        SOE_AT(0xA6BF);
        ABSI16(r, 0x0020u, r->x) = 0u;
        soe_nz16(r, ABSI16(r, 0x001Eu, r->x));
        if ((int16_t)ABSI16(r, 0x001Eu, r->x) >= 0) {
            SOE_AT(0xA6C7);
            if (!(r->p & SOE_Z)) {
                SOE_AT(0xA6C9);
                soe_carry(r, true);
                r->a = soe_sbc16(r, ABSI16(r, 0x001Au, r->y), 0x001Eu);
                if (r->p & SOE_N) {
                    SOE_AT(0xA6D2);
                    r->a = r->d;
                    soe_nz16(r, r->a);
                }
                SOE_AT(0xA6D3);
                ABSI16(r, 0x001Au, r->y) = r->a;
                ABSI16(r, 0x001Eu, r->x) = r->a;
                SOE_AT(0xA72B);
                soe_carry(r, false);
                return;
            }
        }
    } else {
        SOE_AT(0xA655);
    }
    SOE_AT(0xA72D);
    ABSI16(r, 0x0016u, r->y) = r->d;
    ABSI16(r, 0x001Au, r->y) = r->d;
    ABSI16(r, 0x001Eu, r->y) = r->d;
    ABSI16(r, 0x0018u, r->y) = r->d;
    r->a = (uint16_t)(ABSI16(r, 0x0014u, r->y) + 2u);
    ABSI16(r, 0x0014u, r->y) = r->a;
    soe_nz16(r, r->a);
    SOE_AT(0xA72B);
    soe_carry(r, false);
}
