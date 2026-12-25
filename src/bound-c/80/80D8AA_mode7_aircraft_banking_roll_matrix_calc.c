/*
 * $80:D8AA mode7_aircraft_banking_roll_matrix_calc (knowledge entry of that name), RTS, 16-bit A, X, Y.
 *
 * One rotation matrix for the whole picture, from the angle DP $BD and the scale $14BE: M7A = M7D = scale * cosine, M7B =
 * scale * sine, M7C = -M7B, into the shadows $1498..$149F. $80:AD28 multiplies unsigned, so the amount goes in and the
 * sign is put back; the product's middle word (DP $03) drops the 8 bits of fraction.
 */

#include "soe.h"
#include "soe_ram.h"

#define DP_PRODUCT_WHOLE 0x03
#define DP_FACTOR        0x06
#define DP_ANGLE         0xBD
#define SINE_TABLE       0x8088A3u
#define COSINE_TABLE     0x808923u

void trig_sine_fixed_point_scale_bind(soe_regs r);              /* $80:AD28: DP $02..$05 = A x DP $06 */

/** scale x |factor| -> its whole part, with A, N and Z as the asm has them at the JSL. */
static uint16_t scaled(soe_regs r, uint16_t amount)
{
    DP16(r, DP_FACTOR) = amount;
    r->a = ABS16(r, MODE7_AIRCRAFT_SPRITE_X_ADDR);
    soe_nz16(r, r->a);
    trig_sine_fixed_point_scale_bind(r);
    return DP16(r, DP_PRODUCT_WHOLE);
}

static uint16_t negate(uint16_t v) { return (uint16_t)((v - 1u) ^ 0xFFFFu); }

SOE_ENTRY_DB(mode7_aircraft_banking_roll_matrix_calc, 0x80AD28)

/* The body is a draft (tools/c-to-rom/draft.mts --replace): the hand-written one was off where the recordings do not go
 * (the recomp's bind check: registers, flags or clocks). */
SOE_BIND(mode7_aircraft_banking_roll_matrix_calc, 0x80D8AA, RTS)
{
    uint16_t before;
    uint16_t before_2;

    SOE_AT(0xD8AA);
    r->a = DP16(r, 0xBDu);
    before = r->a;
    r->x = (uint16_t)(before << 1);
    SOE_LOAD(0xD8AD, r->x);
    r->a = ROM16(0x808923u + r->x);
    soe_carry(r, (before & 0x8000u) != 0);
    if ((int16_t)r->a >= 0) {
        SOE_AT(0xD8CF);
        DP16(r, 0x06u) = r->a;
        r->a = ABS16(r, MODE7_AIRCRAFT_SPRITE_X_ADDR);
        soe_nz16(r, r->a);
        trig_sine_fixed_point_scale_bind(soe_pass(r));
        r->a = DP16(r, 0x03u);
        ABS16(r, MODE7_SHADOW_MATRIX_M7A_ADDR) = r->a;
        ABS16(r, MODE7_SHADOW_MATRIX_M7D_ADDR) = r->a;
    } else {
        SOE_AT(0xD8B4);
        DP16(r, 0x06u) = (uint16_t)((r->a - 1u) ^ 0xFFFFu);
        r->a = ABS16(r, MODE7_AIRCRAFT_SPRITE_X_ADDR);
        soe_nz16(r, r->a);
        trig_sine_fixed_point_scale_bind(soe_pass(r));
        r->a = (uint16_t)((DP16(r, 0x03u) - 1u) ^ 0xFFFFu);
        ABS16(r, MODE7_SHADOW_MATRIX_M7A_ADDR) = r->a;
        ABS16(r, MODE7_SHADOW_MATRIX_M7D_ADDR) = r->a;
    }
    SOE_AT(0xD8E0);
    r->a = DP16(r, 0xBDu);
    before_2 = r->a;
    r->x = (uint16_t)(before_2 << 1);
    SOE_LOAD(0xD8E3, r->x);
    r->a = ROM16(0x8088A3u + r->x);
    soe_carry(r, (before_2 & 0x8000u) != 0);
    if ((int16_t)r->a >= 0) {
        SOE_AT(0xD905);
        DP16(r, 0x06u) = r->a;
        r->a = ABS16(r, MODE7_AIRCRAFT_SPRITE_X_ADDR);
        soe_nz16(r, r->a);
        trig_sine_fixed_point_scale_bind(soe_pass(r));
        r->a = DP16(r, 0x03u);
        ABS16(r, MODE7_SHADOW_MATRIX_M7B_ADDR) = r->a;
        r->a = (uint16_t)((r->a - 1u) ^ 0xFFFFu);
        ABS16(r, MODE7_SHADOW_MATRIX_M7C_ADDR) = r->a;
        soe_nz16(r, r->a);
        SOE_AT(0xD91A);
        return;
    }
    SOE_AT(0xD8EA);
    DP16(r, 0x06u) = (uint16_t)((r->a - 1u) ^ 0xFFFFu);
    r->a = ABS16(r, MODE7_AIRCRAFT_SPRITE_X_ADDR);
    soe_nz16(r, r->a);
    trig_sine_fixed_point_scale_bind(soe_pass(r));
    r->a = DP16(r, 0x03u);
    ABS16(r, MODE7_SHADOW_MATRIX_M7C_ADDR) = r->a;
    r->a = (uint16_t)((r->a - 1u) ^ 0xFFFFu);
    ABS16(r, MODE7_SHADOW_MATRIX_M7B_ADDR) = r->a;
    soe_nz16(r, r->a);
    SOE_AT(0xD91A);
}
