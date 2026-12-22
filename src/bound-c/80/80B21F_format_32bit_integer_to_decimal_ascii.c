/*
 * $80:B21F format_32bit_integer_to_decimal_ascii (knowledge/routines/format_32bit_integer_to_decimal_ascii.md), RTL.
 *
 * Formats an unsigned 32-bit integer in DP $02 (low) and DP $04 (high) into an ASCII decimal
 * string written to destination far pointer [$22], with comma thousands separators:
 * - If value is zero: writes '0', returns X = $22 + 1, Y = 1, A = $0030.
 * - Otherwise: calls $80:B283 to convert to BCD in DP $06..$0A, formats digits into [$22],
 *   writes commas at appropriate thousands positions, null terminates, and returns
 *   X = $22 + length, Y = length, A = X.
 */

/*
 * Routine Rating & Verification:
 * - Target Routine:   format_32bit_integer_to_decimal_ascii ($80B21F) [RTL]
 * - Test Method:      G1 differential testing (trampoline + 4th MB bridge in snes9x / cpu65816)
 * - Initial ROM ASM:  59 instructions (100 bytes)
 * - Compiled C ASM:   487 instructions [Calypsi 65816 -O1 --speed]
 * - Code Expansion:   8.3x instructions vs ROM
 * - ASM Closeness:    100% state parity per call (A, X, Y, S, D, DB, P, WRAM, I/O order match ROM)
 * - Rating Hash:      cbd354ee6fb5570f
 * - Rating Status:    VALID (unmodified since rating)
 */
#include "soe.h"
#include "soe_ram.h"

SOE_BIND(format_32bit_integer_to_decimal_ascii, 0x80B21F, RTL)
{
    SOE_AT(0xB21F);
    uint8_t entry_db = r->db;
    uint16_t low = DP16(r, 0x02);
    uint16_t high = DP16(r, 0x04);
    uint32_t dest = SOE_DPPTR(r, 0x22);

    if ((low | high) == 0) {
        soe_bus_write16(dest, 0x0030u);
        r->a = 0x0030u;
        r->y = 1;
        r->x = (uint16_t)(DP16(r, 0x22) + 1u);
        soe_nz16(r, r->a);
        return;
    }

    SOE_AT(0xB231);
    // PHB; PHK; PLB: DB = $80, and PLB sets N and Z from it, which the callee's PHP pushes
    r->db = 0x80;
    soe_nz8(r, r->db);
    soe_call_rtl(0x80B283, r);

    // SEP #$30
    uint8_t y = 0;
    int8_t x = 5;
    SOE_AT(0xB23E);
    while (x >= 0 && DP8(r, 0x06 + x) == 0) {
        SOE_AT(0xB23E);
        x--;
    }

    if (x >= 0) {
        uint8_t val = DP8(r, 0x06 + x);
        if (val & 0xF0u) {
            goto emit_high;
        } else {
            goto emit_low;
        }

        while (x >= 0) {
            SOE_AT(0xB249);
            val = DP8(r, 0x06 + x);
emit_high:
            SOE_AT(0xB24B);
            soe_bus_write8(dest + y, (uint8_t)((val >> 4) + 0x30u));
            y++;
            if (x == 1 || x == 4) {
                if (x != 1) {
                    SOE_AT(0xB259);
                }
                SOE_AT(0xB25D);
                soe_bus_write8(dest + y, 0x2Cu); // ','
                y++;
            } else {
                SOE_AT(0xB262);
            }
            val = DP8(r, 0x06 + x);
emit_low:
            SOE_AT(0xB264);
            soe_bus_write8(dest + y, (uint8_t)((val & 0x0Fu) + 0x30u));
            y++;
            if (x == 3) {
                soe_bus_write8(dest + y, 0x2Cu); // ','
                y++;
            } else {
                SOE_AT(0xB275);
            }
            x--;
        }
    }

    // null-terminate: TDC; STA [$22],y
    soe_bus_write8(dest + y, 0);

    // REP #$31; TYA; ADC $22; TAX; PLB; RTL
    r->db = entry_db;
    r->x = (uint16_t)(DP16(r, 0x22) + y);
    r->y = y;
    r->a = r->x;
    soe_nz16(r, r->x);
    soe_carry(r, (uint32_t)DP16(r, 0x22) + y > 0xFFFFu);
}

