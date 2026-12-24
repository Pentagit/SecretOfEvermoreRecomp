/*
 * $80:CE35 screen_scroll_and_shake_step, RTS, 16-bit A, 16-bit X and Y.
 * Subpixel camera scroll velocity accumulator and screen shake dispatcher.
 *
 * Accumulates subpixel camera scrolling motion and dispatches screen shake offsets each frame. Adds 16.16 fractional
 * velocity `$14B2` into camera position accumulator `$14B0`, rounding to an integer pixel coordinate in direct page
 * `$BB`. Checks screen shake configuration word `$0104`, invoking horizontal shake handler `$80:CE72` when bits `$0300`
 * are clear and vertical shake handler `$80:CE97` when bits `$0C00` are clear.
 *
 * Drafted from the asm by tools/c-to-rom/draft.mts; the description is the knowledge entry's (confirmed).
 */
#include "soe.h"
#include "soe_ram.h"

#define RDMPYL      0x4216u
#define WRMPYA      0x4202u
#define WRMPYB      0x4203u

void camera_scroll_velocity_friction_damp_bind(soe_regs r);   /* $80:CE72 */

SOE_ENTRY_DB(screen_scroll_and_shake_step, 0x80CFA9)

SOE_BIND(screen_scroll_and_shake_step, 0x80CE35, RTS)
{
    SOE_AT(0xCE35);
    r->a = (uint16_t)(ABS16(r, MODE7_CAMERA_HEADING_ANGLE_ADDR) + ABS16(r, MODE7_CAMERA_PAN_VELOCITY_ADDR));
    ABS16(r, MODE7_CAMERA_HEADING_ANGLE_ADDR) = r->a;
    soe_carry(r, false);
    r->a = soe_adc16(r, r->a, 0x0080u);
    DP16(r, 0xBBu) = (uint16_t)((r->a & 0xFF00u) << 8 | (r->a & 0xFF00u) >> 8);
    r->a = ABS16(r, JOYPAD1_HELD_ADDR);
    r->p = (uint8_t)((r->p & ~SOE_N) | ((int16_t)r->a < 0 ? SOE_N : 0));
    soe_bit_imm(r, r->a, 0x0300u);
    if ((r->a & 0x0300u) == 0) {
        SOE_AT(0xCE51);
        camera_scroll_velocity_friction_damp_bind(soe_pass(r));
    }
    SOE_AT(0xCE54);
    r->a = ABS16(r, JOYPAD1_HELD_ADDR);
    r->p = (uint8_t)((r->p & ~SOE_N) | ((int16_t)r->a < 0 ? SOE_N : 0));
    soe_bit_imm(r, r->a, 0x0C00u);
    if ((r->a & 0x0C00u) == 0) {
        SOE_AT(0xCE5C);
        soe_call_rts(0x80CE97u, r);   /* camera_velocity_friction_damp */
    }
    SOE_AT(0xCE5F);
    r->a = ABS16(r, JOYPAD1_HELD_ADDR);
    if ((r->a & 0x0800u) != 0) {
        SOE_AT(0xCE67);
        if ((r->a & 0x0300u) != 0) {
            SOE_AT(0xCE6C);
            SOE_AT(0xCEB4);
            r->a = ABS16(r, JOYPAD1_HELD_ADDR);
            r->p = (uint8_t)((r->p & ~SOE_N) | ((int16_t)r->a < 0 ? SOE_N : 0));
            if ((r->a & 0x0200u) != 0) {
                goto at_CED3;
            }
            SOE_AT(0xCEBC);
            soe_bit_imm(r, r->a, 0x0100u);
            if ((r->a & 0x0100u) != 0) {
                goto at_CF3D;
            }
            SOE_AT(0xCEC1);
            SOE_AT(0xCFA5);
            soe_call_rts(0x80CFA9u, r);   /* mode7_camera_matrix_projection_update */
            return;
        }
    }
    SOE_AT(0xCE6F);
    SOE_AT(0xCEC4);
    r->a = ABS16(r, MODE7_AIRCRAFT_YAW_HEADING_ADDR);
    soe_cmp16(r, r->a, 0x000Fu);
    if (r->a != 0x000Fu) {
        SOE_AT(0xCECF);
        if (!(r->p & SOE_N)) {
            goto at_CF3D;
        }
        SOE_AT(0xCED1);
    } else {
        SOE_AT(0xCECC);
        SOE_AT(0xCFA5);
        soe_call_rts(0x80CFA9u, r);   /* mode7_camera_matrix_projection_update */
        return;
    }
at_CED3:
    SOE_AT(0xCED3);
    r->a = ABS16(r, MODE7_CAMERA_FORWARD_VELOCITY_ADDR);
    if ((int16_t)r->a < 0) {
        SOE_AT(0xCED8);
        r->a = (uint16_t)((r->a - 1u) ^ 0xFFFFu);
    }
    SOE_AT(0xCEDC);
    soe_db_write8(r, WRMPYA, (uint8_t)(r->a >> 7));
    r->a = ABS16(r, MODE7_CAMERA_PAN_VELOCITY_ADDR);
    if ((int16_t)r->a >= 0) {
        SOE_AT(0xCF14);
        if ((int16_t)(r->a - ABS16(r, MODE7_CAMERA_PAN_DEFAULT_SPEED_ADDR)) >= 0) {
            SOE_AT(0xCF19);
            r->a = ABS16(r, MODE7_CAMERA_PAN_DEFAULT_SPEED_ADDR);
        }
        SOE_AT(0xCF1C);
        soe_db_write8(r, WRMPYB, (uint8_t)(r->a >> 4));
        r->a = soe_db_read16(r, RDMPYL);
        r->a = r->a >> 4;
    } else {
        SOE_AT(0xCEEF);
        r->a = (uint16_t)((r->a - 1u) ^ 0xFFFFu);
        if ((int16_t)(r->a - ABS16(r, MODE7_CAMERA_PAN_DEFAULT_SPEED_ADDR)) >= 0) {
            SOE_AT(0xCEF8);
            r->a = ABS16(r, MODE7_CAMERA_PAN_DEFAULT_SPEED_ADDR);
        }
        SOE_AT(0xCEFB);
        soe_db_write8(r, WRMPYB, (uint8_t)(r->a >> 4));
        r->a = soe_db_read16(r, RDMPYL);
        r->a = (uint16_t)(((r->a >> 4) - 1u) ^ 0xFFFFu);
    }
    SOE_AT(0xCF2F);
    soe_carry(r, false);
    r->a = soe_adc16(r, r->a, 0x000Fu);
    soe_cmp16(r, r->a, ABS16(r, MODE7_AIRCRAFT_YAW_HEADING_ADDR));
    if ((int16_t)(r->a - ABS16(r, MODE7_AIRCRAFT_YAW_HEADING_ADDR)) < 0) {
        SOE_AT(0xCFA5);
        soe_call_rts(0x80CFA9u, r);   /* mode7_camera_matrix_projection_update */
        return;
    }
    SOE_AT(0xCF38);
    ABS16(r, MODE7_AIRCRAFT_YAW_HEADING_ADDR)++;
    soe_nz16(r, ABS16(r, MODE7_AIRCRAFT_YAW_HEADING_ADDR));
    SOE_AT(0xCFA5);
    soe_call_rts(0x80CFA9u, r);   /* mode7_camera_matrix_projection_update */
    return;
at_CF3D:
    SOE_AT(0xCF3D);
    r->a = ABS16(r, MODE7_CAMERA_FORWARD_VELOCITY_ADDR);
    if ((int16_t)r->a < 0) {
        SOE_AT(0xCF42);
        r->a = (uint16_t)((r->a - 1u) ^ 0xFFFFu);
    }
    SOE_AT(0xCF46);
    soe_db_write8(r, WRMPYA, (uint8_t)(r->a >> 7));
    r->a = ABS16(r, MODE7_CAMERA_PAN_VELOCITY_ADDR);
    if ((int16_t)r->a >= 0) {
        SOE_AT(0xCF7E);
        if ((int16_t)(r->a - ABS16(r, MODE7_CAMERA_PAN_DEFAULT_SPEED_ADDR)) >= 0) {
            SOE_AT(0xCF83);
            r->a = ABS16(r, MODE7_CAMERA_PAN_DEFAULT_SPEED_ADDR);
        }
        SOE_AT(0xCF86);
        soe_db_write8(r, WRMPYB, (uint8_t)(r->a >> 4));
        r->a = soe_db_read16(r, RDMPYL);
        r->a = r->a >> 4;
    } else {
        SOE_AT(0xCF59);
        r->a = (uint16_t)((r->a - 1u) ^ 0xFFFFu);
        if ((int16_t)(r->a - ABS16(r, MODE7_CAMERA_PAN_DEFAULT_SPEED_ADDR)) >= 0) {
            SOE_AT(0xCF62);
            r->a = ABS16(r, MODE7_CAMERA_PAN_DEFAULT_SPEED_ADDR);
        }
        SOE_AT(0xCF65);
        soe_db_write8(r, WRMPYB, (uint8_t)(r->a >> 4));
        r->a = soe_db_read16(r, RDMPYL);
        r->a = (uint16_t)(((r->a >> 4) - 1u) ^ 0xFFFFu);
    }
    SOE_AT(0xCF99);
    soe_carry(r, false);
    r->a = soe_adc16(r, r->a, 0x000Fu);
    soe_cmp16(r, r->a, ABS16(r, MODE7_AIRCRAFT_YAW_HEADING_ADDR));
    if ((int16_t)(r->a - ABS16(r, MODE7_AIRCRAFT_YAW_HEADING_ADDR)) >= 0) {
        SOE_AT(0xCFA5);
        soe_call_rts(0x80CFA9u, r);   /* mode7_camera_matrix_projection_update */
        return;
    }
    SOE_AT(0xCFA2);
    ABS16(r, MODE7_AIRCRAFT_YAW_HEADING_ADDR)--;
    soe_nz16(r, ABS16(r, MODE7_AIRCRAFT_YAW_HEADING_ADDR));
    SOE_AT(0xCFA5);
    soe_call_rts(0x80CFA9u, r);   /* mode7_camera_matrix_projection_update */
}
