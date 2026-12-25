/*
 * $90:DCC0 projectile_spawn_from_script_opcode_ce, RTL, 16-bit A, 16-bit X and Y.
 * Projectile spawner and trajectory binding for script opcode $CE.
 *
 * Spawns and configures a script-initiated projectile for opcode $CE. Allocates an active projectile entity record,
 * initializes position and velocity components, and links collision hit callbacks.
 *
 * Drafted from the asm by tools/c-to-rom/draft.mts; the description is the knowledge entry's (confirmed).
 */
#include "soe.h"
#include "soe_ram.h"

void sub_90DD26_bind(soe_regs r);   /* $90:DD26 */

SOE_WRAM_DB(projectile_spawn_from_script_opcode_ce)

SOE_ENTRY_DB(projectile_spawn_from_script_opcode_ce, 0x90DC35, 0x90DFA9, 0x9080D2, 0x90DE7B, 0x8FB5F2, 0x90DD26)

SOE_BIND(projectile_spawn_from_script_opcode_ce, 0x90DCC0, RTL)
{
    uint16_t saved_a_2;
    uint16_t before;
    uint16_t saved_y;
    uint16_t saved_a;
    uint16_t before_2;
    uint16_t before_3;
    uint16_t before_4;
    uint16_t before_5;
    bool kept;
    bool kept_2;

    SOE_AT(0xDCC0);
    soe_call_rts(0x90DC35u, r);   /* projectile_entity_slot_allocate_and_init */
    ABSI16(r, 0x0020u, r->y) = DP16(r, 0x02u);
    ABSI16(r, 0x0022u, r->y) = DP16(r, 0x04u);
    ABSI16(r, 0x0024u, r->y) = DP16(r, 0x08u);
    r->a = ABS16(r, NEXT_PROJECTILE_DAMAGE_ADDR);
    if (r->a == 0) {
        goto at_DCDD;
    }
    SOE_AT(0xDCD7);
    ABSI16(r, 0x0028u, r->y) = r->a;
    ABS16(r, NEXT_PROJECTILE_DAMAGE_ADDR) = 0u;
at_DCDD:
    SOE_AT(0xDCDD);
    r->x = DP16(r, 0x06u);
    SOE_LOAD(0xDCDD, r->x);
    r->a = LONG16(0x90000Au + r->x);
    r->x = r->a;
    SOE_LOAD(0xDCE3, r->x);
    soe_nz16(r, r->x);
    switch (r->x) {
    case 2u: goto at_DD58;
    case 4u: goto at_DD61;
    case 6u: goto at_DEF7;
    case 8u: goto at_DD2D;
    case 0x000Au: goto at_DCE7;
    case 0x000Cu: goto at_DD26;
    case 0x000Eu: goto at_DE9C;
    case 0x0010u: goto at_DF44;
    case 0x0012u: goto at_DE88;
    case 0x0014u: goto at_DFA9;
    case 0x0016u: goto at_DDCA;
    case 0x0018u: goto at_DE11;
    case 0x001Au: goto at_DE80;
    default: break;
    }
    soe_call_rtl(0x900000u | LONG16(0x900000u | (0xD967u + r->x)), r);   /* a jump: the handler returns for this routine */
    return;
at_DE80:
    SOE_AT(0xDE80);
    r->x = DP16(r, 0x4Cu);
    SOE_LOAD(0xDE80, r->x);
    r->a = ABSI16(r, 0x0018u, r->x);
    saved_a_2 = r->a;
    SOE_PUSH(0xDE85, saved_a_2);
    goto at_DE8B;
at_DE11:
    SOE_AT(0xDE11);
    r->x = DP16(r, 0x06u);
    SOE_LOAD(0xDE11, r->x);
    ABSI16(r, 0x0024u, r->y) = LONG16(0x900012u + r->x);
    DP16(r, 0x06u) = LONG16(0x90000Eu + r->x);
    r->x = ABS16(r, CAMERA_TARGET_ACTOR_PTR_ADDR);
    SOE_LOAD(0xDE20, r->x);
    DP16(r, 0x02u) = (uint16_t)(ABSI16(r, 0x001Au, r->x) - ABSI16(r, 0x0014u, r->y));
    soe_carry(r, true);
    r->a = soe_sbc16(r, ABSI16(r, 0x001Cu, r->x), ABSI16(r, 0x0016u, r->y));
    DP16(r, 0x04u) = r->a;
    ABSI16(r, 0x0014u, r->y) = (uint16_t)(ABSI16(r, 0x0014u, r->y) << 4);
    r->a = (uint16_t)(ABSI16(r, 0x0016u, r->y) << 3);
    before = r->a;
    r->a = (uint16_t)(before << 1);
    ABSI16(r, 0x0016u, r->y) = r->a;
    saved_y = r->y;
    SOE_PUSH(0xDE49, saved_y);
    soe_nz16(r, r->a);
    soe_carry(r, (before & 0x8000u) != 0);
    soe_call_rtl(0x80AEACu, r);   /* math_vector_2d_angle_and_distance_calc */
    soe_call_rtl(0x80B01Du, r);   /* math_fixed_point_sin_cos_multiply */
    ABSI16(r, 0x0020u, saved_y) = DP16(r, 0x02u);
    r->a = DP16(r, 0x04u);
    ABSI16(r, 0x0022u, saved_y) = r->a;
    r->y = saved_y;
    soe_nz16(r, r->a);
    soe_own_return(r);
    return;
at_DDCA:
    SOE_AT(0xDDCA);
    r->x = DP16(r, 0x06u);
    SOE_LOAD(0xDDCA, r->x);
    ABSI16(r, 0x0024u, r->y) = LONG16(0x900012u + r->x);
    saved_a = LONG16(0x90000Eu + r->x);
    SOE_PUSH(0xDDD7, saved_a);
    r->x = ABS16(r, CAMERA_TARGET_ACTOR_PTR_ADDR);
    SOE_LOAD(0xDDD8, r->x);
    DP16(r, 0x02u) = (uint16_t)(ABSI16(r, 0x001Au, r->x) - ABSI16(r, 0x0014u, r->y));
    soe_carry(r, true);
    r->a = soe_sbc16(r, ABSI16(r, 0x001Cu, r->x), ABSI16(r, 0x0016u, r->y));
    DP16(r, 0x04u) = r->a;
    ABSI16(r, 0x0014u, r->y) = (uint16_t)(ABSI16(r, 0x0014u, r->y) << 4);
    r->a = (uint16_t)(ABSI16(r, 0x0016u, r->y) << 3);
    before_2 = r->a;
    ABSI16(r, 0x0016u, r->y) = (uint16_t)(before_2 << 1);
    r->a = saved_a;
    soe_nz16(r, r->a);
    soe_carry(r, (before_2 & 0x8000u) != 0);
    soe_call_rtl(0x90DFDFu, r);   /* math_vector_scale_and_hardware_division */
    ABSI16(r, 0x0020u, r->y) = DP16(r, 0x02u);
    r->a = DP16(r, 0x04u);
    ABSI16(r, 0x0022u, r->y) = r->a;
    soe_nz16(r, r->a);
    soe_own_return(r);
    return;
at_DFA9:
    SOE_AT(0xDFA9);
    soe_call_rts(0x90DFA9u, r);   /* projectile_motion_and_trail_render_tick */
    return;
at_DE88:
    SOE_AT(0xDE88);
    saved_a_2 = 0x0040u;
at_DE8B:
    SOE_AT(0xDE8B);
    ABSI16(r, 0x001Eu, r->y)--;
    r->x = r->y;
    soe_nz16(r, ABSI16(r, 0x001Eu, r->y));
    if ((int16_t)ABSI16(r, 0x001Eu, r->y) < 0) {
        goto at_DEF3;
    }
    SOE_AT(0xDE91);
    soe_call_rtl(0x9080D2u, r);   /* entity_anim_frame_advance_step */
    DP16(r, 0x4Au) = ABSI16(r, 0x0018u, r->y);
    goto at_DEB5;
at_DF44:
    SOE_AT(0xDF44);
    ABSI16(r, 0x001Eu, r->y)--;
    r->x = r->y;
    soe_nz16(r, ABSI16(r, 0x001Eu, r->y));
    if ((int16_t)ABSI16(r, 0x001Eu, r->y) >= 0) {
        goto at_DF4D;
    }
    SOE_AT(0xDF4A);
    soe_call_rts(0x90DE7Bu, r);   /* sub_90DE7B */
    return;
at_DF4D:
    SOE_AT(0xDF4D);
    soe_call_rtl(0x9080D2u, r);   /* entity_anim_frame_advance_step */
    r->a = (ABSI16(r, 0x001Au, r->y) + 2u) & 0x01FEu;
    ABSI16(r, 0x001Au, r->y) = r->a;
    r->x = r->a;
    SOE_LOAD(0xDF5C, r->x);
    r->a = (uint16_t)((ROM16(0x808923u + r->x) << 3) + ABSI16(r, 0x0020u, r->y));
    ABSI16(r, 0x0014u, r->y) = r->a;
    DP16(r, 0x46u) = r->a >> 4;
    soe_carry(r, false);
    r->a = soe_adc16(r, (uint16_t)(ROM16(0x8088A3u + r->x) << 2), ABSI16(r, 0x0022u, r->y));
    ABSI16(r, 0x0016u, r->y) = r->a;
    DP16(r, 0x48u) = r->a >> 4;
    DP16(r, 0x4Au) = ABSI16(r, 0x0018u, r->y);
    DP16(r, 0x3Eu) = 0x0010u;
    DP16(r, 0x40u) = 0x0010u;
    DP16(r, 0x44u) = 0x0040u;
    ABS16(r, RAW_STRIKE_POWER_ADDR) = ABSI16(r, 0x0028u, r->y);
    kept = ((r->a >> 3) & 1u) != 0;
    r->a = ABSI16(r, 0x002Au, r->y);
    ABS16(r, ATTACK_SOURCE_ENTITY_ADDR) = r->a;
    ABS16(r, ATTACK_TARGET_ENTITY_ADDR) = r->y;
    soe_nz16(r, r->a);
    soe_carry(r, kept);
    soe_call_rtl(0x8FB5F2u, r);   /* strike_projectile_hit_test_melee_enters_at */
    soe_own_return(r);
    return;
at_DE9C:
    SOE_AT(0xDE9C);
    saved_a_2 = 0x0040u;
    soe_call_rtl(0x9080D2u, r);   /* entity_anim_frame_advance_step */
    r->a = (uint16_t)(ABSI16(r, 0x0024u, r->y) - 1u);
    ABSI16(r, 0x0024u, r->y) = r->a;
    soe_carry(r, false);
    r->a = soe_adc16(r, r->a, ABSI16(r, 0x0018u, r->y));
    if (r->p & SOE_N) {
        goto at_DEF3;
    }
    SOE_AT(0xDEB0);
    ABSI16(r, 0x0018u, r->y) = r->a;
    DP16(r, 0x4Au) = r->a;
at_DEB5:
    SOE_AT(0xDEB5);
    r->a = (uint16_t)(ABSI16(r, 0x0020u, r->y) + ABSI16(r, 0x0014u, r->y));
    ABSI16(r, 0x0014u, r->y) = r->a;
    DP16(r, 0x46u) = r->a >> 4;
    soe_carry(r, false);
    r->a = soe_adc16(r, ABSI16(r, 0x0022u, r->y), ABSI16(r, 0x0016u, r->y));
    ABSI16(r, 0x0016u, r->y) = r->a;
    DP16(r, 0x48u) = r->a >> 4;
    DP16(r, 0x3Eu) = 0x0010u;
    DP16(r, 0x40u) = 0x0010u;
    DP16(r, 0x44u) = saved_a_2;
    ABS16(r, RAW_STRIKE_POWER_ADDR) = ABSI16(r, 0x0028u, r->y);
    kept_2 = ((r->a >> 3) & 1u) != 0;
    r->a = ABSI16(r, 0x002Au, r->y);
    ABS16(r, ATTACK_SOURCE_ENTITY_ADDR) = r->a;
    ABS16(r, ATTACK_TARGET_ENTITY_ADDR) = r->y;
    soe_nz16(r, r->a);
    soe_carry(r, kept_2);
    soe_call_rtl(0x8FB5F2u, r);   /* strike_projectile_hit_test_melee_enters_at */
    soe_own_return(r);
    return;
at_DEF3:
    SOE_AT(0xDEF3);
    r->a = saved_a_2;
    soe_nz16(r, r->a);
    soe_call_rts(0x90DE7Bu, r);   /* sub_90DE7B */
    return;
at_DD26:
    SOE_AT(0xDD26);
    sub_90DD26_bind(soe_pass(r));
    return;
at_DCE7:
    SOE_AT(0xDCE7);
    ABSI16(r, 0x0026u, r->y) = 0x000Eu;
    DP16(r, 0x02u) = (uint16_t)(ABSI16(r, 0x0020u, r->y) - ABSI16(r, 0x0014u, r->y));
    soe_carry(r, true);
    r->a = soe_sbc16(r, ABSI16(r, 0x0022u, r->y), ABSI16(r, 0x0016u, r->y));
    DP16(r, 0x04u) = r->a;
    r->a = ABSI16(r, 0x0024u, r->y);
    before_3 = r->a;
    r->a = (uint16_t)(before_3 << 1);
    soe_nz16(r, r->a);
    soe_carry(r, (before_3 & 0x8000u) != 0);
    soe_call_rtl(0x90DFDFu, r);   /* math_vector_scale_and_hardware_division */
    ABSI16(r, 0x0014u, r->y) = (uint16_t)(ABSI16(r, 0x0014u, r->y) << 4);
    r->a = (uint16_t)(ABSI16(r, 0x0016u, r->y) << 3);
    before_4 = r->a;
    ABSI16(r, 0x0016u, r->y) = (uint16_t)(before_4 << 1);
    ABSI16(r, 0x0020u, r->y) = DP16(r, 0x02u);
    r->a = DP16(r, 0x04u);
    ABSI16(r, 0x0022u, r->y) = r->a;
    soe_nz16(r, r->a);
    soe_carry(r, (before_4 & 0x8000u) != 0);
    return;
at_DD2D:
    SOE_AT(0xDD2D);
    ABS16(r, RAW_STRIKE_POWER_ADDR) = ABSI16(r, 0x0028u, r->y);
    ABS16(r, ATTACK_SOURCE_ENTITY_ADDR) = ABSI16(r, 0x002Au, r->y);
    ABS16(r, ATTACK_TARGET_ENTITY_ADDR) = r->y;
    DP16(r, 0x3Eu) = DP16(r, 0x02u);
    DP16(r, 0x40u) = DP16(r, 0x04u);
    DP16(r, 0x44u) = 0x0040u;
    r->a = 0x0040u;
    soe_nz16(r, r->a);
    soe_call_rtl(0x8FB5F2u, r);   /* strike_projectile_hit_test_melee_enters_at */
    r->y = ABS16(r, ATTACK_TARGET_ENTITY_ADDR);
    ABSI16(r, 0x0010u, r->y) = r->d;
    ABS16(r, PROJECTILE_SLOT_CURSOR_ADDR) = r->y;
    r->a = r->d;
    soe_nz16(r, r->a);
    return;
at_DEF7:
    SOE_AT(0xDEF7);
    ABSI16(r, 0x0014u, r->y) = (uint16_t)(ABSI16(r, 0x0014u, r->y) << 4);
    ABSI16(r, 0x0016u, r->y) = (uint16_t)(ABSI16(r, 0x0016u, r->y) << 4);
    ABSI16(r, 0x001Eu, r->y) = 0x0100u;
    r->a = (uint16_t)((ABSI16(r, 0x001Au, r->y) ^ 8u) << 5);
    ABSI16(r, 0x001Au, r->y) = r->a;
    r->x = r->a;
    SOE_LOAD(0xDF1F, r->x);
    ABSI16(r, 0x0020u, r->y) = (uint16_t)((((ROM16(0x808923u + r->x) - 1u) ^ 0xFFFFu) << 3) + ABSI16(r, 0x0014u, r->y));
    soe_carry(r, false);
    r->a = soe_adc16(r, (uint16_t)(((ROM16(0x8088A3u + r->x) - 1u) ^ 0xFFFFu) << 2), ABSI16(r, 0x0016u, r->y));
    ABSI16(r, 0x0022u, r->y) = r->a;
    soe_own_return(r);
    return;
at_DD58:
    SOE_AT(0xDD58);
    ABSI16(r, 0x0028u, r->y) = ABS16(r, BOY_STATS_ADDR + 0x19u);
at_DD61:
    SOE_AT(0xDD61);
    ABSI16(r, 0x0014u, r->y) = (uint16_t)(ABSI16(r, 0x0014u, r->y) << 4);
    r->a = (uint16_t)(ABSI16(r, 0x0016u, r->y) << 3);
    before_5 = r->a;
    ABSI16(r, 0x0016u, r->y) = (uint16_t)(before_5 << 1);
    r->x = DP16(r, 0x06u);
    SOE_LOAD(0xDD75, r->x);
    ABSI16(r, 0x0024u, r->y) = LONG16(0x900012u + r->x);
    r->a = LONG16(0x90000Eu + r->x);
    r->x = ABSI16(r, 0x001Au, r->y);
    SOE_LOAD(0xDD82, r->x);
    soe_nz16(r, r->x);
    soe_carry(r, (before_5 & 0x8000u) != 0);
    soe_call_rts(0x900000u | LONG16(0x900000u | (0xDD88u + r->x)), r);   /* a jump: the handler returns for this routine */
}
