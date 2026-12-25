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

#include "soe.h"
#include "soe_ram.h"

void format_decimal_digits_to_ui_tilemap_words_bind(soe_regs r);   /* $80:B283 */

SOE_OWN_DB(format_32bit_integer_to_decimal_ascii)

/* The body is a draft (tools/c-to-rom/draft.mts --replace): the hand-written one was off where the recordings do not go
 * (the recomp's bind check: registers, flags or clocks). */
SOE_BIND(format_32bit_integer_to_decimal_ascii, 0x80B21F, RTL)
{
    uint8_t caller_db;

    SOE_AT(0xB21F);
    r->a = DP16(r, 0x02u) | DP16(r, 0x04u);
    if (r->a != 0) {
        goto at_B231;
    }
    SOE_AT(0xB225);
    LONG16(SOE_DPPTR(r, 0x22u)) = 0x0030u;
    r->a = 0x0030u;
    r->x = (uint16_t)(DP16(r, 0x22u) + 1u);
    r->y = 1u;
    soe_nz16(r, r->x);
    return;
at_B231:
    SOE_AT(0xB231);
    caller_db = r->db;
    r->db = 0x80u;
    soe_nz8(r, 0x80u);
    format_decimal_digits_to_ui_tilemap_words_bind(soe_pass(r));
    r->p |= SOE_M | SOE_X;
    r->x = 6u;
    r->y = 0u;
    soe_nz8(r, r->x);
at_B23E:
    SOE_AT_LOOP(0xB23E, r);
    r->x = (uint8_t)(r->x - 1u);
    soe_set_a8(r, DP8(r, 0x06u + r->x));
    soe_nz8(r, SOE_A8(r));
    if (SOE_A8(r) == 0) {
        goto at_B23E;
    }
    SOE_AT(0xB243);
    soe_bit_imm(r, SOE_A8(r), 0xF0u);
    if ((SOE_A8(r) & 0xF0u) != 0) {
        goto at_B24B;
    }
    SOE_AT(0xB247);
    goto at_B264;
at_B24B:
    SOE_AT_LOOP(0xB24B, r);
    LONG8(SOE_DPPTR(r, 0x22u) + r->y) = (uint8_t)((SOE_A8(r) >> 4) + 0x30u);
    r->y = (uint8_t)(r->y + 1u);
    if (r->x == 1u) {
        goto at_B25D;
    }
    SOE_AT(0xB259);
    if (r->x != 4u) {
        goto at_B262;
    }
at_B25D:
    SOE_AT(0xB25D);
    LONG8(SOE_DPPTR(r, 0x22u) + r->y) = 0x2Cu;
    r->y = (uint8_t)(r->y + 1u);
at_B262:
    SOE_AT(0xB262);
    soe_set_a8(r, DP8(r, 0x06u + r->x));
at_B264:
    SOE_AT(0xB264);
    soe_carry(r, false);
    soe_set_a8(r, soe_adc8(r, SOE_A8(r) & 0x0Fu, 0x30u));
    LONG8(SOE_DPPTR(r, 0x22u) + r->y) = SOE_A8(r);
    r->y = (uint8_t)(r->y + 1u);
    soe_cmp8(r, r->x, 3u);
    if (r->x != 3u) {
        goto at_B275;
    }
    SOE_AT(0xB270);
    LONG8(SOE_DPPTR(r, 0x22u) + r->y) = 0x2Cu;
    r->y = (uint8_t)(r->y + 1u);
at_B275:
    SOE_AT(0xB275);
    r->x = (uint8_t)(r->x - 1u);
    if ((int8_t)r->x >= 0) {
        goto at_B249;
    }
    SOE_AT(0xB278);
    LONG8(SOE_DPPTR(r, 0x22u) + r->y) = (uint8_t)r->d;
    r->p &= (uint8_t)~(SOE_M | SOE_X);
    soe_carry(r, false);
    r->a = soe_adc16(r, r->y, DP16(r, 0x22u));
    r->db = caller_db;
    r->x = r->a;
    soe_nz8(r, caller_db);
    return;
at_B249:
    SOE_AT(0xB249);
    soe_set_a8(r, DP8(r, 0x06u + r->x));
    soe_nz8(r, SOE_A8(r));
    goto at_B24B;
}
