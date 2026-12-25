/*
 * $80:AD28 trig_sine_fixed_point_scale (knowledge/routines/trig_sine_fixed_point_scale.md), RTL, 16-bit A, X, Y.
 *
 * 16-bit x 16-bit multiply out of two 8-bit x 16-bit ones: A times DP $06. The low byte of A gives a partial product,
 * the high byte another one, a byte further up; both come back in DP $02..$05, the first waits in DP $16..$19.
 *   - Out: DP $02..$05 = the product, A = the word at DP $02.
 *   - The word at DP $01 has the callee's low byte as its high byte: masked with $FF00 it is that byte, shifted up by eight.
 * No sine table is read here: the name is the caller's use (heat shimmer, $90:9D45).
 */

/*
 * Routine Rating & Verification:
 * - Target Routine:   trig_sine_fixed_point_scale ($80AD28) [RTL]
 * - Test Method:      G1 differential testing (trampoline + 4th MB bridge in snes9x / cpu65816)
 * - Initial ROM ASM:  22 instructions (44 bytes)
 * - Compiled C ASM:   155 instructions [Calypsi 65816 -O1 --speed]
 * - Code Expansion:   7.0x instructions vs ROM
 * - ASM Closeness:    100% state parity per call (A, X, Y, S, D, DB, P, WRAM, I/O order match ROM)
 * - Rating Hash:      82e432a75730ec5b
 * - Rating Status:    VALID (unmodified since rating)
 */
#include "soe.h"

#define DP_PRODUCT_SHIFTED 0x01     /* the callee's DP $02 as the high byte of a word */
#define DP_PRODUCT         0x02
#define DP_PRODUCT_MID     0x03
#define DP_PRODUCT_HIGH    0x04
#define DP_LOW_PART        0x16     /* the low byte's product, two words */
#define DP_LOW_PART_HIGH   0x18

void multiply_angle_components_8bit_bind(soe_regs r);   /* $80:ACF5: DP $02..$05 = A (8-bit) x DP $06 */

SOE_BIND(trig_sine_fixed_point_scale, 0x80AD28, RTL)
{
    uint16_t factor = r->a, low_word;

    SOE_AT(0xAD28);
    r->a = factor & 0x00FF;
    soe_nz16(r, r->a);
    multiply_angle_components_8bit_bind(r);
    DP16(r, DP_LOW_PART) = DP16(r, DP_PRODUCT);
    DP16(r, DP_LOW_PART_HIGH) = DP16(r, DP_PRODUCT_HIGH);

    r->a = (uint16_t)(factor >> 8);
    soe_nz16(r, r->a);
    multiply_angle_components_8bit_bind(r);
    soe_carry(r, false);
    low_word = soe_adc16(r, DP16(r, DP_PRODUCT_SHIFTED) & 0xFF00, DP16(r, DP_LOW_PART));
    SOE_PUSH(0xAD49, low_word);
    DP16(r, DP_PRODUCT_HIGH) = soe_adc16(r, DP16(r, DP_LOW_PART_HIGH), DP16(r, DP_PRODUCT_MID));
    DP16(r, DP_PRODUCT) = low_word;

    r->a = low_word;
    soe_nz16(r, low_word);                                  /* PLA; C and V stay the high word's */
}
