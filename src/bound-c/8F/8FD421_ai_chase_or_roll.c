/*
 * $8F:D421 ai_chase_or_roll, RTL, 16-bit A, 16-bit X and Y.
 * Behaviour $12 CHASE_OR_ROLL — CHASE, but half the time it rolls at the target.
 *
 * The vipers. In reach they strike; otherwise they close in or roll diagonally at the target.
 *
 * Drafted from the asm by tools/c-to-rom/draft.mts; the description is the knowledge entry's (confirmed).
 */
#include "soe.h"
#include "soe_ram.h"

void entity_set_flag_0040_bind(soe_regs r);   /* $90:811B */
void multipart_child_free_primary_bind(soe_regs r);   /* $8F:98FE */
void entity_cardinal_facing_direction_resolve_bind(soe_regs r);   /* $8F:9DBD */
void random_number_generator_bind(soe_regs r);   /* $80:859B */
void entity_anim_set_walk_bind(soe_regs r);   /* $90:824B */
void enemy_attack_reach_test_bind(soe_regs r);   /* $8F:D9D1 */
void select_attack_level_by_stamina_bind(soe_regs r);   /* $90:82D8 */
void anim_start_record_bind(soe_regs r);   /* $90:8124 */
void entity_start_default_action_anim_bind(soe_regs r);   /* $90:828E */
void multipart_child_get_or_create_primary_bind(soe_regs r);   /* $8F:9877 */
void particle_emitter_bind_entity_coordinates_bind(soe_regs r);   /* $8F:A78A */
void companion_idle_sniff_and_scratch_random_dice_roll_bind(soe_regs r);   /* $8F:AB92 */

SOE_ENTRY_DB(ai_chase_or_roll, 0x8FD988, 0x8FDAA7, 0x8FD879, 0x8FD917, 0x90811B, 0x8F98FE, 0x8F9DBD, 0x90824B, 0x8FD9D1, 0x9082D8, 0x908124, 0x90828E, 0x8F9877, 0x8FA78A, 0x8F9C24, 0x8FAB92)

SOE_BIND(ai_chase_or_roll, 0x8FD421, RTL)
{
    uint16_t saved_a;
    uint16_t saved_x;

    SOE_AT(0xD421);
    r->x = r->a;
    r->a = ABS16(r, ENTITY_TICK_FLAGS_10_ADDR);
    if ((r->a & 2u) != 0) {
        SOE_AT(0xD41D);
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
        SOE_AT(0xD42A);
        soe_cmp16(r, r->x, 0x0021u);
        if (r->x != 0x0021u) {
            SOE_AT(0xD42F);
            soe_call_rts(0x8FD988u, r);   /* ai_keep_going */
        }
        SOE_AT(0xD432);
        soe_call_rts(0x8FDAA7u, r);   /* enemy_leash_check */
        soe_call_rts(0x8FD879u, r);   /* ai_pick_target */
        if (r->p & SOE_Z) {
            SOE_AT(0xD43A);
            soe_call_rtl(0x8FD917u, r);   /* ai_wander_step */
            return;
        }
        SOE_AT(0xD43D);
        r->a = ABSI16(r, 0x0078u, r->y);
        if (r->a == 0x000Fu) {
            SOE_AT(0xD4A0);
            r->a = ABSI16(r, 0x002Eu, r->y);
            soe_cmp16(r, r->a, 0x0400u);
            if ((int16_t)(r->a - 0x0400u) >= 0) {
                SOE_AT(0xD4A8);
                r->a = ABS16(r, ENTITY_TICK_FLAGS_12_ADDR);
                r->p = (uint8_t)((r->p & ~SOE_N) | ((int16_t)r->a < 0 ? SOE_N : 0));
                soe_bit_imm(r, r->a, 3u);
                if ((r->a & 3u) != 0) {
                    SOE_AT(0xD4C4);
                    soe_call_rtl(0x80AE5Cu, r);   /* face_diagonal */
                    r->a ^= ABSI16(r, 0x0022u, r->y);
                    if ((r->a & 4u) == 0) {
                        goto at_D4F0;
                    }
                } else {
                    SOE_AT(0xD4B0);
                    r->a = ABSI16(r, 0x007Au, r->y);
                    soe_cmp16(r, r->a, ABS16(r, FIELD_FRAME_COUNTER_ADDR));
                    if ((int16_t)(r->a - ABS16(r, FIELD_FRAME_COUNTER_ADDR)) < 0) {
                        SOE_AT(0xD4E2);
                        soe_call_rtl(0x80AE5Cu, r);   /* face_diagonal */
                        r->a ^= ABSI16(r, 0x0022u, r->y);
                        if (r->a != 0) {
                            SOE_AT(0xD4EB);
                            if ((r->a & 4u) == 0) {
                                goto at_D4F0;
                            }
                        }
                    } else {
                        SOE_AT(0xD4B8);
                        r->x = ABSI16(r, 0x0060u, r->y);
                        SOE_LOAD(0xD4B8, r->x);
                        r->a = LONG16(0x8E003Eu + r->x);
                        r->x = r->a;
                        soe_nz16(r, r->x);
                        anim_start_record_bind(soe_pass(r));
                        return;
                    }
                }
                SOE_AT(0xD4D0);
                ABSI16(r, 0x0022u, r->y) = r->a ^ ABSI16(r, 0x0022u, r->y);
                r->x = ABSI16(r, 0x0060u, r->y);
                SOE_LOAD(0xD4D6, r->x);
                r->a = LONG16(0x8E003Eu + r->x);
                r->x = r->a;
                soe_nz16(r, r->x);
                anim_start_record_bind(soe_pass(r));
                return;
            }
        at_D4F0:
            SOE_AT(0xD4F0);
            ABSI16(r, 0x0078u, r->y) = r->d;
            r->a = r->d;
            r->x = 0x4C86u;
            soe_nz16(r, r->x);
            entity_set_flag_0040_bind(soe_pass(r));
            return;
        }
        SOE_AT(0xD445);
        r->a = ABSI16(r, 0x002Eu, r->y);
        soe_cmp16(r, r->a, 0x0400u);
        if (r->a >= 0x0400u) {
            SOE_AT(0xD450);
            enemy_attack_reach_test_bind(soe_pass(r));
            if (r->p & SOE_C) {
                SOE_AT(0xD458);
                r->a = ABSI16(r, 0x0078u, r->y);
                soe_cmp16(r, r->a, 8u);
                if (r->a != 8u) {
                    SOE_AT(0xD463);
                    soe_carry(r, (ABS16(r, ANIM_SCRIPT_RANDOM_BIT_POOL_ADDR) & 1u) != 0);
                    ABS16(r, ANIM_SCRIPT_RANDOM_BIT_POOL_ADDR) >>= 1;
                    soe_nz16(r, ABS16(r, ANIM_SCRIPT_RANDOM_BIT_POOL_ADDR));
                    if (ABS16(r, ANIM_SCRIPT_RANDOM_BIT_POOL_ADDR) == 0) {
                        SOE_AT(0xD468);
                        saved_a = r->a;
                        SOE_PUSH(0xD468, saved_a);
                        random_number_generator_bind(soe_pass(r));
                        soe_carry(r, true);
                        r->a = soe_ror16(r, r->a);
                        ABS16(r, ANIM_SCRIPT_RANDOM_BIT_POOL_ADDR) = r->a;
                        r->a = saved_a;
                        soe_nz16(r, r->a);
                    }
                    SOE_AT(0xD473);
                    if (!(r->p & SOE_C)) {
                        SOE_AT(0xD478);
                        multipart_child_free_primary_bind(soe_pass(r));
                        ABSI16(r, 0x0078u, r->y) = 0x000Fu;
                        r->a = 0x000Fu;
                        soe_nz16(r, r->a);
                        random_number_generator_bind(soe_pass(r));
                        r->a = soe_adc16(r, r->a & 0x001Fu, 0x005Au);
                        r->a = soe_adc16(r, r->a, ABS16(r, FIELD_FRAME_COUNTER_ADDR));
                        ABSI16(r, 0x007Au, r->y) = r->a;
                        soe_call_rtl(0x80AE5Cu, r);   /* face_diagonal */
                        ABSI16(r, 0x0022u, r->y) = r->a;
                        r->x = 0x4C26u;
                        soe_nz16(r, r->x);
                        entity_set_flag_0040_bind(soe_pass(r));
                        return;
                    }
                    SOE_AT(0xD475);
                } else {
                    SOE_AT(0xD460);
                }
            } else {
                SOE_AT(0xD455);
                SOE_AT(0xDA5C);
                multipart_child_free_primary_bind(soe_pass(r));
                r->x = ABSI16(r, 0x0024u, r->y);
                soe_nz16(r, r->x);
                soe_call_rtl(0x80AE5Cu, r);   /* face_diagonal */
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
            SOE_AT(0xD44D);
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
