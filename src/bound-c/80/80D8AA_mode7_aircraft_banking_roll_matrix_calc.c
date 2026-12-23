/*
 * $80:D8AA mode7_aircraft_banking_roll_matrix_calc (knowledge entry of that name), RTS, 16-bit A, X, Y.
 *
 * One rotation matrix for the whole picture, from the angle DP $BD and the scale $14BE: M7A = M7D = scale * cosine, M7B =
 * scale * sine, M7C = -M7B, into the shadows $1498..$149F. $80:AD28 multiplies unsigned, so the amount goes in and the
 * sign is put back; the product's middle word (DP $03) drops the 8 bits of fraction.
 */

/*
 * Routine Rating & Verification:
 * - Target Routine:   mode7_aircraft_banking_roll_matrix_calc ($80D8AA) [RTS]
 * - Test Method:      G1 differential testing (trampoline + 4th MB bridge in snes9x / cpu65816)
 * - Initial ROM ASM:  47 instructions (113 bytes)
 * - Compiled C ASM:   217 instructions [Calypsi 65816 -O1 --speed]
 * - Code Expansion:   4.6x instructions vs ROM
 * - ASM Closeness:    100% state parity per call (A, X, Y, S, D, DB, P, WRAM, I/O order match ROM)
 * - Rating Hash:      9dee3098d8984040
 * - Rating Status:    VALID (unmodified since rating)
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

SOE_BIND(mode7_aircraft_banking_roll_matrix_calc, 0x80D8AA, RTS)
{
    uint16_t value;

    SOE_AT(0xD8AA);
    r->x = (uint16_t)(DP16(r, DP_ANGLE) << 1);
    value = ROM16(COSINE_TABLE + r->x);
    if (value & 0x8000) { SOE_AT(0xD8B4); value = negate(scaled(r, negate(value))); }
    else { SOE_AT(0xD8CF); value = scaled(r, value); }
    ABS16(r, MODE7_SHADOW_MATRIX_M7A_ADDR) = value;
    ABS16(r, MODE7_SHADOW_MATRIX_M7D_ADDR) = value;

    r->x = (uint16_t)(DP16(r, DP_ANGLE) << 1);
    value = ROM16(SINE_TABLE + r->x);
    if (value & 0x8000) {
        SOE_AT(0xD8EA);
        value = scaled(r, negate(value));
        ABS16(r, MODE7_SHADOW_MATRIX_M7C_ADDR) = value;
        r->a = negate(value);
        ABS16(r, MODE7_SHADOW_MATRIX_M7B_ADDR) = r->a;
    } else {
        SOE_AT(0xD905);
        value = scaled(r, value);
        ABS16(r, MODE7_SHADOW_MATRIX_M7B_ADDR) = value;
        r->a = negate(value);
        ABS16(r, MODE7_SHADOW_MATRIX_M7C_ADDR) = r->a;
    }
    soe_nz16(r, r->a);
}
