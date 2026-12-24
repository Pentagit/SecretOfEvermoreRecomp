/*
 * $80:B173 check_name_profanity, RTL, 16-bit A, 16-bit X and Y.
 * Check entered player or dog name for profanity ("FUCK" / "fuck").
 *
 * Called during player/dog name entry to check for forbidden vulgarity substrings: - Scans null-terminated string at
 * pointer `[$22]` with data bank from `$24`. - Performs case-insensitive matching against 4-character ASCII sequence
 * `FUCK` / `fuck`. - If matched, restores data bank (`PLB`) and sets flag bit 5 (`0x20`) in the 16-bit word at WRAM
 * `$7E:22E9` with a read-modify-write (`ORA $7E22E9; STA $7E22E9`). - Exits on null terminator or end of buffer via
 * `RTL`.
 *
 * Drafted from the asm by tools/c-to-rom/draft.mts; the description is the knowledge entry's (confirmed).
 */
#include "soe.h"
#include "soe_ram.h"

SOE_BIND(check_name_profanity, 0x80B173, RTL)
{
    uint8_t caller_db;
    uint8_t saved_a;

    SOE_AT(0xB173);
    r->p |= SOE_M;
    caller_db = r->db;
    soe_set_a8(r, DP8(r, 0x24u));
    saved_a = SOE_A8(r);
    SOE_PUSH(0xB178, saved_a);
    r->db = saved_a;
    r->p &= (uint8_t)~SOE_M;
    r->y = DP16(r, 0x22u);
    soe_nz16(r, r->y);
    for (;;) {
        SOE_AT_LOOP(0xB17E, r);
        r->a = ABSI16(r, DIRECT_PAGE_BLOCK_ADDR, r->y) & 0x00FFu;
        if (r->a == 0) {
            SOE_AT(0xB1C9);
            r->db = caller_db;
            soe_nz8(r, caller_db);
            return;
        }
        SOE_AT(0xB186);
        soe_cmp16(r, r->a, 0x0046u);
        if (r->a != 0x0046u) {
            SOE_AT(0xB18B);
            soe_cmp16(r, r->a, 0x0066u);
            if (r->a != 0x0066u) {
                goto at_B1C6;
            }
        }
        SOE_AT(0xB190);
        r->a = ABSI16(r, 0x0001u, r->y) & 0x00FFu;
        if (r->a == 0) {
            SOE_AT(0xB1C9);
            r->db = caller_db;
            soe_nz8(r, caller_db);
            return;
        }
        SOE_AT(0xB198);
        soe_cmp16(r, r->a, 0x0055u);
        if (r->a != 0x0055u) {
            SOE_AT(0xB19D);
            soe_cmp16(r, r->a, 0x0075u);
            if (r->a != 0x0075u) {
                goto at_B1C6;
            }
        }
        SOE_AT(0xB1A2);
        r->a = ABSI16(r, 0x0002u, r->y) & 0x00FFu;
        if (r->a == 0) {
            SOE_AT(0xB1C9);
            r->db = caller_db;
            soe_nz8(r, caller_db);
            return;
        }
        SOE_AT(0xB1AA);
        soe_cmp16(r, r->a, 0x0043u);
        if (r->a != 0x0043u) {
            SOE_AT(0xB1AF);
            soe_cmp16(r, r->a, 0x0063u);
            if (r->a != 0x0063u) {
                goto at_B1C6;
            }
        }
        SOE_AT(0xB1B4);
        r->a = ABSI16(r, 0x0003u, r->y) & 0x00FFu;
        if (r->a == 0) {
            SOE_AT(0xB1C9);
            r->db = caller_db;
            soe_nz8(r, caller_db);
            return;
        }
        SOE_AT(0xB1BC);
        soe_cmp16(r, r->a, 0x004Bu);
        if (r->a == 0x004Bu) {
            SOE_AT(0xB1CB);
            r->db = caller_db;
            r->a = 0x0020u | RAM16(ROOM_TRANSITION_MODE_ADDR);
            RAM16(ROOM_TRANSITION_MODE_ADDR) = r->a;
            soe_nz16(r, r->a);
            return;
        }
        SOE_AT(0xB1C1);
        soe_cmp16(r, r->a, 0x006Bu);
        if (r->a == 0x006Bu) {
            SOE_AT(0xB1CB);
            r->db = caller_db;
            r->a = 0x0020u | RAM16(ROOM_TRANSITION_MODE_ADDR);
            RAM16(ROOM_TRANSITION_MODE_ADDR) = r->a;
            soe_nz16(r, r->a);
            return;
        }
    at_B1C6:
        SOE_AT(0xB1C6);
        r->y++;
        soe_nz16(r, r->y);
    }
}
