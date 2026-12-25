/*
 * $8F:AD51 entity_mover_step_direction_table, RTL, 16-bit A, 16-bit X and Y.
 * Move entity along 8-directional compass vector scaled by speed.
 *
 * Updates actor world coordinates by indexing the 8-directional movement vector table at `$8F:AF18`, scaling by speed
 * (`+0x36`), applying diagonal stairway drift (`$8F:ADB2`), and evaluating floor trigger gates (`$8F:B078`). Full
 * disassembly and clean C reconstruction: `docs/disassembly/entities/entity-movement.md`.
 *
 * Drafted from the asm by tools/c-to-rom/draft.mts; the description is the knowledge entry's (confirmed).
 */
#include "soe.h"
#include "soe_ram.h"

void collision_step_success_commit_bind(soe_regs r);   /* $8F:AF0E */
void sub_8FAEEA_bind(soe_regs r);   /* $8F:AEEA */

SOE_ENTRY_DB(entity_mover_step_direction_table, 0x8FAF48, 0x8FAF0E, 0x8FAEEA, 0x8FC2E4, 0x8FAD9F)

SOE_BIND(entity_mover_step_direction_table, 0x8FAD51, RTL)
{
    SOE_AT(0xAD51);
    r->y = DP16(r, 0x4Cu);
    r->a = DP16(r, 0x02u);
    soe_cmp16(r, r->a, ABSI16(r, 0x0064u, r->y));
    if (r->a < ABSI16(r, 0x0064u, r->y)) {
        goto at_AD5D;
    }
    SOE_AT(0xAD5A);
    r->a = ABSI16(r, 0x0064u, r->y);
at_AD5D:
    SOE_AT(0xAD5D);
    DP16(r, 0x02u) = r->a;
    r->x = DP16(r, 0x04u);
    SOE_LOAD(0xAD5F, r->x);
    soe_nz16(r, r->x);
    switch (r->x) {
    case 0u: goto at_AD82;
    case 2u: goto at_AD6E;
    case 4u: goto at_AD90;
    case 6u: goto at_AD68;
    case 8u: goto at_AD86;
    case 0x000Au: goto at_AD78;
    case 0x000Cu: goto at_AD8C;
    case 0x000Eu: goto at_AD64;
    case 0x0010u: case 0x0016u: case 0x0018u: case 0x001Au: case 0x001Cu: case 0x001Eu: goto at_AE46;
    case 0x0012u: goto at_ADB2;
    case 0x0014u: goto at_ADD1;
    case 0x0020u: goto at_AE16;
    case 0x0022u: goto at_AE1C;
    case 0x0024u: goto at_AE22;
    case 0x0026u: goto at_AE28;
    case 0x0028u: goto at_AE40;
    case 0x002Au: goto at_AE3A;
    case 0x002Cu: goto at_AE34;
    case 0x002Eu: goto at_AE2E;
    default: break;
    }
    soe_call_rtl(0x8F0000u | LONG16(0x8F0000u | (0xAF18u + r->x)), r);   /* a jump: the handler returns for this routine */
    return;
at_AE2E:
    SOE_AT(0xAE2E);
    DP16(r, 0x1Cu)++;
    DP16(r, 0x1Cu)++;
    goto at_AE46;
at_AE34:
    SOE_AT(0xAE34);
    DP16(r, 0x1Au)--;
    DP16(r, 0x1Cu)++;
    goto at_AE46;
at_AE3A:
    SOE_AT(0xAE3A);
    DP16(r, 0x1Au)--;
    DP16(r, 0x1Au)--;
    goto at_AE46;
at_AE40:
    SOE_AT(0xAE40);
    DP16(r, 0x1Au)--;
    DP16(r, 0x1Cu)--;
    goto at_AE46;
at_AE28:
    SOE_AT(0xAE28);
    DP16(r, 0x1Au)++;
    DP16(r, 0x1Cu)++;
    goto at_AE46;
at_AE22:
    SOE_AT(0xAE22);
    DP16(r, 0x1Au)++;
    DP16(r, 0x1Au)++;
    goto at_AE46;
at_AE1C:
    SOE_AT(0xAE1C);
    DP16(r, 0x1Au)++;
    DP16(r, 0x1Cu)--;
    goto at_AE46;
at_AE16:
    SOE_AT(0xAE16);
    DP16(r, 0x1Cu)--;
    DP16(r, 0x1Cu)--;
    goto at_AE46;
at_ADD1:
    SOE_AT(0xADD1);
    r->a = ABSI16(r, 0x001Au, r->y) ^ ABSI16(r, 0x001Cu, r->y);
    if ((r->a & 4u) == 0) {
        goto at_AE46;
    }
    SOE_AT(0xADDC);
    soe_nz16(r, DP16(r, 0x1Au));
    if ((int16_t)DP16(r, 0x1Au) < 0) {
        goto at_ADC9;
    }
    SOE_AT(0xADE0);
    if (r->p & SOE_Z) {
        goto at_AE46;
    }
    goto at_ADE2;
at_ADB2:
    SOE_AT(0xADB2);
    r->a = ABSI16(r, 0x001Au, r->y) ^ ABSI16(r, 0x001Cu, r->y);
    if ((r->a & 4u) != 0) {
        goto at_ADC0;
    }
    SOE_AT(0xADBD);
    goto at_AE46;
at_ADC0:
    SOE_AT(0xADC0);
    soe_nz16(r, DP16(r, 0x1Au));
    if ((int16_t)DP16(r, 0x1Au) < 0) {
        goto at_ADE2;
    }
    SOE_AT(0xADC4);
    if (!(r->p & SOE_Z)) {
        goto at_ADC9;
    }
    SOE_AT(0xADC6);
    goto at_AE46;
at_ADC9:
    SOE_AT(0xADC9);
    DP16(r, 0x1Cu) = 0xFFFEu;
    goto at_ADE7;
at_ADE2:
    SOE_AT(0xADE2);
    DP16(r, 0x1Cu) = 2u;
at_ADE7:
    SOE_AT(0xADE7);
    DP16(r, 0x46u) = ABSI16(r, 0x001Au, r->y);
    soe_carry(r, false);
    r->a = soe_adc16(r, ABSI16(r, 0x001Cu, r->y), DP16(r, 0x1Cu));
    DP16(r, 0x48u) = r->a;
    soe_call_rtl(0x8FAF48u, r);   /* probe_metatile_collision */
    if (!(r->p & SOE_C)) {
        goto at_ADFD;
    }
    SOE_AT(0xADFA);
    goto at_AEE7;
at_ADFD:
    SOE_AT(0xADFD);
    soe_carry(r, false);
    r->a = soe_adc16(r, ABSI16(r, 0x001Au, r->y), DP16(r, 0x1Au));
    DP16(r, 0x46u) = r->a;
    r->a = ABSI16(r, 0x001Cu, r->y);
    DP16(r, 0x48u) = r->a;
    soe_nz16(r, r->a);
    soe_call_rtl(0x8FAF48u, r);   /* probe_metatile_collision */
    if (!(r->p & SOE_C)) {
        goto at_AE13;
    }
    SOE_AT(0xAE10);
    goto at_AEE7;
at_AE13:
    SOE_AT(0xAE13);
    collision_step_success_commit_bind(soe_pass(r));
    return;
at_AD64:
    SOE_AT(0xAD64);
    r->a = (uint16_t)((r->a - 1u) ^ 0xFFFFu);
    goto at_AD68;
at_AD8C:
    SOE_AT(0xAD8C);
    r->a = (uint16_t)((r->a - 1u) ^ 0xFFFFu);
    goto at_AD90;
at_AD78:
    SOE_AT(0xAD78);
    DP16(r, 0x1Cu) = r->a;
    DP16(r, 0x1Au) = (uint16_t)((r->a - 1u) ^ 0xFFFFu);
    goto at_AD94;
at_AD68:
    SOE_AT(0xAD68);
    DP16(r, 0x1Au) = r->a;
    DP16(r, 0x1Cu) = r->a;
    goto at_AD94;
at_AD90:
    SOE_AT(0xAD90);
    DP16(r, 0x1Au) = r->a;
    DP16(r, 0x1Cu) = 0u;
    goto at_AD94;
at_AD6E:
    SOE_AT(0xAD6E);
    DP16(r, 0x1Au) = r->a;
    DP16(r, 0x1Cu) = (uint16_t)((r->a - 1u) ^ 0xFFFFu);
    goto at_AD94;
at_AD82:
    SOE_AT(0xAD82);
    r->a = (uint16_t)((r->a - 1u) ^ 0xFFFFu);
at_AD86:
    SOE_AT(0xAD86);
    DP16(r, 0x1Cu) = r->a;
    DP16(r, 0x1Au) = 0u;
at_AD94:
    SOE_AT(0xAD94);
    r->a = ABSI16(r, 0x0012u, r->y);
    r->p = (uint8_t)((r->p & ~SOE_N) | ((int16_t)r->a < 0 ? SOE_N : 0));
    soe_bit_imm(r, r->a, 4u);
    if ((r->a & 4u) == 0) {
        goto at_AD9F;
    }
    SOE_AT(0xAD9C);
at_AE46:
    SOE_AT(0xAE46);
    if ((DP16(r, 0x1Au) | DP16(r, 0x1Cu)) != 0) {
        goto at_AE53;
    }
    SOE_AT(0xAE4C);
    r->a = DP16(r, 0x02u);
    soe_nz16(r, r->a);
    if (r->a == 0) {
        goto at_AE53;
    }
    SOE_AT(0xAE50);
    collision_step_success_commit_bind(soe_pass(r));
    return;
at_AE53:
    SOE_AT(0xAE53);
    DP16(r, 0x46u) = (uint16_t)(ABSI16(r, 0x001Au, r->y) + DP16(r, 0x1Au));
    soe_carry(r, false);
    r->a = soe_adc16(r, ABSI16(r, 0x001Cu, r->y), DP16(r, 0x1Cu));
    DP16(r, 0x48u) = r->a;
    soe_call_rtl(0x8FAF48u, r);   /* probe_metatile_collision */
    if (r->p & SOE_C) {
        goto at_AEE7;
    }
    SOE_AT(0xAE69);
    r->a = ABSI16(r, 0x0016u, r->y);
    r->p = (uint8_t)((r->p & ~SOE_N) | ((int16_t)r->a < 0 ? SOE_N : 0));
    soe_bit_imm(r, r->a, 1u);
    if ((r->a & 1u) == 0) {
        goto at_AE74;
    }
    SOE_AT(0xAE71);
    collision_step_success_commit_bind(soe_pass(r));
    return;
at_AE74:
    SOE_AT(0xAE74);
    r->a = ABSI16(r, 0x0012u, r->y);
    r->p = (uint8_t)((r->p & ~SOE_N) | ((int16_t)r->a < 0 ? SOE_N : 0));
    soe_bit_imm(r, r->a, 4u);
    if ((r->a & 4u) == 0) {
        goto at_AE7F;
    }
    SOE_AT(0xAE7C);
    collision_step_success_commit_bind(soe_pass(r));
    return;
at_AE7F:
    SOE_AT(0xAE7F);
    if (DP16(r, 0x1Au) != 0) {
        goto at_AEA0;
    }
    SOE_AT(0xAE83);
    r->a = soe_adc16(r, ABSI16(r, 0x001Au, r->y), DP16(r, 0x1Cu));
    DP16(r, 0x46u) = r->a;
    soe_call_rtl(0x8FAF48u, r);   /* probe_metatile_collision */
    if (r->p & SOE_C) {
        goto at_AEDE;
    }
    SOE_AT(0xAE90);
    soe_carry(r, true);
    r->a = soe_sbc16(r, ABSI16(r, 0x001Au, r->y), DP16(r, 0x1Cu));
    DP16(r, 0x46u) = r->a;
    soe_call_rtl(0x8FAF48u, r);   /* probe_metatile_collision */
    if (r->p & SOE_C) {
        goto at_AEDE;
    }
    SOE_AT(0xAE9E);
    sub_8FAEEA_bind(soe_pass(r));
    return;
at_AEA0:
    SOE_AT(0xAEA0);
    if (DP16(r, 0x1Cu) != 0) {
        goto at_AEC1;
    }
    SOE_AT(0xAEA4);
    soe_carry(r, true);
    r->a = soe_sbc16(r, ABSI16(r, 0x001Cu, r->y), DP16(r, 0x1Au));
    DP16(r, 0x48u) = r->a;
    soe_call_rtl(0x8FAF48u, r);   /* probe_metatile_collision */
    if (r->p & SOE_C) {
        goto at_AEDE;
    }
    SOE_AT(0xAEB2);
    r->a = soe_adc16(r, ABSI16(r, 0x001Cu, r->y), DP16(r, 0x1Au));
    DP16(r, 0x48u) = r->a;
    soe_call_rtl(0x8FAF48u, r);   /* probe_metatile_collision */
    if (r->p & SOE_C) {
        goto at_AEDE;
    }
    SOE_AT(0xAEBF);
    sub_8FAEEA_bind(soe_pass(r));
    return;
at_AEC1:
    SOE_AT(0xAEC1);
    r->a = ABSI16(r, 0x001Cu, r->y);
    DP16(r, 0x48u) = r->a;
    soe_nz16(r, r->a);
    soe_call_rtl(0x8FAF48u, r);   /* probe_metatile_collision */
    if (r->p & SOE_C) {
        goto at_AEDE;
    }
    SOE_AT(0xAECC);
    DP16(r, 0x46u) = ABSI16(r, 0x001Au, r->y);
    r->a = soe_adc16(r, ABSI16(r, 0x001Cu, r->y), DP16(r, 0x1Cu));
    DP16(r, 0x48u) = r->a;
    soe_call_rtl(0x8FAF48u, r);   /* probe_metatile_collision */
    if (r->p & SOE_C) {
        goto at_AEDE;
    }
    sub_8FAEEA_bind(soe_pass(r));
    return;
at_AEDE:
    SOE_AT(0xAEDE);
    r->a = ABSI16(r, 0x0012u, r->y) | 2u;
    ABSI16(r, 0x0012u, r->y) = r->a;
    soe_nz16(r, r->a);
at_AEE7:
    SOE_AT(0xAEE7);
    soe_call_rtl(0x8FC2E4u, r);   /* entity_set_position_with_z */
    return;
at_AD9F:
    SOE_AT(0xAD9F);
    soe_call_rtl(0x8FAD9Fu, r);   /* dispatch_tile_drift_vector */
}
