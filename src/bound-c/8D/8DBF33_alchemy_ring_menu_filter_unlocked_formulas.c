/*
 * $8D:BF33 alchemy_ring_menu_filter_unlocked_formulas, RTL, 16-bit A, 16-bit X and Y.
 * Filter learned alchemy formulas and populate ring menu slots.
 *
 * Filters learned alchemy formulas for display on the ring menu. Scans formula catalog `$C4:5C3B,X` against unlock
 * bitmasks `$C4:5C81,X` and WRAM flags; writes available formula IDs to ring menu buffer `$7E:0D1D,Y`.
 *
 * Drafted from the asm by tools/c-to-rom/draft.mts; the description is the knowledge entry's (confirmed).
 */
#include "soe.h"
#include "soe_ram.h"

SOE_OWN_DB(alchemy_ring_menu_filter_unlocked_formulas)

SOE_BIND(alchemy_ring_menu_filter_unlocked_formulas, 0x8DBF33, RTL)
{
    uint8_t caller_db;

    SOE_AT(0xBF33);
    caller_db = r->db;
    r->db = 0x7Eu;
    RAM16(ALCHEMY_MENU_SELECTED_SPELL_INDEX_ADDR) = 0u;
    r->x = 0u;
    r->y = 0u;
    soe_nz16(r, r->x);
    do {
        SOE_AT_LOOP(0xBF42, r);
        DP16(r, 0x12u) = ROM16(0xC45C3Bu + r->x);
        r->a = RAM16(DP16(r, 0x12u)) & ROM16(0xC45C81u + r->x);
        if (r->a != 0) {
            SOE_AT(0xBF50);
            RAM16(ALCHEMY_MENU_SPELL_IDS_BUF_ADDR + r->y) = r->x;
            r->a = r->x;
            if (r->x == RAM16(PRESELECT_ALCHEMY_ADDR)) {
                SOE_AT(0xBF59);
                RAM16(ALCHEMY_MENU_SELECTED_SPELL_INDEX_ADDR) = r->y;
                r->a = r->y;
            }
            SOE_AT(0xBF5D);
            r->y += 2u;
        }
        SOE_AT(0xBF5F);
        r->x += 2u;
        soe_cmp16(r, r->x, 0x0046u);
    } while (r->x != 0x0046u);
    SOE_AT(0xBF66);
    RAM16(ALCHEMY_MENU_SPELL_IDS_BUF_ADDR + r->y) = 0xFFFFu;
    r->db = caller_db;
    ABS16(r, ALCHEMY_MENU_SCROLL_OFFSET_ADDR) = r->y;
    r->a = 0xFFFFu;
    soe_nz8(r, caller_db);
}
