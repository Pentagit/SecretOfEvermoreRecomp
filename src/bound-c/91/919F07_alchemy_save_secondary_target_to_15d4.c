/*
 * $91:9F07 alchemy_save_secondary_target_to_15d4, RTS, 16-bit A, 16-bit X and Y.
 * Save secondary target entity index into global stash $15D4.
 *
 * Saves secondary target entity index from `+$30,Y` into global stash register `$15D4`, clears `+$30,Y`, and advances
 * script PC `+$14,Y` by 2 bytes.
 *
 * Drafted from the asm by tools/c-to-rom/draft.mts; the description is the knowledge entry's (confirmed).
 */
#include "soe.h"
#include "soe_ram.h"

SOE_BIND(alchemy_save_secondary_target_to_15d4, 0x919F07, RTS)
{
    SOE_AT(0x9F07);
    r->a = ABSI16(r, 0x0030u, r->y);
    if (r->a == 0) {
        SOE_AT(0x9F13);
        r->a = (uint16_t)(ABSI16(r, 0x0014u, r->y) + 2u);
        ABSI16(r, 0x0014u, r->y) = r->a;
        soe_nz16(r, r->a);
        soe_carry(r, true);
        return;
    }
    SOE_AT(0x9F0C);
    ABS16(r, BG_TILEMAP_UPLOAD_ALIGN_PAD_ADDR) = r->a;
    ABSI16(r, 0x0030u, r->y) = r->d;
    SOE_AT(0x9F13);
    r->a = (uint16_t)(ABSI16(r, 0x0014u, r->y) + 2u);
    ABSI16(r, 0x0014u, r->y) = r->a;
    soe_nz16(r, r->a);
    soe_carry(r, true);
}
