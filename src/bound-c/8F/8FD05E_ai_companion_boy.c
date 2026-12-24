/*
 * $8F:D05E ai_companion_boy, RTL, 16-bit A, 16-bit X and Y.
 * Behaviour $04 COMPANION_BOY — the Boy when the Dog is controlled.
 *
 * Fights by the player's AI settings for the Boy.
 *
 * Drafted from the asm by tools/c-to-rom/draft.mts; the description is the knowledge entry's (confirmed).
 */
#include "soe.h"
#include "soe_ram.h"

#define RDMPYL      0x4216u
#define WRMPYA      0x4202u

void dog_forage_random_timer_reset_bind(soe_regs r);   /* $8F:B28D */
void select_attack_level_by_stamina_bind(soe_regs r);   /* $90:82D8 */
void entity_anim_set_walk_bind(soe_regs r);   /* $90:824B */
void random_number_generator_bind(soe_regs r);   /* $80:859B */
void anim_start_record_bind(soe_regs r);   /* $90:8124 */
void entity_start_default_action_anim_bind(soe_regs r);   /* $90:828E */
void particle_emitter_bind_entity_coordinates_bind(soe_regs r);   /* $8F:A78A */
void entity_set_flag_0040_bind(soe_regs r);   /* $90:811B */
void multipart_child_free_primary_bind(soe_regs r);   /* $8F:98FE */
void entity_cardinal_facing_direction_resolve_bind(soe_regs r);   /* $8F:9DBD */
void enemy_attack_reach_test_bind(soe_regs r);   /* $8F:D9D1 */
void face_cardinal_bind(soe_regs r);   /* $80:AE78 */
void multipart_child_get_or_create_primary_bind(soe_regs r);   /* $8F:9877 */
void companion_idle_sniff_and_scratch_random_dice_roll_bind(soe_regs r);   /* $8F:AB92 */

SOE_WRAM_DB(ai_companion_boy)

SOE_ENTRY_DB(ai_companion_boy, 0x8FABED, 0x8FAC84, 0x9082D8, 0x90824B, 0x9082A8, 0x908124, 0x90828E, 0x8FA78A, 0x8FD1BF, 0x8FD787, 0x90811B, 0x8F98FE, 0x8F9DBD, 0x8FD9D1, 0x8F9877, 0x8F9C24, 0x8FAB92)

SOE_BIND(ai_companion_boy, 0x8FD05E, RTL)
{
    uint16_t io_value;
    uint16_t saved_a;
    uint16_t saved_x;
    bool kept;
    bool kept_2;

    SOE_AT(0xD05E);
    soe_cmp16(r, r->y, ABS16(r, CAMERA_TARGET_ACTOR_PTR_ADDR));
    if (r->y != ABS16(r, CAMERA_TARGET_ACTOR_PTR_ADDR)) {
        SOE_AT(0xD066);
        r->x = ABSI16(r, 0x0098u, r->y);
        DP16(r, 0x4Eu) = r->x;
        r->y = 0x4F37u;
        soe_nz16(r, r->y);
        particle_emitter_bind_entity_coordinates_bind(soe_pass(r));
        r->y = 0x4E89u;
        soe_nz16(r, r->y);
        soe_call_rts(0x8FD1BFu, r);   /* ai_companion_tether */
        r->a = ABS16(r, BOY_AI_AGGRESSION_SETTING_ADDR);
        soe_nz16(r, r->a);
        soe_call_rts(0x8FD787u, r);   /* ai_companion_pick_target */
        if (r->p & SOE_Z) {
            SOE_AT(0xD09A);
            multipart_child_free_primary_bind(soe_pass(r));
            ABSI16(r, 0x0078u, r->y) = 4u;
            r->a = 4u;
            soe_nz16(r, r->a);
            entity_start_default_action_anim_bind(soe_pass(r));
            return;
        }
        SOE_AT(0xD080);
        r->x = ABS16(r, ROOM_STEP_TRIGGER_ADDR);
        SOE_LOAD(0xD083, r->x);
        r->a = ABS16(r, ENTITY_PLAYER_BOY_ADDR + 0x2Eu);
        soe_cmp16(r, r->a, ROM16(0x8FDDB3u + r->x));
        if ((int16_t)(r->a - ROM16(0x8FDDB3u + r->x)) >= 0) {
            SOE_AT(0xD08F);
            enemy_attack_reach_test_bind(soe_pass(r));
            if (r->p & SOE_C) {
                SOE_AT(0xD097);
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
            SOE_AT(0xD094);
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
        SOE_AT(0xD08C);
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
    SOE_AT(0xD063);
    SOE_AT(0xCD88);
    r->a = ABS16(r, BOY_IDLE_TIMER_ADDR);
    DP16(r, 0x10u) = r->a;
    soe_nz16(r, r->a);
    dog_forage_random_timer_reset_bind(soe_pass(r));
    r->a = ABS16(r, ENTITY_TICK_FLAGS_12_ADDR);
    if ((r->a & 0x0800u) != 0) {
        SOE_AT(0xCD99);
        r->a = ABS16(r, ACTION_BUTTON_ADDR);
        r->p = (uint8_t)((r->p & ~SOE_V) | ((ABS16(r, INPUT_P1_HELD_BUTTONS_ADDR) & 0x4000u) != 0 ? SOE_V : 0));
        if ((r->a & ABS16(r, INPUT_P1_HELD_BUTTONS_ADDR)) != 0) {
            SOE_AT(0xCDA1);
            r->a = ABS16(r, ENTITY_PLAYER_BOY_ADDR + 0x2Eu);
            soe_cmp16(r, r->a, 0x0400u);
            if ((int16_t)(r->a - 0x0400u) >= 0) {
                SOE_AT(0xCDA9);
                soe_carry(r, false);
                r->a = soe_adc16(r, (uint16_t)(r->a + ABS16(r, BOY_STATS_ADDR + 0x2Eu)), 0xFFFDu);
                soe_cmp16(r, r->a, ABS16(r, BOY_STATS_ADDR + 0x2Cu));
                if (r->a >= ABS16(r, BOY_STATS_ADDR + 0x2Cu)) {
                    SOE_AT(0xCDB6);
                    r->a = ABS16(r, BOY_STATS_ADDR + 0x2Cu);
                }
                SOE_AT(0xCDB9);
                ABS16(r, ENTITY_PLAYER_BOY_ADDR + 0x2Eu) = r->a;
            }
        }
    }
    SOE_AT(0xCDBC);
    r->a = ABS16(r, JOYPAD1_HELD_ADDR + 1u) & 0x000Fu;
    if (r->a != 0) {
        SOE_AT(0xCDC4);
        r->x = r->a;
        SOE_LOAD(0xCDC4, r->x);
        r->a = ABS16(r, ENTITY_PLAYER_BOY_ADDR + 0x14u);
        if ((r->a & 0xC000u) == 0) {
            SOE_AT(0xCDD3);
            r->a = ROM16(0x8FCBFEu + r->x);
        } else {
            SOE_AT(0xCDCD);
            r->a = ROM16(0x8FCC0Eu + r->x);
        }
        SOE_AT(0xCDD7);
        ABS16(r, ENTITY_PLAYER_BOY_ADDR + 0x22u) = r->a & 0x00FFu;
    }
    SOE_AT(0xCDDD);
    soe_bit_imm(r, ABS16(r, JOYPAD1_HELD_ADDR), 0x4000u);
    ABS16(r, JOYPAD1_HELD_ADDR) &= (uint16_t)~0x4000u;
    if (!(r->p & SOE_Z)) {
        SOE_AT(0xCDE5);
        ABS16(r, RING_MENU_CALLER_ACTOR_ADDR) = 0x4E89u;
        ABS16(r, RING_MENU_STATUS_FLAGS_ADDR) |= 2u;
    }
    SOE_AT(0xCDF1);
    r->a = ABS16(r, ENTITY_COMPANION_DOG_ADDR + 0x10u);
    if ((r->a & 0x1021u) == 0) {
        SOE_AT(0xCDF9);
        soe_bit_imm(r, ABS16(r, JOYPAD1_HELD_ADDR), 0x0040u);
        ABS16(r, JOYPAD1_HELD_ADDR) &= (uint16_t)~0x0040u;
        if (!(r->p & SOE_Z)) {
            SOE_AT(0xCE01);
            ABS16(r, RING_MENU_CALLER_ACTOR_ADDR) = 0x4F37u;
            ABS16(r, RING_MENU_STATUS_FLAGS_ADDR) |= 4u;
        }
    }
    SOE_AT(0xCE0D);
    r->a = ABS16(r, ACTION_BUTTON_ADDR);
    soe_bit_imm(r, ABS16(r, JOYPAD1_HELD_ADDR), r->a);
    ABS16(r, JOYPAD1_HELD_ADDR) &= (uint16_t)~r->a;
    kept = r->p & SOE_Z;
    r->p = (uint8_t)((r->p & ~SOE_N) | ((int16_t)r->a < 0 ? SOE_N : 0));
    if (!kept) {
        SOE_AT(0xCE15);
        soe_call_rts(0x8FABEDu, r);   /* talk_to_entity_in_front */
        if (!(r->p & SOE_C)) {
            goto at_CE89;
        }
        SOE_AT(0xCE1A);
        soe_io_write16(WRMPYA, (ABS16(r, ENTITY_PLAYER_BOY_ADDR + 0x62u) & 0xFF00u) | ABS16(r, ROOM_METATILE_WIDTH_ADDR));
        io_value = soe_io_read16(RDMPYL);
        soe_carry(r, false);
        r->a = soe_adc16(r, ABS16(r, ENTITY_PLAYER_BOY_ADDR + 0x62u) & 0x00FFu, io_value);
        r->x = ABS16(r, ENTITY_PLAYER_BOY_ADDR + 0x22u);
        SOE_LOAD(0xCE33, r->x);
        kept_2 = (r->a & 0x8000u) != 0;
        r->a = (uint16_t)(r->a << 1);
        soe_nz16(r, r->x);
        soe_carry(r, kept_2);
        soe_call_rts(0x8F0000u | LONG16(0x8F0000u | (0xC3A3u + r->x)), r);
        r->x = r->a;
        SOE_LOAD(0xCE39, r->x);
        r->x = RAM16(ROOM_METATILE_GRID_ADDR + r->x);
        SOE_LOAD(0xCE3E, r->x);
        r->a = RAM16(0x10004u + r->x);
        r->p = (uint8_t)((r->p & ~SOE_N) | ((int16_t)r->a < 0 ? SOE_N : 0));
        soe_bit_imm(r, r->a, 0x8000u);
        if ((r->a & 0x8000u) == 0) {
            goto at_CE9C;
        }
        SOE_AT(0xCE48);
        saved_a = r->a;
        SOE_PUSH(0xCE48, saved_a);
        soe_call_rtl(0x8FAC84u, r);   /* player_b_trigger_search_box_setup */
        r->a = saved_a ^ 0x0900u;
        if ((r->a & 0x0F00u) == 0) {
            goto at_CE9C;
        }
    }
    SOE_AT(0xCE56);
    r->a = ABS16(r, ENTITY_TICK_FLAGS_12_ADDR);
    if ((r->a & 0x0800u) == 0) {
        goto at_CE74;
    }
    SOE_AT(0xCE5E);
    r->a = ABS16(r, INPUT_P1_HELD_BUTTONS_ADDR);
    r->p = (uint8_t)((r->p & ~SOE_V) | ((ABS16(r, ACTION_BUTTON_ADDR) & 0x4000u) != 0 ? SOE_V : 0));
    if ((r->a & ABS16(r, ACTION_BUTTON_ADDR)) != 0) {
        goto at_CE74;
    }
    SOE_AT(0xCE66);
    soe_cmp16(r, ABS16(r, ENTITY_PLAYER_BOY_ADDR + 0x2Eu), 0x0401u);
    if (ABS16(r, ENTITY_PLAYER_BOY_ADDR + 0x2Eu) < 0x0401u) {
        SOE_AT(0xCE6E);
        ABS16(r, ENTITY_PLAYER_BOY_ADDR + 0x12u) &= (uint16_t)~0x0800u;
        goto at_CE74;
    }
at_CE9C:
    SOE_AT(0xCE9C);
    if (ABS16(r, PACIFIED_ADDR) == 0) {
        SOE_AT(0xCEA1);
        soe_bit_imm(r, ABS16(r, ENTITY_PLAYER_BOY_ADDR + 0x12u), 0x0800u);
        ABS16(r, ENTITY_PLAYER_BOY_ADDR + 0x12u) |= 0x0800u;
        r->a = 0x0800u;
        r->p = (uint8_t)((r->p & ~SOE_N) | ((int16_t)r->a < 0 ? SOE_N : 0));
        select_attack_level_by_stamina_bind(soe_pass(r));
        return;
    }
at_CE74:
    SOE_AT(0xCE74);
    r->a = ABS16(r, JOYPAD1_HELD_ADDR);
    if ((r->a & 0x0F00u) != 0) {
        SOE_AT(0xCE7C);
        soe_bit16(r, r->a, ABS16(r, RUN_BUTTON_ADDR));
        if (!(r->p & SOE_Z)) {
            SOE_AT(0xCE85);
            soe_call_rtl(0x9082A8u, r);   /* party_run_step */
            return;
        }
        SOE_AT(0xCE81);
        entity_anim_set_walk_bind(soe_pass(r));
        return;
    }
at_CE89:
    SOE_AT(0xCE89);
    r->a = ABS16(r, BOY_IDLE_ANIMATION_ADDR);
    soe_nz16(r, r->a);
    if (r->a == 0) {
        SOE_AT(0xCE98);
        entity_start_default_action_anim_bind(soe_pass(r));
        return;
    }
    SOE_AT(0xCE8E);
    r->a = (uint16_t)(DP16(r, 0x10u) - 1u);
    ABS16(r, BOY_IDLE_TIMER_ADDR) = r->a;
    soe_nz16(r, r->a);
    if (r->a == 0) {
        SOE_AT(0xCEAB);
        random_number_generator_bind(soe_pass(r));
        ABS16(r, BOY_IDLE_ROLL_ADDR) = (uint16_t)((r->a | 0xFFF0u) + 1u);
    } else {
        SOE_AT(0xCE96);
        if (!(r->p & SOE_N)) {
            SOE_AT(0xCE98);
            entity_start_default_action_anim_bind(soe_pass(r));
            return;
        }
    }
    SOE_AT(0xCEB6);
    r->a = ABS16(r, BOY_IDLE_ROLL_ADDR);
    r->y = 0x4E89u;
    if ((int16_t)r->a < 0) {
        SOE_AT(0xCEC5);
        r->x = ABS16(r, BOY_IDLE_ANIMATION_ADDR);
        soe_nz16(r, r->x);
        anim_start_record_bind(soe_pass(r));
        return;
    }
    SOE_AT(0xCEBE);
    r->x = ABS16(r, BOY_IDLE_ANIMATION_RARE_ADDR);
    soe_nz16(r, r->x);
    anim_start_record_bind(soe_pass(r));
}
