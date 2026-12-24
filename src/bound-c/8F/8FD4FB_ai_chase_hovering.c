/*
 * $8F:D4FB ai_chase_hovering, RTL, 16-bit A, 16-bit X and Y.
 * Behaviour $0C CHASE_HOVERING — bob the height by 16, then CHASE.
 *
 * A chaser that drifts up and down while it decides.
 *
 * Drafted from the asm by tools/c-to-rom/draft.mts; the description is the knowledge entry's (confirmed).
 */
#include "soe.h"
#include "soe_ram.h"

void random_number_generator_bind(soe_regs r);   /* $80:859B */
void entity_set_flag_0040_bind(soe_regs r);   /* $90:811B */
void multipart_child_free_primary_bind(soe_regs r);   /* $8F:98FE */
void entity_cardinal_facing_direction_resolve_bind(soe_regs r);   /* $8F:9DBD */
void entity_anim_set_walk_bind(soe_regs r);   /* $90:824B */
void enemy_attack_reach_test_bind(soe_regs r);   /* $8F:D9D1 */
void face_cardinal_bind(soe_regs r);   /* $80:AE78 */
void select_attack_level_by_stamina_bind(soe_regs r);   /* $90:82D8 */
void entity_start_default_action_anim_bind(soe_regs r);   /* $90:828E */
void multipart_child_get_or_create_primary_bind(soe_regs r);   /* $8F:9877 */
void particle_emitter_bind_entity_coordinates_bind(soe_regs r);   /* $8F:A78A */
void companion_idle_sniff_and_scratch_random_dice_roll_bind(soe_regs r);   /* $8F:AB92 */

SOE_ENTRY_DB(ai_chase_hovering, 0x8FD879, 0x8FD988, 0x8FDAA7, 0x90811B, 0x8F98FE, 0x8F9DBD, 0x90824B, 0x8FD9D1, 0x9082D8, 0x8FD917, 0x90828E, 0x8F9877, 0x8FA78A, 0x8F9C24, 0x8FAB92)

SOE_BIND(ai_chase_hovering, 0x8FD4FB, RTL)
{
    uint16_t saved_a;
    uint16_t saved_a_2;
    uint16_t saved_x;

    SOE_AT(0xD4FB);
    saved_a = r->a;
    r->y = DP16(r, 0x4Cu);
    r->a = ABSI16(r, 0x001Eu, r->y);
    if (r->a >= 0x0050u) {
        SOE_AT(0xD506);
        if (r->a < 0x0280u) {
            SOE_AT(0xD50B);
            soe_carry(r, (ABS16(r, ANIM_SCRIPT_RANDOM_BIT_POOL_ADDR) & 1u) != 0);
            ABS16(r, ANIM_SCRIPT_RANDOM_BIT_POOL_ADDR) >>= 1;
            soe_nz16(r, ABS16(r, ANIM_SCRIPT_RANDOM_BIT_POOL_ADDR));
            if (ABS16(r, ANIM_SCRIPT_RANDOM_BIT_POOL_ADDR) == 0) {
                SOE_AT(0xD510);
                saved_a_2 = r->a;
                SOE_PUSH(0xD510, saved_a_2);
                random_number_generator_bind(soe_pass(r));
                soe_carry(r, true);
                r->a = soe_ror16(r, r->a);
                ABS16(r, ANIM_SCRIPT_RANDOM_BIT_POOL_ADDR) = r->a;
                r->a = saved_a_2;
            }
            SOE_AT(0xD51B);
            if (!(r->p & SOE_C)) {
                goto at_D51D;
            }
        }
        SOE_AT(0xD523);
        soe_carry(r, false);
        r->a = soe_adc16(r, r->a, 0xFFF0u);
        goto at_D527;
    }
at_D51D:
    SOE_AT(0xD51D);
    soe_carry(r, false);
    r->a = soe_adc16(r, r->a, 0x0010u);
at_D527:
    SOE_AT(0xD527);
    ABSI16(r, 0x001Eu, r->y) = r->a;
    r->a = saved_a;
    SOE_AT(0xD34B);
    r->x = r->a;
    r->a = ABS16(r, ENTITY_TICK_FLAGS_10_ADDR);
    if ((r->a & 2u) != 0) {
        SOE_AT(0xD37C);
        r->a = r->x;
        SOE_AT(0xD76E);
        soe_cmp16(r, r->a, 0x0021u);
        if (r->a == 0x0021u) {
            SOE_AT(0xD779);
            r->x = ABSI16(r, 0x0024u, r->y);
            soe_nz16(r, r->x);
            if (r->x == 0) {
                SOE_AT(0xD781);
                soe_call_rts(0x8FDAA7u, r);   /* enemy_leash_check */
                soe_call_rtl(0x8FD917u, r);   /* ai_wander_step */
                return;
            }
            SOE_AT(0xD77E);
        } else {
            SOE_AT(0xD773);
            soe_call_rts(0x8FD988u, r);   /* ai_keep_going */
            SOE_AT(0xD94B);
            ABSI16(r, 0x0078u, r->y) = 4u;
            r->a = 4u;
            soe_nz16(r, r->a);
            random_number_generator_bind(soe_pass(r));
            r->a = soe_adc16(r, r->a & 0x007Fu, 0x0014u);
            r->a = soe_adc16(r, r->a, ABS16(r, FIELD_FRAME_COUNTER_ADDR));
            ABSI16(r, 0x007Au, r->y) = r->a;
            entity_start_default_action_anim_bind(soe_pass(r));
            return;
        }
    } else {
        SOE_AT(0xD354);
        soe_cmp16(r, r->x, 0x0021u);
        if (r->x != 0x0021u) {
            SOE_AT(0xD359);
            r->a = ABSI16(r, 0x0078u, r->y);
            soe_nz16(r, r->a);
            if (r->a != 0) {
                SOE_AT(0xD35E);
                soe_cmp16(r, r->a, 8u);
                if (r->a != 8u) {
                    SOE_AT(0xD36B);
                    soe_call_rts(0x8FD988u, r);   /* ai_keep_going */
                } else {
                    SOE_AT(0xD363);
                    soe_call_rts(0x8FD879u, r);   /* ai_pick_target */
                    if (r->p & SOE_Z) {
                        SOE_AT(0xD379);
                        soe_call_rtl(0x8FD917u, r);   /* ai_wander_step */
                        return;
                    }
                    SOE_AT(0xD368);
                    goto at_D9BB;
                }
            }
        }
        SOE_AT(0xD36E);
        soe_call_rts(0x8FDAA7u, r);   /* enemy_leash_check */
        soe_call_rts(0x8FD879u, r);   /* ai_pick_target */
        if (r->p & SOE_Z) {
            SOE_AT(0xD379);
            soe_call_rtl(0x8FD917u, r);   /* ai_wander_step */
            return;
        }
        SOE_AT(0xD376);
    at_D9BB:
        SOE_AT(0xD9BB);
        r->a = ABSI16(r, 0x002Eu, r->y);
        soe_cmp16(r, r->a, 0x0400u);
        if (r->a >= 0x0400u) {
            SOE_AT(0xD9C6);
            enemy_attack_reach_test_bind(soe_pass(r));
            if (r->p & SOE_C) {
                SOE_AT(0xD9CE);
            } else {
                SOE_AT(0xD9CB);
                SOE_AT(0xDA4B);
                multipart_child_free_primary_bind(soe_pass(r));
                r->x = ABSI16(r, 0x0024u, r->y);
                soe_nz16(r, r->x);
                face_cardinal_bind(soe_pass(r));
                ABSI16(r, 0x0022u, r->y) = r->a;
                SOE_AT(0xDC1D);
                ABSI16(r, 0x0024u, r->y) = r->x;
                if (ABSI16(r, 0x0080u, r->x) != 0) {
                    SOE_AT(0xDC2A);
                    ABSI16(r, 0x0078u, r->y) = 7u;
                    r->a = 7u;
                    soe_nz16(r, r->a);
                    select_attack_level_by_stamina_bind(soe_pass(r));
                    return;
                }
                SOE_AT(0xDC26);
                ABSI16(r, 0x0080u, r->x) = r->y;
                SOE_AT(0xDC2A);
                ABSI16(r, 0x0078u, r->y) = 7u;
                r->a = 7u;
                soe_nz16(r, r->a);
                select_attack_level_by_stamina_bind(soe_pass(r));
                return;
            }
        } else {
            SOE_AT(0xD9C3);
            SOE_AT(0xDBCC);
            r->a = ABSI16(r, 0x0078u, r->y);
            soe_cmp16(r, r->a, 3u);
            if (r->a == 3u) {
                SOE_AT(0xDBD4);
                r->a = ABS16(r, ENTITY_TICK_FLAGS_12_ADDR);
                r->p = (uint8_t)((r->p & ~SOE_N) | ((int16_t)r->a < 0 ? SOE_N : 0));
                soe_bit_imm(r, r->a, 1u);
                if ((r->a & 1u) == 0) {
                    SOE_AT(0xDBDC);
                    r->x = ABSI16(r, 0x0060u, r->y);
                    SOE_LOAD(0xDBDC, r->x);
                    r->a = LONG16(0x8E0034u + r->x);
                    r->x = r->a;
                    soe_nz16(r, r->x);
                    entity_set_flag_0040_bind(soe_pass(r));
                    return;
                }
            }
            SOE_AT(0xDBE8);
            multipart_child_free_primary_bind(soe_pass(r));
            ABSI16(r, 0x0078u, r->y) = 3u;
            r->x = ABSI16(r, 0x0024u, r->y);
            SOE_LOAD(0xDBF2, r->x);
            r->a = ABSI16(r, 0x001Cu, r->x);
            r->x = ABSI16(r, 0x001Au, r->x);
            r->y = DP16(r, 0x4Cu);
            soe_nz16(r, r->y);
            entity_cardinal_facing_direction_resolve_bind(soe_pass(r));
            random_number_generator_bind(soe_pass(r));
            r->x = r->a & 0x003Eu;
            SOE_LOAD(0xDC08, r->x);
            r->a = soe_adc16(r, ROM16(0x8FDB4Cu + r->x), ABSI16(r, 0x0022u, r->y));
            r->a = (r->a ^ 8u) & 0x000Eu;
            ABSI16(r, 0x0022u, r->y) = r->a;
            soe_nz16(r, r->a);
            entity_anim_set_walk_bind(soe_pass(r));
            return;
        }
    }
    SOE_AT(0xDA6D);
    ABSI16(r, 0x0078u, r->y) = 8u;
    r->x = ABSI16(r, 0x0024u, r->y);
    saved_x = r->x;
    SOE_PUSH(0xDA76, saved_x);
    r->a = ABSI16(r, 0x0010u, r->y);
    r->p = (uint8_t)((r->p & ~SOE_N) | ((int16_t)r->a < 0 ? SOE_N : 0));
    soe_bit_imm(r, r->a, 0x0400u);
    if ((r->a & 0x0400u) == 0) {
        SOE_AT(0xDA7F);
        multipart_child_get_or_create_primary_bind(soe_pass(r));
        if (!(r->p & SOE_N)) {
            SOE_AT(0xDA85);
            r->y = saved_x;
            soe_nz16(r, r->y);
            particle_emitter_bind_entity_coordinates_bind(soe_pass(r));
            soe_call_rtl(0x8F9C24u, r);   /* companion_waypoint_prune_and_steer */
            entity_anim_set_walk_bind(soe_pass(r));
            return;
        }
    }
    SOE_AT(0xDA92);
    DP16(r, 0x46u) = ABSI16(r, 0x001Au, saved_x);
    r->a = ABSI16(r, 0x001Cu, saved_x);
    DP16(r, 0x48u) = r->a;
    r->x = saved_x;
    r->y = DP16(r, 0x4Cu);
    soe_nz16(r, r->a);
    companion_idle_sniff_and_scratch_random_dice_roll_bind(soe_pass(r));
    entity_anim_set_walk_bind(soe_pass(r));
}
