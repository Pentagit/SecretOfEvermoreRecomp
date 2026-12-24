/*
 * $80:B15A string_length_count_null_terminated (knowledge entry of that name), RTL, 16-bit A, X, Y.
 *
 * strlen: X = the length of the 0-terminated text at DP $22 (address) and $24 (bank), Y = the address of its 0. A's low
 * byte is that 0, its high byte stays.
 */

#include "soe.h"
#include "soe_ram.h"

#define DP_TEXT      0x22
#define DP_TEXT_BANK 0x24

/* The text's bank becomes DB: WRAM, or ROM space. */
SOE_DB_GATE(string_length_count_null_terminated)
{
    const uint8_t bank = DP8(r, DP_TEXT_BANK);
    return (bank & 0xFE) == 0x7E || bank >= 0xC0 || DP16(r, DP_TEXT) >= 0x8000u;
}

/* The body is a draft (tools/c-to-rom/draft.mts --replace): the hand-written one was off where the recordings do not go
 * (the recomp's bind check: registers, flags or clocks). */
SOE_BIND(string_length_count_null_terminated, 0x80B15A, RTL)
{
    uint8_t caller_db;
    uint8_t saved_a;

    SOE_AT(0xB15A);
    r->p |= SOE_M;
    caller_db = r->db;
    soe_set_a8(r, DP8(r, 0x24u));
    saved_a = SOE_A8(r);
    SOE_PUSH(0xB15F, saved_a);
    r->db = saved_a;
    r->x = 0u;
    r->y = DP16(r, 0x22u);
    soe_nz16(r, r->y);
    for (;;) {
        SOE_AT_LOOP(0xB16A, r);
        soe_set_a8(r, ABSI8(r, DIRECT_PAGE_BLOCK_ADDR, r->y));
        if (SOE_A8(r) != 0) {
            SOE_AT(0xB168);
            r->x++;
            r->y++;
            soe_nz16(r, r->x);
        } else {
            SOE_AT(0xB16F);
            r->db = caller_db;
            r->p &= (uint8_t)~SOE_M;
            soe_nz8(r, caller_db);
            return;
        }
    }
}
