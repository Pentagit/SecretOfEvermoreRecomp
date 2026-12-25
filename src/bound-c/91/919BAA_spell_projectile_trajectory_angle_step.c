/*
 * $91:9BAA spell_projectile_trajectory_angle_step, RTS, 16-bit A, 16-bit X and Y.
 * Alchemy spell projectile trajectory angle and tracking step.
 *
 * Advances projectile flight position along its calculated trajectory vector, adjusting tracking angles toward mobile
 * target entities.
 *
 * Drafted from the asm by tools/c-to-rom/draft.mts; the description is the knowledge entry's (likely).
 */
#include "soe.h"
#include "soe_ram.h"

void spell_hit_target_bounding_box_test_bind(soe_regs r);   /* $8F:C84C */

SOE_ENTRY_DB(spell_projectile_trajectory_angle_step, 0x9080D2, 0x8FC84C, 0x8FC824, 0x9081F0)

SOE_BIND(spell_projectile_trajectory_angle_step, 0x919BAA, RTS)
{
    uint16_t saved_y;
    uint16_t saved_x;

    SOE_AT(0x9BAA);
    r->x = ABSI16(r, 0x0014u, r->y);
    SOE_LOAD(0x9BAA, r->x);
    DP16(r, 0x0Au) = LONG16(0x910004u + r->x);
    r->a = LONG16(0x910002u + r->x);
    soe_nz16(r, r->a);
    if (r->a == 0) {
        SOE_AT(0x9BC8);
        soe_call_rtl(0x9080D2u, r);   /* entity_anim_frame_advance_step */
        r->a = ABSI16(r, 0x0026u, r->x);
        r->p = (uint8_t)((r->p & ~SOE_N) | ((int16_t)r->a < 0 ? SOE_N : 0));
        soe_bit_imm(r, r->a, 2u);
        if ((r->a & 2u) != 0) {
            SOE_AT(0x9C0E);
            soe_carry(r, false);
            r->a = soe_adc16(r, ABSI16(r, 0x0014u, r->y), 6u);
            ABSI16(r, 0x0014u, r->y) = r->a;
            soe_carry(r, true);
            return;
        }
        SOE_AT(0x9BD4);
    } else {
        SOE_AT(0x9BB9);
        soe_call_rtl(0x9080D2u, r);   /* entity_anim_frame_advance_step */
        r->a = ABSI16(r, 0x0024u, r->y);
        if (r->a == 0) {
            SOE_AT(0x9C0E);
            soe_carry(r, false);
            r->a = soe_adc16(r, ABSI16(r, 0x0014u, r->y), 6u);
            ABSI16(r, 0x0014u, r->y) = r->a;
            soe_carry(r, true);
            return;
        }
        SOE_AT(0x9BC2);
        r->a--;
        ABSI16(r, 0x0024u, r->y) = r->a;
        soe_nz16(r, r->a);
    }
    for (;;) {
        SOE_AT_LOOP(0x9BFC, r);
        r->a = ABSI16(r, 0x002Eu, r->y);
        if (r->a == 0) {
            break;
        }
        SOE_AT(0x9BD6);
        saved_y = r->y;
        SOE_PUSH(0x9BD6, saved_y);
        if (DP16(r, 0x0Au) == 0) {
            SOE_AT(0x9BE2);
            r->y = r->a;
            soe_nz16(r, r->y);
            soe_call_rtl(0x8FC824u, r);   /* spell_screen_projection_with_elevation */
        } else {
            SOE_AT(0x9BDB);
            r->y = r->a;
            soe_nz16(r, r->y);
            spell_hit_target_bounding_box_test_bind(soe_pass(r));
        }
        SOE_AT(0x9BE7);
        DP16(r, 0x06u) = 0xC030u;
        r->a = ABSI16(r, 0x0084u, r->y);
        soe_nz16(r, r->a);
        if (r->a != 0) {
            SOE_AT(0x9BF1);
            DP16(r, 0x08u) = r->a;
            saved_x = r->x;
            SOE_PUSH(0x9BF3, saved_x);
            soe_call_rtl(0x9081F0u, r);   /* sprite_multi_part_oam_sort_enqueue */
            r->x = saved_x;
        }
        SOE_AT(0x9BF9);
        r->y = (uint16_t)(saved_y + 2u);
        soe_nz16(r, r->y);
    }
    SOE_AT(0x9C01);
    r->a = ABS16(r, JOYPAD1_TRIGGERED_ADDR);
    r->y = r->x;
    soe_cmp16(r, r->a, 5u);
    if (r->a == 5u) {
        SOE_AT(0x9C0E);
        soe_carry(r, false);
        r->a = soe_adc16(r, ABSI16(r, 0x0014u, r->y), 6u);
        ABSI16(r, 0x0014u, r->y) = r->a;
        soe_carry(r, true);
        return;
    }
    SOE_AT(0x9C0A);
    if (!(r->p & SOE_C)) {
        SOE_AT(0x9C0E);
        soe_carry(r, false);
        r->a = soe_adc16(r, ABSI16(r, 0x0014u, r->y), 6u);
        ABSI16(r, 0x0014u, r->y) = r->a;
        soe_carry(r, true);
        return;
    }
    SOE_AT(0x9C0C);
    soe_carry(r, false);
}
