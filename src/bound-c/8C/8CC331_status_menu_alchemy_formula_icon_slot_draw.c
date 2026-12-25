/*
 * $8C:C331 status_menu_alchemy_formula_icon_slot_draw, RTS, 16-bit A, 16-bit X and Y.
 * Draws the named items list's icons (charms, key items).
 *
 * Draws an icon for each named item held, in the list's order and layout. The name (formula icons) is a misreading: the
 * loop reads the named items' tables, not the formulas'.
 *
 * Drafted from the asm by tools/c-to-rom/draft.mts; the description is the knowledge entry's (confirmed).
 */
#include "soe.h"
#include "soe_ram.h"

SOE_ENTRY_DB(status_menu_alchemy_formula_icon_slot_draw, 0x809033)

SOE_BIND(status_menu_alchemy_formula_icon_slot_draw, 0x8CC331, RTS)
{
    uint16_t saved_x;

    SOE_AT(0xC331);
    DP16(r, 0x02u) = 0x001Cu;
    DP16(r, 0x04u) = 0x0030u;
    r->a = 0x0030u;
    r->x = 0u;
    soe_nz16(r, r->a);
    do {
        SOE_AT_LOOP(0xC33E, r);
        saved_x = r->x;
        SOE_PUSH(0xC33E, saved_x);
        DP16(r, 0x12u) = ROM16(0x8CBBD8u + r->x);
        r->x = ROM16(0x8CBBB0u + r->x);
        SOE_LOAD(0xC349, r->x);
        r->a = RAM16(r->x) & DP16(r, 0x12u);
        if (r->a != 0) {
            SOE_AT(0xC352);
            soe_carry(r, false);
            r->a = soe_adc16(r, saved_x >> 1, saved_x);
            r->x = r->a;
            SOE_LOAD(0xC358, r->x);
            DP16(r, 0x26u) = ROM16(0xC45A12u + r->x);
            DP16(r, 0x27u) = ROM16(0xC45A13u + r->x);
            DP16(r, 0x06u) = 0x0030u;
            r->a = 0x0030u;
            soe_nz16(r, r->a);
            soe_call_rtl(0x809033u, r);   /* direct_sprite_draw_oam */
            r->a = 0x0090u ^ DP16(r, 0x02u);
            DP16(r, 0x02u) = r->a;
            if (r->a != 0x008Cu) {
                SOE_AT(0xC37A);
                soe_carry(r, false);
                r->a = soe_adc16(r, DP16(r, 0x04u), 0x000Du);
                DP16(r, 0x04u) = r->a;
            }
        }
        SOE_AT(0xC382);
        r->x = (uint16_t)(saved_x + 2u);
        soe_cmp16(r, r->x, 0x0028u);
    } while (r->x != 0x0028u);
    SOE_AT(0xC38A);
}
