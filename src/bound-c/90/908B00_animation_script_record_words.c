/*
 * $90:8B00 animation_script_write_record_word and $90:8B6C animation_script_clear_two_record_words (knowledge entries of those
 * names), RTS, 8-bit A, 16-bit X, Y: animation opcodes that write into their own record Y.
 *
 * Both take a byte from the script (DP $5D, 24-bit), the field's offset in the record. $8B00 stores the script's next word
 * there; $8B6C clears three bytes, a 24-bit pointer. DP $12 = the record.
 */

/*
 * Routine Rating & Verification:
 * - Target Routine:   animation_script_write_record_word ($908B00) [RTS]
 * - Test Method:      G1 differential testing (trampoline + 4th MB bridge in snes9x / cpu65816)
 * - Initial ROM ASM:  16 instructions (26 bytes)
 * - Compiled C ASM:   310 instructions [Calypsi 65816 -O1 --speed]
 * - Code Expansion:   19.4x instructions vs ROM
 * - ASM Closeness:    100% state parity per call (A, X, Y, S, D, DB, P, WRAM, I/O order match ROM)
 * - Rating Hash:      ddd791d2eccb877e
 * - Rating Status:    VALID (unmodified since rating)
 */
#include "soe.h"

#define DP_RECORD 0x12
#define DP_SCRIPT 0x5D              /* 24-bit; the opcodes step its low word */

/** TDC; LDA [$5D]; TAY: the script's byte as an index (D's high byte above it). */
static uint16_t field_offset(soe_regs r)
{
    uint32_t at = SOE_DPPTR(r, DP_SCRIPT);

    return (uint16_t)((r->d & 0xFF00) | LONG8(at));
}

SOE_BIND(animation_script_write_record_word, 0x908B00, RTS)
{
    uint32_t at;
    uint16_t field;

    SOE_AT(0x8B00);
    DP16(r, DP_RECORD) = r->y;
    field = field_offset(r);
    r->x = (uint16_t)(DP16(r, DP_SCRIPT) + 1u);
    DP16(r, DP_SCRIPT) = r->x;
    at = SOE_DPPTR(r, DP_SCRIPT);
    r->a = LONG16(at);
    ABSI16(r, DP16(r, DP_RECORD), field) = r->a;
    r->y = DP16(r, DP_RECORD);
    r->x = (uint16_t)(r->x + 2u);
    DP16(r, DP_SCRIPT) = r->x;
    r->p = (uint8_t)((r->p & ~SOE_X) | SOE_M);
    soe_nz16(r, r->x);
}

SOE_BIND(animation_script_clear_two_record_words, 0x908B6C, RTS)
{
    uint16_t field;

    SOE_AT(0x8B6C);
    DP16(r, DP_RECORD) = r->y;
    field = field_offset(r);
    r->a = r->d;                                            /* TDC: 0 */
    ABSI8(r, DP16(r, DP_RECORD), field) = SOE_A8(r);
    ABSI16(r, DP16(r, DP_RECORD), (uint16_t)(field + 1u)) = r->a;
    r->y = DP16(r, DP_RECORD);
    DP16(r, DP_SCRIPT) = (uint16_t)(DP16(r, DP_SCRIPT) + 1u);
    r->p = (uint8_t)((r->p & ~SOE_X) | SOE_M);
    soe_nz16(r, DP16(r, DP_SCRIPT));
}
