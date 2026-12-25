/*
 * $91:C65B alchemy_release_target_chain_palettes, RTS, 16-bit A, 16-bit X and Y.
 * Release CGRAM palette allocations across linked target entity chain.
 *
 * Advances script PC `+$14,Y` by 2 bytes. Iterates through linked target entities at `+$2E,X` releasing CGRAM palette
 * allocation for each entity via `func_90CDDC` (`$90:CDDC`).
 *
 * Drafted from the asm by tools/c-to-rom/draft.mts; the description is the knowledge entry's (confirmed).
 */
#include "soe.h"
#include "soe_ram.h"

void entity_apply_palette_slot_bind(soe_regs r);   /* $90:CDDC */

SOE_ENTRY_DB(alchemy_release_target_chain_palettes, 0x90CDDC)

SOE_BIND(alchemy_release_target_chain_palettes, 0x91C65B, RTS)
{
    uint16_t saved_y;

    SOE_AT(0xC65B);
    r->a = ABSI16(r, 0x0014u, r->y);
    r->a += 2u;
    ABSI16(r, 0x0014u, r->y) = r->a;
    saved_y = r->y;
    r->x = r->y;
    soe_nz16(r, r->x);
    for (;;) {
        SOE_AT_LOOP(0xC66E, r);
        r->y = ABSI16(r, 0x002Eu, r->x);
        soe_nz16(r, r->y);
        if (r->y != 0) {
            SOE_AT(0xC668);
            entity_apply_palette_slot_bind(soe_pass(r));
            r->x += 2u;
            soe_nz16(r, r->x);
        } else {
            SOE_AT(0xC673);
            r->y = saved_y;
            soe_nz16(r, r->y);
            soe_carry(r, false);
            return;
        }
    }
}
