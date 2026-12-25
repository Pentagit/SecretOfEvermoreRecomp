/*
 * $91:BC28 status_effects_tick_all, RTS, 16-bit A, 16-bit X and Y.
 * Status Effects Per-Frame Tick Dispatcher.
 *
 * Dispatches active status effect timer countdowns and per-frame logic: - Increments frame counter `$0FB2`. - Masks out
 * recency flag (bit 15). - Dispatches execution via status jump table `$91:AE31,X` (Atlas, Barrier, Defend, Reflect,
 * Speed, etc.). - Invokes cleanup handler and prints wear-off message when timers expire. Full clean C decompilation:
 * `docs/disassembly/combat/status-effects.md`.
 *
 * Drafted from the asm by tools/c-to-rom/draft.mts; the description is the knowledge entry's (confirmed).
 */
#include "soe.h"
#include "soe_ram.h"

void cutscene_script_enqueue_bind(soe_regs r);   /* $8C:C521 */
void random_number_generator_bind(soe_regs r);   /* $80:859B */

SOE_ENTRY_DB(status_effects_tick_all, 0x8FC824, 0x8CCE5C, 0x91B464, 0x91B621, 0x91B3E2, 0x91B3A4, 0x91B137)

SOE_BIND(status_effects_tick_all, 0x91BC28, RTS)
{
    uint16_t saved_y_6;
    uint16_t saved_y_4;
    uint16_t saved_y_3;
    uint16_t saved_y_5;
    uint16_t saved_y_2;
    uint16_t saved_y;

    SOE_AT(0xBC28);
    ABS16(r, STATUS_EFFECTS_FRAME_COUNTER_ADDR)++;
    r->a &= 0x7FFFu;
    r->x = r->a;
    SOE_LOAD(0xBC2E, r->x);
    soe_nz16(r, r->x);
    switch (r->x) {
    case 0u: goto at_AF68;
    case 2u: goto at_AF71;
    case 8u: goto at_B28B;
    case 0x000Au: goto at_B298;
    case 0x0018u: goto at_B0FE;
    case 0x001Au: goto at_B107;
    case 0x0020u: goto at_AED1;
    case 0x0022u: goto at_AEF5;
    case 0x0028u: goto at_B02A;
    case 0x002Au: goto at_B06D;
    case 0x0038u: goto at_B33C;
    case 0x003Au: goto at_B356;
    case 0x0040u: goto at_B167;
    case 0x0042u: goto at_B1C8;
    case 0x0048u: goto at_B212;
    case 0x004Au: goto at_B21B;
    case 0x0050u: goto at_B2E5;
    case 0x0052u: goto at_B30C;
    case 0x0060u: goto at_B4BA;
    case 0x0062u: goto at_B4C7;
    case 0x0068u: goto at_B512;
    case 0x0070u: goto at_B392;
    case 0x0072u: case 0x007Au: case 0x008Au: case 0x0092u: case 0x009Au: goto at_B391;
    case 0x0078u: goto at_B3D0;
    case 0x0080u: goto at_B4E6;
    case 0x0082u: goto at_B500;
    case 0x0088u: goto at_B40E;
    case 0x0090u: goto at_B444;
    case 0x0098u: goto at_B53E;
    default: break;
    }
    soe_call_rts(0x910000u | LONG16(0x910000u | (0xAE31u + r->x)), r);   /* a jump: the handler returns for this routine */
    return;
at_B53E:
    SOE_AT(0xB53E);
    r->a = ABS16(r, DP16(r, 0x60u));
    if (r->a != 0) {
        goto at_B55C;
    }
    SOE_AT(0xB542);
    r->a++;
    ABS16(r, DP16(r, 0x60u)) = r->a;
    r->y = ABS16(r, CAMERA_TARGET_ACTOR_PTR_ADDR);
    soe_nz16(r, r->y);
    soe_call_rtl(0x8FC824u, r);   /* spell_screen_projection_with_elevation */
    ABS16(r, BARRIER_WINDOW_CENTER_X_ADDR) = DP16(r, 0x02u);
    r->a = DP16(r, 0x04u);
    ABS16(r, BARRIER_SCANLINE_OFFSET_ADDR) = r->a;
    soe_nz16(r, r->a);
    soe_carry(r, false);
    soe_call_rtl(0x91C7F5u, r);   /* spell_barrier_collision_box_clear_and_init */
    return;
at_B55C:
    SOE_AT(0xB55C);
    soe_cmp16(r, r->a, 1u);
    if (r->a != 1u) {
        goto at_B57B;
    }
    SOE_AT(0xB561);
    r->a = ABS16(r, PPU_WINDOW_LOGIC_FLAG_ADDR);
    soe_nz16(r, r->a);
    if (r->a == 0) {
        goto at_B5AD;
    }
    SOE_AT(0xB566);
    soe_call_rtl(0x91C899u, r);   /* collision_tilemap_spatial_raycast_and_barrier_test */
    r->a = RAM16(BARRIER_RADIUS_ADDR) >> 4;
    soe_cmp16(r, r->a, 0x0010u);
    if (r->a == 0x0010u) {
        goto at_B57A;
    }
    SOE_AT(0xB577);
    ABS16(r, JOYPAD1_TRIGGERED_ADDR) = r->a;
at_B57A:
    SOE_AT(0xB57A);
    return;
at_B57B:
    SOE_AT(0xB57B);
    soe_cmp16(r, r->a, 2u);
    if (r->a != 2u) {
        goto at_B587;
    }
    SOE_AT(0xB580);
    ABS16(r, DP16(r, 0x62u)) = ABS16(r, CURRENT_ROOM_ID_ADDR);
    goto at_B5AD;
at_B587:
    SOE_AT(0xB587);
    soe_cmp16(r, r->a, 3u);
    if (r->a != 3u) {
        goto at_B59A;
    }
    SOE_AT(0xB58C);
    saved_y_6 = r->y;
    SOE_PUSH(0xB58F, saved_y_6);
    r->x = ABS16(r, ROOM_HOOK_4_SCRIPT_ID_ADDR);
    r->y = ABS16(r, ENTITY_PTR_BOY_ADDR);
    soe_nz16(r, r->y);
    soe_call_rtl(0x8CCE5Cu, r);   /* launch_trigger_script */
    r->y = saved_y_6;
    goto at_B5AD;
at_B59A:
    SOE_AT(0xB59A);
    if (r->a != 4u) {
        goto at_B5B3;
    }
    SOE_AT(0xB59F);
    r->a = ABS16(r, DP16(r, 0x62u));
    soe_cmp16(r, r->a, ABS16(r, CURRENT_ROOM_ID_ADDR));
    if (r->a == ABS16(r, CURRENT_ROOM_ID_ADDR)) {
        goto at_B5B2;
    }
    SOE_AT(0xB5A6);
    ABS16(r, JOYPAD1_TRIGGERED_ADDR) = r->d;
    ABS16(r, AUDIO_TARGET_VOLUME_ADDR) = r->d;
    goto at_B5AD;
at_B5B3:
    SOE_AT(0xB5B3);
    soe_cmp16(r, r->a, 5u);
    if (r->a != 5u) {
        goto at_B5D6;
    }
    SOE_AT(0xB5B8);
    r->a++;
    ABS16(r, DP16(r, 0x60u)) = r->a;
    r->y = ABS16(r, CAMERA_TARGET_ACTOR_PTR_ADDR);
    soe_nz16(r, r->y);
    soe_call_rtl(0x8FC824u, r);   /* spell_screen_projection_with_elevation */
    ABS16(r, BARRIER_WINDOW_CENTER_X_ADDR) = DP16(r, 0x02u);
    r->a = DP16(r, 0x04u);
    ABS16(r, BARRIER_SCANLINE_OFFSET_ADDR) = r->a;
    soe_nz16(r, r->a);
    soe_carry(r, true);
    soe_call_rtl(0x91C7F5u, r);   /* spell_barrier_collision_box_clear_and_init */
    ABS16(r, JOYPAD1_TRIGGERED_ADDR) = r->d;
    r->a = r->d;
    soe_nz16(r, r->a);
    return;
at_B5D6:
    SOE_AT(0xB5D6);
    soe_cmp16(r, r->a, 6u);
    if (r->a != 6u) {
        goto at_B5F5;
    }
    SOE_AT(0xB5DB);
    r->a = ABS16(r, PPU_WINDOW_LOGIC_FLAG_ADDR);
    soe_nz16(r, r->a);
    if (r->a == 0) {
        goto at_B5AD;
    }
    SOE_AT(0xB5E0);
    soe_call_rtl(0x91C899u, r);   /* collision_tilemap_spatial_raycast_and_barrier_test */
    r->a = RAM16(BARRIER_RADIUS_ADDR) >> 4;
    soe_cmp16(r, r->a, 0x0010u);
    if (r->a == 0x0010u) {
        goto at_B5F4;
    }
    SOE_AT(0xB5F1);
    ABS16(r, JOYPAD1_TRIGGERED_ADDR) = r->a;
at_B5F4:
    SOE_AT(0xB5F4);
    return;
at_B5F5:
    SOE_AT(0xB5F5);
    soe_cmp16(r, r->a, 7u);
    if (r->a != 7u) {
        goto at_B61B;
    }
    SOE_AT(0xB5FA);
    r->x = 0x0098u;
    soe_nz16(r, r->x);
    soe_carry(r, false);
    soe_call_rtl(0x91B9A7u, r);   /* status_effect_cure_and_remove */
    ABSI16(r, 0x0010u, 0x4E89u) &= 0xEFFFu;
    r->a = ABSI16(r, 0x0010u, 0x4F37u) & 0xEFFFu;
    ABSI16(r, 0x0010u, 0x4F37u) = r->a;
    r->x = 0x4F37u;
    soe_nz16(r, r->a);
    return;
at_B61B:
    SOE_AT(0xB61B);
    ABS16(r, JOYPAD1_TRIGGERED_ADDR) = r->d;
at_B5AD:
    SOE_AT(0xB5AD);
    r->a = (uint16_t)(ABS16(r, DP16(r, 0x60u)) + 1u);
    ABS16(r, DP16(r, 0x60u)) = r->a;
    soe_nz16(r, r->a);
at_B5B2:
    SOE_AT(0xB5B2);
    return;
at_B444:
    SOE_AT(0xB444);
    r->a = ABS16(r, DP16(r, 0x60u));
    if (r->a == 0) {
        goto at_B49A;
    }
    SOE_AT(0xB448);
    soe_cmp16(r, r->a, 0x0708u);
    if (r->a < 0x0708u) {
        goto at_B464;
    }
    SOE_AT(0xB44D);
    r->x = 0x0090u;
    soe_nz16(r, r->x);
    soe_carry(r, false);
    soe_call_rtl(0x91B9A7u, r);   /* status_effect_cure_and_remove */
    DP16(r, 0x22u) = 0xB4A6u;
    DP16(r, 0x24u) = 0x0091u;
    r->a = 0x0091u;
    soe_nz16(r, r->a);
    cutscene_script_enqueue_bind(soe_pass(r));
    return;
at_B464:
    SOE_AT(0xB464);
    soe_call_rts(0x91B464u, r);   /* companion_dog_attack_charge_tick */
    return;
at_B49A:
    SOE_AT(0xB49A);
    ABS16(r, DP16(r, 0x62u)) = 0x01E0u;
    r->a = ABS16(r, DP16(r, 0x60u));
    soe_nz16(r, r->a);
    soe_call_rts(0x91B464u, r);   /* companion_dog_attack_charge_tick */
    soe_call_rts(0x91B464u, r);   /* companion_dog_attack_charge_tick */
    return;
at_B40E:
    SOE_AT(0xB40E);
    if (ABS16(r, DP16(r, 0x62u)) != 0) {
        goto at_B412;
    }
    SOE_AT(0xB42E);
    r->y = DP16(r, 0x6Cu);
    if (r->y == 0) {
        goto at_B439;
    }
    SOE_AT(0xB432);
    ABS16(r, DP16(r, 0x62u)) = ABSI16(r, 0x002Au, r->y);
    goto at_B412;
at_B439:
    SOE_AT(0xB439);
    ABS16(r, DP16(r, 0x62u)) = ABS16(r, RAW_STRIKE_POWER_ADDR);
at_B412:
    SOE_AT(0xB412);
    r->a = ABS16(r, DP16(r, 0x60u));
    soe_nz16(r, r->a);
    if (r->a == 0) {
        goto at_B41B;
    }
    SOE_AT(0xB416);
    soe_cmp16(r, r->a, 0x00F0u);
    if (r->a >= 0x00F0u) {
        goto at_B41B;
    }
    SOE_AT(0xB440);
    r->a++;
    ABS16(r, DP16(r, 0x60u)) = r->a;
    soe_nz16(r, r->a);
    return;
at_B41B:
    SOE_AT(0xB41B);
    random_number_generator_bind(soe_pass(r));
    soe_carry(r, false);
    r->a = soe_adc16(r, r->a & 0x000Fu, ABS16(r, DP16(r, 0x62u)));
    soe_call_rts(0x91B621u, r);   /* entity_apply_strike_if_not_moving */
    ABS16(r, DP16(r, 0x60u)) = 1u;
    r->a = 1u;
    soe_nz16(r, r->a);
    return;
at_B4E6:
    SOE_AT(0xB4E6);
    r->a = ABS16(r, DP16(r, 0x60u));
    if (r->a == 0) {
        goto at_B4F3;
    }
    SOE_AT(0xB4EA);
    soe_cmp16(r, r->a, 0x04B0u);
    if (r->a < 0x04B0u) {
        goto at_B4EF;
    }
at_B500:
    SOE_AT(0xB500);
    r->a = ABSI16(r, 0x0014u, r->y) & 0xDFFFu;
    ABSI16(r, 0x0014u, r->y) = r->a;
    r->x = 0xB4E6u;
    soe_nz16(r, r->x);
    soe_carry(r, false);
    soe_call_rtl(0x91B9A7u, r);   /* status_effect_cure_and_remove */
    return;
at_B4F3:
    SOE_AT(0xB4F3);
    ABSI16(r, 0x0014u, r->y) |= 0x2000u;
    r->a = ABS16(r, DP16(r, 0x60u));
at_B4EF:
    SOE_AT(0xB4EF);
    r->a++;
    ABS16(r, DP16(r, 0x60u)) = r->a;
    soe_nz16(r, r->a);
    return;
at_B3D0:
    SOE_AT(0xB3D0);
    r->a = ABS16(r, DP16(r, 0x60u));
    if (r->a == 0) {
        goto at_B402;
    }
    SOE_AT(0xB3D4);
    soe_cmp16(r, r->a, 0x1194u);
    if (r->a < 0x1194u) {
        goto at_B3E2;
    }
    SOE_AT(0xB3D9);
    r->x = 0x0078u;
    soe_nz16(r, r->x);
    soe_carry(r, false);
    soe_call_rtl(0x91B9A7u, r);   /* status_effect_cure_and_remove */
    return;
at_B3E2:
    SOE_AT(0xB3E2);
    soe_call_rts(0x91B3E2u, r);   /* companion_dog_combat_strike_jitter_roll */
    return;
at_B402:
    SOE_AT(0xB402);
    ABS16(r, DP16(r, 0x62u)) = 0x0078u;
    r->a = ABS16(r, DP16(r, 0x60u));
    soe_nz16(r, r->a);
    soe_call_rts(0x91B3E2u, r);   /* companion_dog_combat_strike_jitter_roll */
    soe_call_rts(0x91B3E2u, r);   /* companion_dog_combat_strike_jitter_roll */
    return;
at_B391:
    SOE_AT(0xB391);
    return;
at_B392:
    SOE_AT(0xB392);
    r->a = ABS16(r, DP16(r, 0x60u));
    if (r->a == 0) {
        goto at_B3C4;
    }
    SOE_AT(0xB396);
    soe_cmp16(r, r->a, 0x0708u);
    if (r->a < 0x0708u) {
        goto at_B3A4;
    }
    SOE_AT(0xB39B);
    r->x = 0x0070u;
    soe_nz16(r, r->x);
    soe_carry(r, false);
    soe_call_rtl(0x91B9A7u, r);   /* status_effect_cure_and_remove */
    return;
at_B3A4:
    SOE_AT(0xB3A4);
    soe_call_rts(0x91B3A4u, r);   /* companion_dog_fixed_combat_strike_interval */
    return;
at_B3C4:
    SOE_AT(0xB3C4);
    ABS16(r, DP16(r, 0x62u)) = 0x0078u;
    r->a = ABS16(r, DP16(r, 0x60u));
    soe_nz16(r, r->a);
    soe_call_rts(0x91B3A4u, r);   /* companion_dog_fixed_combat_strike_interval */
    soe_call_rts(0x91B3A4u, r);   /* companion_dog_fixed_combat_strike_interval */
    return;
at_B512:
    SOE_AT(0xB512);
    r->a = ABS16(r, DP16(r, 0x60u));
    if (r->a == 0) {
        goto at_B531;
    }
    SOE_AT(0xB516);
    soe_cmp16(r, r->a, 0x0E10u);
    if (r->a < 0x0E10u) {
        goto at_B51B;
    }
    SOE_AT(0xB51F);
    r->a = ABSI16(r, 0x0014u, r->y) & 0x7FFFu;
    ABSI16(r, 0x0014u, r->y) = r->a;
    r->x = 0x0068u;
    soe_nz16(r, r->x);
    soe_carry(r, false);
    soe_call_rtl(0x91B9A7u, r);   /* status_effect_cure_and_remove */
    return;
at_B531:
    SOE_AT(0xB531);
    ABSI16(r, 0x0014u, r->y) |= 0x8000u;
    r->a = ABS16(r, DP16(r, 0x60u));
at_B51B:
    SOE_AT(0xB51B);
    r->a++;
    ABS16(r, DP16(r, 0x60u)) = r->a;
    soe_nz16(r, r->a);
    return;
at_B4BA:
    SOE_AT(0xB4BA);
    r->a = ABS16(r, DP16(r, 0x60u));
    if (r->a == 0) {
        goto at_B4D9;
    }
    SOE_AT(0xB4BE);
    soe_cmp16(r, r->a, 0x0708u);
    if (r->a < 0x0708u) {
        goto at_B4C3;
    }
at_B4C7:
    SOE_AT(0xB4C7);
    r->a = ABSI16(r, 0x0014u, r->y) & 0xBFFFu;
    ABSI16(r, 0x0014u, r->y) = r->a;
    r->x = 0x0060u;
    soe_nz16(r, r->x);
    soe_carry(r, false);
    soe_call_rtl(0x91B9A7u, r);   /* status_effect_cure_and_remove */
    return;
at_B4D9:
    SOE_AT(0xB4D9);
    ABSI16(r, 0x0014u, r->y) |= 0x4000u;
    r->a = ABS16(r, DP16(r, 0x60u));
at_B4C3:
    SOE_AT(0xB4C3);
    r->a++;
    ABS16(r, DP16(r, 0x60u)) = r->a;
    soe_nz16(r, r->a);
    return;
at_B2E5:
    SOE_AT(0xB2E5);
    r->a = ABS16(r, DP16(r, 0x62u));
    if (r->a == 0) {
        goto at_B2F0;
    }
    SOE_AT(0xB2E9);
    soe_cmp16(r, r->a, 0x00F0u);
    if (r->a == 0x00F0u) {
        goto at_B30C;
    }
    SOE_AT(0xB2EE);
    SOE_AT(0xB32F);
    ABS16(r, DP16(r, 0x62u)) = (uint16_t)(r->a + 1u);
    r->a = ABSI16(r, 0x0014u, r->y) | 8u;
    ABSI16(r, 0x0014u, r->y) = r->a;
    soe_nz16(r, r->a);
    return;
at_B2F0:
    SOE_AT(0xB2F0);
    r->a = ABS16(r, DP16(r, 0x60u));
    if (r->a == 0) {
        goto at_B302;
    }
    SOE_AT(0xB2F4);
    soe_cmp16(r, r->a, 0x1C20u);
    if (r->a < 0x1C20u) {
        goto at_B2F9;
    }
at_B30C:
    SOE_AT(0xB30C);
    ABSI16(r, 0x0014u, r->y) &= 0xFFF7u;
    ABSI16(r, 0x00ACu, r->y) = r->d;
    r->a = r->d;
    r->x = 0x0050u;
    soe_nz16(r, r->x);
    soe_carry(r, false);
    soe_call_rtl(0x91B9A7u, r);   /* status_effect_cure_and_remove */
    return;
at_B302:
    SOE_AT(0xB302);
    ABSI16(r, 0x00ACu, r->y) = 1u;
    r->a = ABS16(r, DP16(r, 0x60u));
at_B2F9:
    SOE_AT(0xB2F9);
    ABS16(r, DP16(r, 0x60u)) = (uint16_t)(r->a + 1u);
    r->a = ABSI16(r, 0x00ACu, r->y);
    soe_nz16(r, r->a);
    if (r->a == 0) {
        goto at_B322;
    }
    SOE_AT(0xB301);
    return;
at_B322:
    SOE_AT(0xB322);
    ABS16(r, DP16(r, 0x62u)) = 1u;
    saved_y_4 = r->y;
    SOE_PUSH(0xB328, saved_y_4);
    r->a = 1u;
    r->x = r->y;
    soe_nz16(r, r->x);
    soe_call_rtl(0x8F9144u, r);   /* hud_render_entity_hp_string */
    r->y = saved_y_4;
    soe_nz16(r, r->y);
    return;
at_B212:
    SOE_AT(0xB212);
    r->a = ABS16(r, DP16(r, 0x60u));
    if (r->a == 0) {
        goto at_B251;
    }
    SOE_AT(0xB216);
    soe_cmp16(r, r->a, 0x0A8Cu);
    if (r->a < 0x0A8Cu) {
        goto at_B274;
    }
at_B21B:
    SOE_AT(0xB21B);
    ABSI16(r, 0x00A4u, r->y) -= ABS16(r, DP16(r, 0x62u));
    soe_carry(r, true);
    r->a = soe_sbc16(r, ABSI16(r, 0x00A6u, r->y), ABS16(r, DP16(r, 0x62u)));
    ABSI16(r, 0x00A6u, r->y) = r->a;
    r->x = 0x0048u;
    soe_nz16(r, r->x);
    soe_carry(r, false);
    soe_call_rtl(0x91B9A7u, r);   /* status_effect_cure_and_remove */
    soe_call_rtl(0x8F8398u, r);   /* character_defense_and_buff_rebuild */
    soe_call_rtl(0x8F857Du, r);   /* companion_stats_scaling_and_form_rebuild */
    r->a = ABS16(r, AUDIO_MUTING_FLAG_ADDR);
    soe_nz16(r, r->a);
    if (r->a != 0) {
        goto at_B250;
    }
    SOE_AT(0xB242);
    DP16(r, 0x22u) = 0xB278u;
    DP16(r, 0x24u) = 0x0091u;
    r->a = 0x0091u;
    soe_nz16(r, r->a);
    cutscene_script_enqueue_bind(soe_pass(r));
at_B250:
    SOE_AT(0xB250);
    return;
at_B251:
    SOE_AT(0xB251);
    r->x = DP16(r, 0x6Cu);
    SOE_LOAD(0xB251, r->x);
    ABS16(r, DP16(r, 0x62u)) = ABSI16(r, 0x002Au, r->x);
    ABSI16(r, 0x00A4u, r->y) += ABS16(r, DP16(r, 0x62u));
    soe_carry(r, false);
    r->a = soe_adc16(r, ABSI16(r, 0x00A6u, r->y), ABS16(r, DP16(r, 0x62u)));
    ABSI16(r, 0x00A6u, r->y) = r->a;
    r->a = ABS16(r, DP16(r, 0x60u));
    soe_nz16(r, r->a);
    soe_call_rtl(0x8F8398u, r);   /* character_defense_and_buff_rebuild */
    soe_call_rtl(0x8F857Du, r);   /* companion_stats_scaling_and_form_rebuild */
at_B274:
    SOE_AT(0xB274);
    r->a++;
    ABS16(r, DP16(r, 0x60u)) = r->a;
    soe_nz16(r, r->a);
    return;
at_B167:
    SOE_AT(0xB167);
    r->a = ABS16(r, DP16(r, 0x60u));
    if (r->a == 0) {
        goto at_B1B1;
    }
    SOE_AT(0xB16B);
    soe_cmp16(r, r->a, 0x0E10u);
    if (r->a < 0x0E10u) {
        goto at_B170;
    }
at_B1C8:
    SOE_AT(0xB1C8);
    r->x = 0x0040u;
    soe_nz16(r, r->x);
    soe_carry(r, false);
    soe_call_rtl(0x91B9A7u, r);   /* status_effect_cure_and_remove */
    r->a = ABS16(r, AUDIO_MUTING_FLAG_ADDR);
    soe_nz16(r, r->a);
    if (r->a != 0) {
        goto at_B1E3;
    }
    SOE_AT(0xB1D5);
    DP16(r, 0x22u) = 0xB1FCu;
    DP16(r, 0x24u) = 0x0091u;
    r->a = 0x0091u;
    soe_nz16(r, r->a);
    cutscene_script_enqueue_bind(soe_pass(r));
at_B1E3:
    SOE_AT(0xB1E3);
    return;
at_B1B1:
    SOE_AT(0xB1B1);
    r->a = ABS16(r, AUDIO_MUTING_FLAG_ADDR);
    soe_nz16(r, r->a);
    if (r->a != 0) {
        goto at_B1C6;
    }
    SOE_AT(0xB1B6);
    DP16(r, 0x22u) = 0xB1E4u;
    DP16(r, 0x24u) = 0x0091u;
    saved_y_3 = r->y;
    SOE_PUSH(0xB1C0, saved_y_3);
    r->a = 0x0091u;
    soe_nz16(r, r->a);
    cutscene_script_enqueue_bind(soe_pass(r));
    r->y = saved_y_3;
    soe_nz16(r, r->y);
at_B1C6:
    SOE_AT(0xB1C6);
at_B190:
    SOE_AT_LOOP(0xB190, r);
    r->a = RAM16(FORMULA_COMBAT_POWER_ARRAY_ADDR + 0x0036u);
    DP16(r, 0x16u) = r->a;
    DP16(r, 0x18u) = (uint16_t)(r->a << 2);
    DP16(r, 0x18u) = (uint16_t)((DP16(r, 0x16u) << 1) + DP16(r, 0x18u));
    soe_carry(r, true);
    r->a = soe_sbc16(r, 0x003Cu, DP16(r, 0x18u));
    ABS16(r, DP16(r, 0x62u)) = r->a;
    r->a = ABS16(r, DP16(r, 0x60u));
    r->x = 0x0036u;
at_B170:
    SOE_AT(0xB170);
    ABS16(r, DP16(r, 0x60u)) = (uint16_t)(r->a + 1u);
    r->a = ABS16(r, DP16(r, 0x62u));
    if (r->a == 0) {
        goto at_B17B;
    }
    SOE_AT(0xB177);
    r->a--;
    ABS16(r, DP16(r, 0x62u)) = r->a;
    soe_nz16(r, r->a);
    return;
at_B17B:
    SOE_AT(0xB17B);
    r->x = ABSI16(r, 0x0060u, r->y);
    SOE_LOAD(0xB17E, r->x);
    r->a = ABSI16(r, 0x002Au, r->y);
    soe_cmp16(r, r->a, LONG16(0x8E000Fu + r->x));
    if (r->a == LONG16(0x8E000Fu + r->x)) {
        goto at_B190;
    }
    SOE_AT(0xB187);
    r->a++;
    ABSI16(r, 0x002Au, r->y) = r->a;
    r->x = r->y;
    soe_nz16(r, r->x);
    soe_call_rtl(0x8F9144u, r);   /* hud_render_entity_hp_string */
    goto at_B190;
at_B33C:
    SOE_AT(0xB33C);
    r->a = ABS16(r, DP16(r, 0x60u));
    if (r->a == 0) {
        goto at_B349;
    }
    SOE_AT(0xB340);
    soe_cmp16(r, r->a, 0x0E10u);
    if (r->a < 0x0E10u) {
        goto at_B345;
    }
at_B356:
    SOE_AT(0xB356);
    ABSI16(r, 0x0012u, r->y) &= 0xDFFFu;
    r->a = ABS16(r, AUDIO_MUTING_FLAG_ADDR);
    if (r->a != 0) {
        goto at_B374;
    }
    SOE_AT(0xB364);
    DP16(r, 0x22u) = 0xB37Du;
    DP16(r, 0x24u) = 0x0091u;
    saved_y_5 = r->y;
    SOE_PUSH(0xB36E, saved_y_5);
    r->a = 0x0091u;
    soe_nz16(r, r->a);
    cutscene_script_enqueue_bind(soe_pass(r));
    r->y = saved_y_5;
at_B374:
    SOE_AT(0xB374);
    r->x = 0x0038u;
    soe_nz16(r, r->x);
    soe_carry(r, false);
    soe_call_rtl(0x91B9A7u, r);   /* status_effect_cure_and_remove */
    return;
at_B349:
    SOE_AT(0xB349);
    ABSI16(r, 0x0012u, r->y) |= 0x2000u;
    r->a = ABS16(r, DP16(r, 0x60u));
at_B345:
    SOE_AT(0xB345);
    r->a++;
    ABS16(r, DP16(r, 0x60u)) = r->a;
    soe_nz16(r, r->a);
    return;
at_B02A:
    SOE_AT(0xB02A);
    if (ABS16(r, DP16(r, 0x62u)) != 0) {
        goto at_B051;
    }
    SOE_AT(0xB02E);
    r->a = ABS16(r, DP16(r, 0x60u));
    if (r->a != 0) {
        goto at_B048;
    }
    SOE_AT(0xB032);
    ABS16(r, DP16(r, 0x60u)) = (uint16_t)(r->a + 1u);
    ABSI16(r, 0x0012u, r->y) &= 0xFF7Fu;
    r->a = ABSI16(r, 0x0014u, r->y) | 2u;
    ABSI16(r, 0x0014u, r->y) = r->a;
    soe_nz16(r, r->a);
    return;
at_B048:
    SOE_AT(0xB048);
    r->a = ABSI16(r, 0x0012u, r->y);
    r->p = (uint8_t)((r->p & ~SOE_N) | ((int16_t)r->a < 0 ? SOE_N : 0));
    soe_bit_imm(r, r->a, 0x0080u);
    if ((r->a & 0x0080u) != 0) {
        goto at_B051;
    }
    SOE_AT(0xB050);
    return;
at_B051:
    SOE_AT(0xB051);
    r->a = ABS16(r, DP16(r, 0x62u));
    soe_cmp16(r, r->a, 0x003Cu);
    if (r->a >= 0x003Cu) {
        goto at_B05D;
    }
    SOE_AT(0xB058);
    r->a++;
    ABS16(r, DP16(r, 0x62u)) = r->a;
    soe_nz16(r, r->a);
    soe_carry(r, false);
    return;
at_B05D:
    SOE_AT(0xB05D);
    DP16(r, 0x22u) = 0xB088u;
    DP16(r, 0x24u) = 0x0091u;
    saved_y_2 = r->y;
    SOE_PUSH(0xB067, saved_y_2);
    r->a = 0x0091u;
    soe_nz16(r, r->a);
    cutscene_script_enqueue_bind(soe_pass(r));
    r->y = saved_y_2;
at_B06D:
    SOE_AT(0xB06D);
    ABSI16(r, 0x0012u, r->y) &= 0xFF7Fu;
    r->a = ABSI16(r, 0x0014u, r->y) & 0xFFFDu;
    ABSI16(r, 0x0014u, r->y) = r->a;
    r->x = 0x0028u;
    soe_nz16(r, r->x);
    soe_carry(r, false);
    soe_call_rtl(0x91B9A7u, r);   /* status_effect_cure_and_remove */
    return;
at_AED1:
    SOE_AT(0xAED1);
    r->a = ABS16(r, DP16(r, 0x60u));
    soe_cmp16(r, r->a, 0x0E10u);
    if (r->a >= 0x0E10u) {
        goto at_AEF5;
    }
    SOE_AT(0xAED8);
    ABS16(r, DP16(r, 0x60u)) = (uint16_t)(r->a + 1u);
    r->x = ABSI16(r, 0x0060u, r->y);
    SOE_LOAD(0xAEDB, r->x);
    DP16(r, 0x16u) = LONG16(0x8E002Cu + r->x);
    soe_carry(r, false);
    r->a = soe_adc16(r, ABSI16(r, 0x002Eu, r->y), 0x003Cu);
    soe_cmp16(r, r->a, DP16(r, 0x16u));
    if (r->a < DP16(r, 0x16u)) {
        goto at_AEF1;
    }
    SOE_AT(0xAEEF);
    r->a = DP16(r, 0x16u);
    soe_nz16(r, r->a);
at_AEF1:
    SOE_AT(0xAEF1);
    ABSI16(r, 0x002Eu, r->y) = r->a;
    return;
at_AEF5:
    SOE_AT(0xAEF5);
    ABS16(r, DP16(r, 0x60u)) = r->d;
    r->a = ABS16(r, AUDIO_MUTING_FLAG_ADDR);
    if (r->a != 0) {
        goto at_AF0D;
    }
    SOE_AT(0xAEFD);
    saved_y = r->y;
    SOE_PUSH(0xAEFD, saved_y);
    DP16(r, 0x22u) = 0xAF16u;
    DP16(r, 0x24u) = 0x0091u;
    r->a = 0x0091u;
    soe_nz16(r, r->a);
    cutscene_script_enqueue_bind(soe_pass(r));
    r->y = saved_y;
at_AF0D:
    SOE_AT(0xAF0D);
    r->x = 0x0020u;
    soe_nz16(r, r->x);
    soe_carry(r, false);
    soe_call_rtl(0x91B9A7u, r);   /* status_effect_cure_and_remove */
    return;
at_B0FE:
    SOE_AT(0xB0FE);
    r->a = ABS16(r, DP16(r, 0x60u));
    if (r->a == 0) {
        goto at_B134;
    }
    SOE_AT(0xB102);
    soe_cmp16(r, r->a, 0x0E10u);
    if (r->a < 0x0E10u) {
        goto at_B14F;
    }
at_B107:
    SOE_AT(0xB107);
    if (ABS16(r, AUDIO_MUTING_FLAG_ADDR) != 0) {
        goto at_B11A;
    }
    SOE_AT(0xB10C);
    DP16(r, 0x22u) = 0xB153u;
    DP16(r, 0x24u) = 0x0091u;
    r->a = 0x0091u;
    soe_nz16(r, r->a);
    cutscene_script_enqueue_bind(soe_pass(r));
at_B11A:
    SOE_AT(0xB11A);
    soe_carry(r, true);
    r->a = soe_sbc16(r, ABSI16(r, 0x00A2u, r->y), ABS16(r, DP16(r, 0x62u)));
    ABSI16(r, 0x00A2u, r->y) = r->a;
    r->x = 0x0018u;
    soe_nz16(r, r->x);
    soe_carry(r, false);
    soe_call_rtl(0x91B9A7u, r);   /* status_effect_cure_and_remove */
    soe_call_rtl(0x8F8398u, r);   /* character_defense_and_buff_rebuild */
    soe_call_rtl(0x8F857Du, r);   /* companion_stats_scaling_and_form_rebuild */
    return;
at_B14F:
    SOE_AT(0xB14F);
    r->a++;
    ABS16(r, DP16(r, 0x60u)) = r->a;
    soe_nz16(r, r->a);
    return;
at_B134:
    SOE_AT(0xB134);
    r->x = r->y;
    r->y = DP16(r, 0x6Cu);
    soe_nz16(r, r->y);
    soe_call_rts(0x91B137u, r);   /* defend_status_buff_boost_stats */
    return;
at_B28B:
    SOE_AT(0xB28B);
    r->a = ABS16(r, DP16(r, 0x60u));
    if (r->a == 0) {
        goto at_B2BD;
    }
    SOE_AT(0xB28F);
    soe_cmp16(r, r->a, 0x0708u);
    if (r->a >= 0x0708u) {
        goto at_B298;
    }
    SOE_AT(0xB294);
    r->a++;
    ABS16(r, DP16(r, 0x60u)) = r->a;
    soe_nz16(r, r->a);
    return;
at_B298:
    SOE_AT(0xB298);
    r->a = ABSI16(r, 0x0014u, r->y) & 0xFFFEu;
    ABSI16(r, 0x0014u, r->y) = r->a;
    r->x = 8u;
    soe_nz16(r, r->x);
    soe_carry(r, false);
    soe_call_rtl(0x91B9A7u, r);   /* status_effect_cure_and_remove */
    r->a = ABS16(r, AUDIO_MUTING_FLAG_ADDR);
    soe_nz16(r, r->a);
    if (r->a != 0) {
        goto at_B2BC;
    }
    SOE_AT(0xB2AE);
    DP16(r, 0x22u) = 0xB2D3u;
    DP16(r, 0x24u) = 0x0091u;
    r->a = 0x0091u;
    soe_nz16(r, r->a);
    cutscene_script_enqueue_bind(soe_pass(r));
at_B2BC:
    SOE_AT(0xB2BC);
    return;
at_B2BD:
    SOE_AT(0xB2BD);
    ABS16(r, DP16(r, 0x60u)) = (uint16_t)(r->a + 1u);
    ABSI16(r, 0x0012u, r->y) &= 0xFF7Fu;
    r->a = ABSI16(r, 0x0014u, r->y) | 1u;
    ABSI16(r, 0x0014u, r->y) = r->a;
    soe_nz16(r, r->a);
    return;
at_AF68:
    SOE_AT(0xAF68);
    r->a = ABS16(r, DP16(r, 0x60u));
    if (r->a == 0) {
        goto at_AFA0;
    }
    SOE_AT(0xAF6C);
    soe_cmp16(r, r->a, 0x1518u);
    if (r->a < 0x1518u) {
        goto at_AFB9;
    }
at_AF71:
    SOE_AT(0xAF71);
    if (ABS16(r, AUDIO_MUTING_FLAG_ADDR) != 0) {
        goto at_AF84;
    }
    SOE_AT(0xAF76);
    DP16(r, 0x22u) = 0xAFBDu;
    DP16(r, 0x24u) = 0x0091u;
    r->a = 0x0091u;
    soe_nz16(r, r->a);
    cutscene_script_enqueue_bind(soe_pass(r));
at_AF84:
    SOE_AT(0xAF84);
    r->x = ABS16(r, ENTITY_PTR_BOY_ADDR);
    SOE_LOAD(0xAF84, r->x);
    soe_carry(r, true);
    r->a = soe_sbc16(r, ABSI16(r, 0x00A0u, r->x), ABS16(r, DP16(r, 0x62u)));
    ABSI16(r, 0x00A0u, r->x) = r->a;
    r->x = 0u;
    r->y = ABS16(r, ENTITY_PTR_BOY_ADDR);
    soe_nz16(r, r->y);
    soe_carry(r, false);
    soe_call_rtl(0x91B9A7u, r);   /* status_effect_cure_and_remove */
    soe_call_rtl(0x8F8398u, r);   /* character_defense_and_buff_rebuild */
    return;
at_AFA0:
    SOE_AT(0xAFA0);
    r->y = DP16(r, 0x6Cu);
    ABS16(r, DP16(r, 0x62u)) = ABSI16(r, 0x002Au, r->y);
    r->x = ABS16(r, ENTITY_PTR_BOY_ADDR);
    SOE_LOAD(0xAFA7, r->x);
    soe_carry(r, false);
    r->a = soe_adc16(r, ABSI16(r, 0x00A0u, r->x), ABS16(r, DP16(r, 0x62u)));
    ABSI16(r, 0x00A0u, r->x) = r->a;
    soe_call_rtl(0x8F8398u, r);   /* character_defense_and_buff_rebuild */
    r->a = ABS16(r, DP16(r, 0x60u));
at_AFB9:
    SOE_AT(0xAFB9);
    r->a++;
    ABS16(r, DP16(r, 0x60u)) = r->a;
    soe_nz16(r, r->a);
}
