/*
 * $90:C9B2 entity_status_flags_clear_and_restore_palette, RTL, 16-bit A, 16-bit X and Y.
 * Clear entity status effect bitmask and restore default sprite palette.
 *
 * Clears status effect bitmask from entity flags at `+$9A,X`. If all status flags cleared, resets status sub-state
 * `+$9E,X`, compares entity against Boy `$0F3E`, and restores default 32-byte sprite palette from `$90:0000 + $0A2F`
 * (Boy) or `+$0A79` (Dog) into staging buffer `$088A` or `$08AA`.
 *
 * Drafted from the asm by tools/c-to-rom/draft.mts; the description is the knowledge entry's (confirmed).
 */
#include "soe.h"
#include "soe_ram.h"

SOE_BIND(entity_status_flags_clear_and_restore_palette, 0x90C9B2, RTL)
{
    SOE_AT(0xC9B2);
    DP16(r, 0x16u) = r->a ^ 0xFFFFu;
    r->a = ABSI16(r, 0x009Au, r->x) & DP16(r, 0x16u);
    ABSI16(r, 0x009Au, r->x) = r->a;
    soe_nz16(r, r->a);
    soe_carry(r, true);
    if (r->a != 0) {
        SOE_AT(0xC9FB);
        return;
    }
    SOE_AT(0xC9C4);
    ABSI16(r, 0x009Eu, r->x) = r->d;
    r->a = r->d;
    soe_cmp16(r, r->x, ABS16(r, ENTITY_PTR_BOY_ADDR));
    if (r->x == ABS16(r, ENTITY_PTR_BOY_ADDR)) {
        SOE_AT(0xC9E5);
        r->x = ABS16(r, BOY_STATS_ADDR + 9u);
        SOE_LOAD(0xC9E5, r->x);
        r->y = 0u;
        soe_nz16(r, r->y);
        for (;;) {
            SOE_AT_LOOP(0xC9EB, r);
            r->a = LONG16(0x900000u + r->x);
            ABSI16(r, BOY_PALETTE_BUFFER_ADDR, r->y) = r->a;
            r->y += 2u;
            r->x += 2u;
            soe_cmp16(r, r->y, 0x0020u);
            if (r->y == 0x0020u) {
                SOE_AT(0xC9FB);
                return;
            }
        }
    } else {
        SOE_AT(0xC9CD);
        r->x = ABS16(r, DOG_STATS_ADDR + 9u);
        SOE_LOAD(0xC9CD, r->x);
        r->y = 0u;
        soe_nz16(r, r->y);
        do {
            SOE_AT_LOOP(0xC9D3, r);
            r->a = LONG16(0x900000u + r->x);
            ABSI16(r, DOG_PALETTE_BUFFER_ADDR, r->y) = r->a;
            r->y += 2u;
            r->x += 2u;
            soe_cmp16(r, r->y, 0x0020u);
        } while (r->y != 0x0020u);
        SOE_AT(0xC9E3);
        SOE_AT(0xC9FB);
    }
}
