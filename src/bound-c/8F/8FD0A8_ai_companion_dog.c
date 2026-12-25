/*
 * $8F:D0A8 ai_companion_dog, RTL, 16-bit A, 16-bit X and Y.
 * Behaviour $06 COMPANION_DOG — the Dog when the Boy is controlled.
 *
 * Like `COMPANION_BOY`, plus sniffing and the idle sitting.
 *
 * Drafted from the asm by tools/c-to-rom/draft.mts; the description is the knowledge entry's (confirmed).
 */
#include "soe.h"
#include "soe_ram.h"

#define RDMPYL      0x4216u
#define WRMPYA      0x4202u

void select_attack_level_by_stamina_bind(soe_regs r);   /* $90:82D8 */
void sub_908260_bind(soe_regs r);   /* $90:8260 */
void entity_anim_set_walk_bind(soe_regs r);   /* $90:824B */
void entity_start_default_action_anim_bind(soe_regs r);   /* $90:828E */
void anim_start_record_bind(soe_regs r);   /* $90:8124 */
void particle_emitter_bind_entity_coordinates_bind(soe_regs r);   /* $8F:A78A */
void multipart_child_free_primary_bind(soe_regs r);   /* $8F:98FE */
void multipart_child_create_with_flag_1000_bind(soe_regs r);   /* $8F:98A4 */
void waypoint_set_target_coordinates_bind(soe_regs r);   /* $8F:A7AA */
void entity_set_flag_0040_bind(soe_regs r);   /* $90:811B */
void entity_cardinal_facing_direction_resolve_bind(soe_regs r);   /* $8F:9DBD */
void random_number_generator_bind(soe_regs r);   /* $80:859B */
void enemy_attack_reach_test_bind(soe_regs r);   /* $8F:D9D1 */
void face_cardinal_bind(soe_regs r);   /* $80:AE78 */
void multipart_child_get_or_create_primary_bind(soe_regs r);   /* $8F:9877 */
void companion_idle_sniff_and_scratch_random_dice_roll_bind(soe_regs r);   /* $8F:AB92 */
void entity_set_flag_0800_target_lock_bind(soe_regs r);   /* $8F:9C15 */

SOE_WRAM_DB(ai_companion_dog)

SOE_ENTRY_DB(ai_companion_dog, 0x8FABED, 0x8FAC84, 0x9082D8, 0x908260, 0x90824B, 0x9082A8, 0x90828E, 0x908124, 0x8FA78A, 0x8F98FE, 0x8FD1F6, 0x8F98A4, 0x8FA7AA, 0x8F9C24, 0x8FD1BF, 0x8FD787, 0x90811B, 0x8F9DBD, 0x8FD9D1, 0x8F9877, 0x8FAB92, 0x8F9C15)

SOE_BIND(ai_companion_dog, 0x8FD0A8, RTL)
{
    uint16_t io_value;
    uint16_t saved_x;
    bool kept;
    bool kept_2;

    SOE_AT(0xD0A8);
    soe_cmp16(r, r->y, ABS16(r, CAMERA_TARGET_ACTOR_PTR_ADDR));
    if (r->y != ABS16(r, CAMERA_TARGET_ACTOR_PTR_ADDR)) {
        SOE_AT(0xD0B0);
        r->x = ABSI16(r, 0x0098u, r->y);
        DP16(r, 0x4Eu) = r->x;
        r->y = 0x4E89u;
        soe_nz16(r, r->y);
        particle_emitter_bind_entity_coordinates_bind(soe_pass(r));
        r->a = ABSI16(r, 0x002Au, 0x4F37u);
        r->y = 0x4F37u;
        soe_nz16(r, r->a);
        if (r->a != 0) {
            SOE_AT(0xD0C7);
            r->a = ABS16(r, INPUT_P1_HELD_BUTTONS_ADDR);
            r->p = (uint8_t)((r->p & ~SOE_N) | ((int16_t)r->a < 0 ? SOE_N : 0));
            soe_bit_imm(r, r->a, 0x0030u);
            if ((r->a & 0x0030u) == 0) {
                SOE_AT(0xD0D2);
                soe_call_rts(0x8FD1BFu, r);   /* ai_companion_tether */
                r->a = ABS16(r, DOG_AI_AGGRESSION_SETTING_ADDR);
                soe_nz16(r, r->a);
                soe_call_rts(0x8FD787u, r);   /* ai_companion_pick_target */
                if (r->p & SOE_Z) {
                    SOE_AT(0xD0F7);
                    r->a = ABS16(r, DOG_ROAM_WAYPOINT_ACTIVE_ADDR);
                    soe_nz16(r, r->a);
                    if (r->a != 0) {
                        SOE_AT(0xD0FC);
                        multipart_child_create_with_flag_1000_bind(soe_pass(r));
                        if (!(r->p & SOE_N)) {
                            SOE_AT(0xD102);
                            DP16(r, 0x46u) = ABS16(r, DOG_ROAM_TARGET_X_ADDR);
                            DP16(r, 0x48u) = ABS16(r, DOG_ROAM_TARGET_Y_ADDR);
                            r->a = ABS16(r, DOG_ROAM_TARGET_PLANE_ADDR);
                            DP16(r, 0x44u) = r->a;
                            soe_nz16(r, r->a);
                            waypoint_set_target_coordinates_bind(soe_pass(r));
                            r->x = DP16(r, 0x4Eu);
                            SOE_LOAD(0xD115, r->x);
                            r->a = ABSI16(r, COMPANION_NAV_FLAGS_ADDR, r->x);
                            r->p = (uint8_t)((r->p & ~SOE_N) | ((int16_t)r->a < 0 ? SOE_N : 0));
                            soe_bit_imm(r, r->a, 0x0020u);
                            if ((r->a & 0x0020u) == 0) {
                                goto at_D13E;
                            }
                            SOE_AT(0xD11F);
                            entity_set_flag_0800_target_lock_bind(soe_pass(r));
                            ABS16(r, ENTITY_COMPANION_DOG_ADDR + 0x78u) = 9u;
                            r->a = ABS16(r, DOG_FORM_ANIM_9_ADDR);
                            r->x = ABS16(r, DOG_FORM_ANIM_10_ADDR);
                            soe_nz16(r, r->x);
                            sub_908260_bind(soe_pass(r));
                            return;
                        }
                    }
                    SOE_AT(0xD13A);
                    multipart_child_free_primary_bind(soe_pass(r));
                at_D13E:
                    SOE_AT(0xD13E);
                    r->a = ABS16(r, ENTITY_COMPANION_DOG_ADDR + 0x78u);
                    if (r->a == 0x000Bu) {
                        SOE_AT(0xD16D);
                        r->a = ABS16(r, ENTITY_COMPANION_DOG_ADDR + 0x7Au);
                        soe_cmp16(r, r->a, ABS16(r, FIELD_FRAME_COUNTER_ADDR));
                        if ((int16_t)(r->a - ABS16(r, FIELD_FRAME_COUNTER_ADDR)) >= 0) {
                            SOE_AT(0xD1BE);
                            return;
                        }
                        SOE_AT(0xD175);
                        ABS16(r, ENTITY_COMPANION_DOG_ADDR + 0x78u) = 0x000Du;
                        r->a = 0x000Du;
                        soe_nz16(r, r->a);
                        random_number_generator_bind(soe_pass(r));
                        r->x = r->a & 0x000Eu;
                        SOE_LOAD(0xD182, r->x);
                        r->a = ROM16(0x90815Bu + r->x);
                        ABSI16(r, 0x0022u, r->y) = r->a;
                        r->x = ABS16(r, DOG_FORM_ANIM_10_ADDR);
                        soe_nz16(r, r->x);
                        entity_set_flag_0040_bind(soe_pass(r));
                        return;
                    }
                    SOE_AT(0xD146);
                    soe_cmp16(r, r->a, 0x000Du);
                    if (r->a == 0x000Du) {
                        SOE_AT(0xD191);
                        r->a = ABS16(r, ENTITY_TICK_FLAGS_12_ADDR);
                        r->p = (uint8_t)((r->p & ~SOE_N) | ((int16_t)r->a < 0 ? SOE_N : 0));
                        soe_bit_imm(r, r->a, 1u);
                        if ((r->a & 1u) == 0) {
                            SOE_AT(0xD1BE);
                            return;
                        }
                        SOE_AT(0xD199);
                        ABS16(r, ENTITY_COMPANION_DOG_ADDR + 0x78u) = 0x000Cu;
                        r->a = 0x000Cu;
                        soe_nz16(r, r->a);
                        random_number_generator_bind(soe_pass(r));
                        r->a = soe_adc16(r, r->a & 0x003Fu, 0x000Au);
                        r->a = soe_adc16(r, r->a, ABS16(r, FIELD_FRAME_COUNTER_ADDR));
                        ABS16(r, ENTITY_COMPANION_DOG_ADDR + 0x7Au) = r->a;
                        r->x = ABS16(r, DOG_FORM_BASE_HIT_RATE_ADDR);
                        soe_nz16(r, r->x);
                        entity_set_flag_0040_bind(soe_pass(r));
                        return;
                    }
                    SOE_AT(0xD14B);
                    soe_cmp16(r, r->a, 0x000Cu);
                    if (r->a == 0x000Cu) {
                        SOE_AT(0xD1B6);
                        r->a = ABS16(r, ENTITY_COMPANION_DOG_ADDR + 0x7Au);
                        soe_cmp16(r, r->a, ABS16(r, FIELD_FRAME_COUNTER_ADDR));
                        if ((int16_t)(r->a - ABS16(r, FIELD_FRAME_COUNTER_ADDR)) >= 0) {
                            SOE_AT(0xD1BE);
                            return;
                        }
                    }
                    SOE_AT(0xD150);
                    ABS16(r, ENTITY_COMPANION_DOG_ADDR + 0x78u) = 0x000Bu;
                    r->a = 0x000Bu;
                    soe_nz16(r, r->a);
                    random_number_generator_bind(soe_pass(r));
                    r->a = soe_adc16(r, r->a & 0x00FFu, 0x003Cu);
                    r->a = soe_adc16(r, r->a, ABS16(r, FIELD_FRAME_COUNTER_ADDR));
                    ABS16(r, ENTITY_COMPANION_DOG_ADDR + 0x7Au) = r->a;
                    r->x = ABS16(r, DOG_FORM_BASE_EVADE_ADDR);
                    soe_nz16(r, r->x);
                    anim_start_record_bind(soe_pass(r));
                    return;
                }
                SOE_AT(0xD0DD);
                r->x = ABS16(r, DOG_STAMINA_RECOVERY_RATE_ADDR);
                SOE_LOAD(0xD0E0, r->x);
                r->a = ABS16(r, ENTITY_COMPANION_DOG_ADDR + 0x2Eu);
                soe_cmp16(r, r->a, ROM16(0x8FDDB3u + r->x));
                if ((int16_t)(r->a - ROM16(0x8FDDB3u + r->x)) >= 0) {
                    SOE_AT(0xD0EC);
                    enemy_attack_reach_test_bind(soe_pass(r));
                    if (r->p & SOE_C) {
                        SOE_AT(0xD0F4);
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
                        return;
                    }
                    SOE_AT(0xD0F1);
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
                SOE_AT(0xD0E9);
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
            SOE_AT(0xD0CF);
        } else {
            SOE_AT(0xD0C4);
            SOE_AT(0xD28C);
            multipart_child_free_primary_bind(soe_pass(r));
            if (ABS16(r, COMPANION_TIGHT_TETHER_ADDR) != 0) {
                SOE_AT(0xD2BD);
                ABS16(r, COMPANION_TETHER_MAX_STEPS_ADDR) = 4u;
                ABS16(r, COMPANION_TETHER_FOLLOW_STEPS_ADDR) = 3u;
                ABS16(r, COMPANION_TETHER_WARN_STEPS_ADDR) = 3u;
                ABS16(r, COMPANION_TETHER_MIN_STEPS_ADDR) = 1u;
                r->a = 1u;
                soe_nz16(r, r->a);
                soe_call_rts(0x8FD1F6u, r);   /* companion_ai_state_machine_step */
            } else {
                SOE_AT(0xD295);
                ABS16(r, COMPANION_TETHER_MAX_STEPS_ADDR) = 0x000Du;
                ABS16(r, COMPANION_TETHER_FOLLOW_STEPS_ADDR) = 0x000Au;
                ABS16(r, COMPANION_TETHER_WARN_STEPS_ADDR) = 8u;
                ABS16(r, COMPANION_TETHER_MIN_STEPS_ADDR) = 4u;
                r->a = 4u;
                soe_nz16(r, r->a);
                soe_call_rts(0x8FD1F6u, r);   /* companion_ai_state_machine_step */
            }
            SOE_AT(0xD2B0);
            ABSI16(r, 0x0078u, r->y) = 0x000Au;
            r->a = 0x000Au;
            r->x = ABS16(r, DOG_FORM_BASE_MAGIC_DEF_ADDR);
            soe_nz16(r, r->x);
            anim_start_record_bind(soe_pass(r));
            return;
        }
    } else {
        SOE_AT(0xD0AD);
        SOE_AT(0xCECC);
        r->a = ABS16(r, ENTITY_TICK_FLAGS_12_ADDR);
        if ((r->a & 0x0800u) != 0) {
            SOE_AT(0xCED4);
            r->a = ABS16(r, ENTITY_COMPANION_DOG_ADDR + 0x2Eu);
            soe_cmp16(r, r->a, 0x0400u);
            if ((int16_t)(r->a - 0x0400u) >= 0) {
                SOE_AT(0xCEDC);
                soe_carry(r, false);
                r->a = soe_adc16(r, (uint16_t)(r->a + ABS16(r, DOG_STATS_ADDR + 0x2Eu)), 0xFFFDu);
                soe_cmp16(r, r->a, ABS16(r, DOG_STATS_ADDR + 0x2Cu));
                if (r->a >= ABS16(r, DOG_STATS_ADDR + 0x2Cu)) {
                    SOE_AT(0xCEE9);
                    r->a = ABS16(r, DOG_STATS_ADDR + 0x2Cu);
                }
                SOE_AT(0xCEEC);
                ABS16(r, ENTITY_COMPANION_DOG_ADDR + 0x2Eu) = r->a;
            }
        }
        SOE_AT(0xCEEF);
        r->a = ABS16(r, JOYPAD1_HELD_ADDR + 1u) & 0x000Fu;
        if (r->a != 0) {
            SOE_AT(0xCEF7);
            r->x = r->a;
            SOE_LOAD(0xCEF7, r->x);
            r->a = ABS16(r, ENTITY_COMPANION_DOG_ADDR + 0x14u);
            if ((r->a & 0xC000u) == 0) {
                SOE_AT(0xCF06);
                r->a = ROM16(0x8FCBFEu + r->x);
            } else {
                SOE_AT(0xCF00);
                r->a = ROM16(0x8FCC0Eu + r->x);
            }
            SOE_AT(0xCF0A);
            ABS16(r, ENTITY_COMPANION_DOG_ADDR + 0x22u) = r->a & 0x00FFu;
        }
        SOE_AT(0xCF10);
        soe_bit_imm(r, ABS16(r, JOYPAD1_HELD_ADDR), 0x4000u);
        ABS16(r, JOYPAD1_HELD_ADDR) &= (uint16_t)~0x4000u;
        if (!(r->p & SOE_Z)) {
            SOE_AT(0xCF18);
            ABS16(r, RING_MENU_CALLER_ACTOR_ADDR) = 0x4F37u;
            ABS16(r, RING_MENU_STATUS_FLAGS_ADDR) |= 4u;
        }
        SOE_AT(0xCF24);
        r->a = ABS16(r, ENTITY_PLAYER_BOY_ADDR + 0x10u);
        if ((r->a & 0x1021u) == 0) {
            SOE_AT(0xCF2C);
            soe_bit_imm(r, ABS16(r, JOYPAD1_HELD_ADDR), 0x0040u);
            ABS16(r, JOYPAD1_HELD_ADDR) &= (uint16_t)~0x0040u;
            if (!(r->p & SOE_Z)) {
                SOE_AT(0xCF34);
                ABS16(r, RING_MENU_CALLER_ACTOR_ADDR) = 0x4E89u;
                ABS16(r, RING_MENU_STATUS_FLAGS_ADDR) |= 2u;
            }
        }
        SOE_AT(0xCF40);
        r->a = ABS16(r, ACTION_BUTTON_ADDR);
        soe_bit_imm(r, ABS16(r, JOYPAD1_HELD_ADDR), r->a);
        ABS16(r, JOYPAD1_HELD_ADDR) &= (uint16_t)~r->a;
        kept = r->p & SOE_Z;
        r->p = (uint8_t)((r->p & ~SOE_N) | ((int16_t)r->a < 0 ? SOE_N : 0));
        if (!kept) {
            SOE_AT(0xCF48);
            soe_call_rts(0x8FABEDu, r);   /* talk_to_entity_in_front */
            if (!(r->p & SOE_C)) {
                SOE_AT(0xCFC2);
                entity_start_default_action_anim_bind(soe_pass(r));
                return;
            }
            SOE_AT(0xCF4D);
            r->a = (ABS16(r, ENTITY_COMPANION_DOG_ADDR + 0x62u) & 0xFF00u) | ABS16(r, ROOM_METATILE_WIDTH_ADDR);
            soe_io_write16(WRMPYA, r->a);
            io_value = soe_io_read16(RDMPYL);
            soe_carry(r, false);
            r->a = soe_adc16(r, ABS16(r, ENTITY_COMPANION_DOG_ADDR + 0x62u) & 0x00FFu, io_value);
            r->x = ABS16(r, ENTITY_COMPANION_DOG_ADDR + 0x22u);
            SOE_LOAD(0xCF66, r->x);
            kept_2 = (r->a & 0x8000u) != 0;
            r->a = (uint16_t)(r->a << 1);
            soe_nz16(r, r->x);
            soe_carry(r, kept_2);
            soe_call_rts(0x8F0000u | LONG16(0x8F0000u | (0xC3A3u + r->x)), r);
            r->x = r->a;
            SOE_LOAD(0xCF6C, r->x);
            r->x = RAM16(ROOM_METATILE_GRID_ADDR + r->x);
            SOE_LOAD(0xCF71, r->x);
            r->a = RAM16(0x10004u + r->x);
            r->p = (uint8_t)((r->p & ~SOE_N) | ((int16_t)r->a < 0 ? SOE_N : 0));
            soe_bit_imm(r, r->a, 0x8000u);
            if ((r->a & 0x8000u) == 0) {
                goto at_CFC6;
            }
            SOE_AT(0xCF7B);
            soe_call_rtl(0x8FAC84u, r);   /* player_b_trigger_search_box_setup */
        }
        SOE_AT(0xCF7F);
        r->a = ABS16(r, ENTITY_TICK_FLAGS_12_ADDR);
        if ((r->a & 0x0800u) == 0) {
            goto at_CF9D;
        }
        SOE_AT(0xCF87);
        r->a = ABS16(r, INPUT_P1_HELD_BUTTONS_ADDR);
        r->p = (uint8_t)((r->p & ~SOE_V) | ((ABS16(r, ACTION_BUTTON_ADDR) & 0x4000u) != 0 ? SOE_V : 0));
        if ((r->a & ABS16(r, ACTION_BUTTON_ADDR)) != 0) {
            goto at_CF9D;
        }
        SOE_AT(0xCF8F);
        soe_cmp16(r, ABS16(r, ENTITY_COMPANION_DOG_ADDR + 0x2Eu), 0x0401u);
        if (ABS16(r, ENTITY_COMPANION_DOG_ADDR + 0x2Eu) < 0x0401u) {
            goto at_CF97;
        }
    at_CFC6:
        SOE_AT(0xCFC6);
        if (ABS16(r, ENTITY_COMPANION_DOG_ADDR + 0x2Au) != 0) {
            SOE_AT(0xCFCB);
            if (ABS16(r, PACIFIED_ADDR) != 0) {
                goto at_CF9D;
            }
            SOE_AT(0xCFD0);
            soe_bit_imm(r, ABS16(r, ENTITY_COMPANION_DOG_ADDR + 0x12u), 0x0800u);
            ABS16(r, ENTITY_COMPANION_DOG_ADDR + 0x12u) |= 0x0800u;
            r->a = 0x0800u;
            r->p = (uint8_t)((r->p & ~SOE_N) | ((int16_t)r->a < 0 ? SOE_N : 0));
            select_attack_level_by_stamina_bind(soe_pass(r));
            return;
        }
    at_CF97:
        SOE_AT(0xCF97);
        ABS16(r, ENTITY_COMPANION_DOG_ADDR + 0x12u) &= (uint16_t)~0x0800u;
    at_CF9D:
        SOE_AT(0xCF9D);
        if (ABS16(r, ENTITY_COMPANION_DOG_ADDR + 0x2Au) == 0) {
            SOE_AT(0xCFDA);
            r->a = ABS16(r, JOYPAD1_HELD_ADDR);
            r->p = (uint8_t)((r->p & ~SOE_N) | ((int16_t)r->a < 0 ? SOE_N : 0));
            soe_bit_imm(r, r->a, 0x0F00u);
            if ((r->a & 0x0F00u) == 0) {
                SOE_AT(0xCFE6);
                r->x = ABS16(r, DOG_FORM_BASE_MAGIC_DEF_ADDR);
                r->y = 0x4F37u;
                soe_nz16(r, r->y);
                anim_start_record_bind(soe_pass(r));
                return;
            }
            SOE_AT(0xCFE2);
            entity_anim_set_walk_bind(soe_pass(r));
            return;
        }
        SOE_AT(0xCFA2);
        r->a = ABS16(r, INPUT_P1_HELD_BUTTONS_ADDR);
        if ((r->a & 0x0030u) == 0) {
            SOE_AT(0xCFAD);
            r->a = ABS16(r, JOYPAD1_HELD_ADDR);
            r->p = (uint8_t)((r->p & ~SOE_N) | ((int16_t)r->a < 0 ? SOE_N : 0));
            soe_bit_imm(r, r->a, 0x0F00u);
            if ((r->a & 0x0F00u) == 0) {
                SOE_AT(0xCFC2);
                entity_start_default_action_anim_bind(soe_pass(r));
                return;
            }
            SOE_AT(0xCFB5);
            soe_bit16(r, r->a, ABS16(r, RUN_BUTTON_ADDR));
            if (!(r->p & SOE_Z)) {
                SOE_AT(0xCFBE);
                soe_call_rtl(0x9082A8u, r);   /* party_run_step */
                return;
            }
            SOE_AT(0xCFBA);
            entity_anim_set_walk_bind(soe_pass(r));
            return;
        }
        SOE_AT(0xCFAA);
        SOE_AT(0xCFF0);
        r->a = ABS16(r, JOYPAD1_HELD_ADDR + 1u) & 0x000Fu;
        if (r->a != 0) {
            SOE_AT(0xCFF8);
            r->x = r->a;
            SOE_LOAD(0xCFF8, r->x);
            if (ABS16(r, DOG_INPUT_MODE_ADDR) == 0) {
                SOE_AT(0xD004);
                r->a = ROM16(0x8FCBFEu + r->x);
            } else {
                SOE_AT(0xCFFE);
                r->a = ROM16(0x8FCC0Eu + r->x);
            }
            SOE_AT(0xD008);
            ABS16(r, ENTITY_COMPANION_DOG_ADDR + 0x22u) = r->a & 0x00FFu;
            r->a = ABS16(r, DOG_FORM_ANIM_9_ADDR);
            r->x = ABS16(r, DOG_FORM_ANIM_10_ADDR);
            soe_nz16(r, r->x);
            sub_908260_bind(soe_pass(r));
            return;
        }
    }
    SOE_AT(0xD018);
    ABS16(r, ENTITY_COMPANION_DOG_ADDR + 0x78u) = 9u;
    r->a = ABS16(r, DOG_ROAM_WAYPOINT_ACTIVE_ADDR);
    soe_nz16(r, r->a);
    if (r->a == 0) {
        SOE_AT(0xD054);
        r->x = ABS16(r, DOG_FORM_ANIM_9_ADDR);
        r->y = 0x4F37u;
        soe_nz16(r, r->y);
        anim_start_record_bind(soe_pass(r));
        return;
    }
    SOE_AT(0xD023);
    multipart_child_create_with_flag_1000_bind(soe_pass(r));
    if (r->p & SOE_N) {
        SOE_AT(0xD054);
        r->x = ABS16(r, DOG_FORM_ANIM_9_ADDR);
        r->y = 0x4F37u;
        soe_nz16(r, r->y);
        anim_start_record_bind(soe_pass(r));
        return;
    }
    SOE_AT(0xD029);
    DP16(r, 0x46u) = ABS16(r, DOG_ROAM_TARGET_X_ADDR);
    DP16(r, 0x48u) = ABS16(r, DOG_ROAM_TARGET_Y_ADDR);
    r->a = ABS16(r, DOG_ROAM_TARGET_PLANE_ADDR);
    DP16(r, 0x44u) = r->a;
    soe_nz16(r, r->a);
    waypoint_set_target_coordinates_bind(soe_pass(r));
    soe_call_rtl(0x8F9C24u, r);   /* companion_waypoint_prune_and_steer */
    r->x = DP16(r, 0x4Eu);
    SOE_LOAD(0xD040, r->x);
    r->a = ABSI16(r, COMPANION_NAV_FLAGS_ADDR, r->x);
    if ((r->a & 0x0020u) == 0) {
        SOE_AT(0xD054);
        r->x = ABS16(r, DOG_FORM_ANIM_9_ADDR);
        r->y = 0x4F37u;
        soe_nz16(r, r->y);
        anim_start_record_bind(soe_pass(r));
        return;
    }
    SOE_AT(0xD04A);
    r->a = ABS16(r, DOG_FORM_ANIM_9_ADDR);
    r->x = ABS16(r, DOG_FORM_ANIM_10_ADDR);
    soe_nz16(r, r->x);
    sub_908260_bind(soe_pass(r));
}
