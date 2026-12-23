/*
 * $8C:D752 script_op_ad_write_temp_tile_pair and $8C:D82E script_op_0d_set_temp_flag (knowledge entries of those names), RTS,
 * 16-bit A, X, Y: the variants of two script opcodes for a script's temporary variables ($7E:2834 on).
 *
 * $AD: two words from the script are offsets of two temporary words, which $D781 fills with the next two script bytes x 8.
 * $0D: a word from the script is a bit number; its byte's address and the number go to the common end $D84C of the
 * set-flag opcodes, which reads the value and stores the bit.
 */

/*
 * Routine Rating & Verification:
 * - Target Routine:   script_op_0d_set_temp_flag ($8CD82E) [RTS]
 * - Test Method:      G1 differential testing (trampoline + 4th MB bridge in snes9x / cpu65816)
 * - Initial ROM ASM:  34 instructions (64 bytes)
 * - Compiled C ASM:   44 instructions [Calypsi 65816 -O1 --speed]
 * - Code Expansion:   1.3x instructions vs ROM
 * - ASM Closeness:    100% state parity per call (A, X, Y, S, D, DB, P, WRAM, I/O order match ROM)
 * - Rating Hash:      ca670bdf58a1937d
 * - Rating Status:    VALID (unmodified since rating)
 */
#include "soe.h"

#define DP_SCRIPT_PC 0x82           /* 24-bit; the opcodes step its low word */
#define TEMPORARIES  0x2834u

void sub_8CD781_bind(soe_regs r);   /* $8C:D781: two script bytes x 8 to the words at X and Y */

static uint16_t next_word(soe_regs r)
{
    uint32_t at = SOE_DPPTR(r, DP_SCRIPT_PC);
    uint16_t word = LONG16(at);

    DP16(r, DP_SCRIPT_PC) = (uint16_t)(DP16(r, DP_SCRIPT_PC) + 2u);
    return word;
}

SOE_BIND(script_op_ad_write_temp_tile_pair, 0x8CD752, RTS)
{
    SOE_AT(0xD752);
    r->x = (uint16_t)(TEMPORARIES + next_word(r));
    soe_carry(r, false);
    r->a = soe_adc16(r, TEMPORARIES, next_word(r));
    r->y = r->a;
    soe_nz16(r, r->y);
    sub_8CD781_bind(r);
}

SOE_BIND(script_op_0d_set_temp_flag, 0x8CD82E, RTS)
{
    SOE_AT(0xD82E);
    r->y = next_word(r);
    soe_carry(r, false);
    r->a = soe_adc16(r, (uint16_t)(r->y >> 3), TEMPORARIES);
    soe_call_rts(0x8CD84Cu, r);                             /* script_op_0c_set_flag's end */
}
