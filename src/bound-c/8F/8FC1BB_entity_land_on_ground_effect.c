/*
 * $8F:C1BB entity_land_on_ground_effect, RTL, 16-bit A, 16-bit X and Y.
 * Entity ground touchdown and landing effect handler.
 *
 * Handles an entity touching down onto solid ground at the end of a fall or leap. Clears in-air status bit `$0040` on
 * entity flag word `+$12,Y`. If the entity is alive (`+$2A,Y > 0`) and grounded, queries table `$8E:0048` by monster
 * type `+$60,Y` to play an entity-specific landing sound/effect, or plays default ground touchdown sound `$017F` via
 * `$90:D858`.
 *
 * Drafted from the asm by tools/c-to-rom/draft.mts; the description is the knowledge entry's (confirmed).
 */
#include "soe.h"
#include "soe_ram.h"

void entity_set_flag_0040_bind(soe_regs r);   /* $90:811B */

SOE_ENTRY_DB(entity_land_on_ground_effect, 0x90811B, 0x90D858)

SOE_BIND(entity_land_on_ground_effect, 0x8FC1BB, RTL)
{
    SOE_AT(0xC1BB);
    r->y = DP16(r, 0x4Cu);
    ABSI16(r, 0x0012u, r->y) &= 0xFFBFu;
    r->a = ABSI16(r, 0x0016u, r->y);
    r->p = (uint8_t)((r->p & ~SOE_N) | ((int16_t)r->a < 0 ? SOE_N : 0));
    soe_bit_imm(r, r->a, 1u);
    if ((r->a & 1u) != 0) {
        SOE_AT(0xC1EF);
        return;
    }
    SOE_AT(0xC1CE);
    r->a = ABSI16(r, 0x002Au, r->y);
    soe_nz16(r, r->a);
    if (r->a == 0) {
        SOE_AT(0xC1EF);
        return;
    }
    SOE_AT(0xC1D3);
    r->x = ABSI16(r, 0x0060u, r->y);
    SOE_LOAD(0xC1D3, r->x);
    r->a = LONG16(0x8E0048u + r->x);
    if (r->a == 0) {
        SOE_AT(0xC1E5);
        r->a = 0xFFFFu;
        r->x = 0x017Fu;
        soe_nz16(r, r->x);
        soe_call_rtl(0x90D858u, r);   /* combat_damage_popup_number_enqueue */
        SOE_AT(0xC1EF);
        return;
    }
    SOE_AT(0xC1DC);
    ABSI16(r, 0x0078u, r->y) = r->d;
    r->x = r->a;
    r->a = r->d;
    soe_nz16(r, r->a);
    entity_set_flag_0040_bind(soe_pass(r));
}
