/*
 * $90:8B3C animation_script_write_indirect_word, RTS, 8-bit A, 16-bit X and Y.
 * Write 16-bit word operand into indirect 24-bit direct page address.
 *
 * Reads 24-bit direct page / memory pointer `[<$5D]` into `<$12..$14>` and writes 16-bit operand into `[<$12]`,
 * advancing script pointer `<$5D` by 5 bytes.
 *
 * Drafted from the asm by tools/c-to-rom/draft.mts; the description is the knowledge entry's (confirmed).
 */
#include "soe.h"
#include "soe_ram.h"

SOE_BIND(animation_script_write_indirect_word, 0x908B3C, RTS)
{
    SOE_AT(0x8B3C);
    DP8(r, 0x12u) = LONG8(SOE_DPPTR(r, 0x5Du));
    soe_set_a8(r, LONG8(SOE_DPPTR(r, 0x5Du)));
    r->x = (uint16_t)(DP16(r, 0x5Du) + 1u);
    SOE_AT(0x8B45);
    DP16(r, 0x5Du) = r->x;
    DP16(r, 0x13u) = LONG16(SOE_DPPTR(r, 0x5Du));
    r->x += 2u;
    SOE_AT(0x8B4D);
    DP16(r, 0x5Du) = r->x;
    r->a = LONG16(SOE_DPPTR(r, 0x5Du));
    LONG16(SOE_DPPTR(r, 0x12u)) = r->a;
    r->x += 2u;
    SOE_AT(0x8B55);
    DP16(r, 0x5Du) = r->x;
    soe_nz16(r, r->x);
}
