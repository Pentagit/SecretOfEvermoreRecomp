/*
 * $80:870C format_16bit_integer_to_decimal_digits (knowledge/routines/format_16bit_integer_to_decimal_digits.md), RTL, 16-bit A.
 *
 * Formats a 16-bit unsigned integer into BCD decimal digits at DP $02, terminated by $FF:
 * 1. Sets DB = $80, index registers 8-bit.
 * 2. Determines digit count in [1..5] by magnitude (<10, <100, <1000, <10000).
 * 3. Writes $FF sentinel at DP $02 + digit_count.
 * 4. Successively divides by 10 (via hardware registers $4204/$4206), writing remainder
 *    digits from right to left into DP $02..$02+digit_count-1.
 * 5. Restores DB and 16-bit index registers.
 * Leaves A = 0, X = digit_count, Y = first digit, N Z from restored DB, Carry = (val >= 10000).
 */

#include "soe.h"
#include "soe_ram.h"

#define RDDIVL      0x4214u
#define RDMPYL      0x4216u
#define WRDIVB      0x4206u
#define WRDIVL      0x4204u

SOE_OWN_DB(format_16bit_integer_to_decimal_digits)

/* The body is a draft (tools/c-to-rom/draft.mts --replace): the hand-written one was off where the recordings do not go
 * (the recomp's bind check: registers, flags or clocks). */
SOE_BIND(format_16bit_integer_to_decimal_digits, 0x80870C, RTL)
{
    uint8_t caller_db;
    uint8_t saved_x_2;
    uint16_t saved_a;

    SOE_AT(0x870C);
    r->p |= SOE_X;
    caller_db = r->db;
    r->db = 0x80u;
    r->x = 1u;
    soe_cmp16(r, r->a, 0x000Au);
    if (r->a >= 0x000Au) {
        SOE_AT(0x871A);
        r->x = (uint8_t)(r->x + 1u);
        soe_cmp16(r, r->a, 0x0064u);
        if (r->a >= 0x0064u) {
            SOE_AT(0x8720);
            r->x = (uint8_t)(r->x + 1u);
            soe_cmp16(r, r->a, 0x03E8u);
            if (r->a >= 0x03E8u) {
                SOE_AT(0x8726);
                r->x = (uint8_t)(r->x + 1u);
                soe_cmp16(r, r->a, 0x2710u);
                if (r->a >= 0x2710u) {
                    SOE_AT(0x872C);
                    r->x = (uint8_t)(r->x + 1u);
                }
            }
        }
    }
    SOE_AT(0x872D);
    saved_x_2 = (uint8_t)r->x;
    SOE_PUSH(0x872D, saved_x_2);
    saved_a = r->a;
    SOE_PUSH(0x872E, saved_a);
    DP8(r, 0x02u + r->x) = 0xFFu;
    r->x = (uint8_t)(r->x - 1u);
    r->y = 0xFFu;
    soe_nz8(r, r->x);
    do {
        SOE_AT_LOOP(0x8734, r);
        soe_io_write16(WRDIVL, saved_a);
        soe_io_write8(WRDIVB, 0x0Au);
        SOE_AT(0x873F);
        SOE_AT(0x8741);
        SOE_AT(0x8744);
        r->a = soe_io_read16(RDDIVL);
        saved_a = r->a;
        SOE_PUSH(0x8748, saved_a);
        r->y = soe_io_read8(RDMPYL);
        DP8(r, 0x02u + r->x) = (uint8_t)r->y;
        r->x = (uint8_t)(r->x - 1u);
        soe_nz8(r, r->x);
    } while ((int8_t)r->x >= 0);
    SOE_AT(0x8751);
    r->p &= (uint8_t)~SOE_X;
    r->db = caller_db;
    r->a = saved_a;
    r->x = saved_x_2;
    soe_nz8(r, caller_db);
}
