/*
 * $91:9F1D alchemy_restore_secondary_target_from_15d4, RTS, 16-bit A, 16-bit X and Y.
 * Restore secondary target entity index from global stash $15D4.
 *
 * Restores secondary target entity index from `$15D4` back into `+$30,Y`, clears stash `$15D4`, and advances script PC
 * `+$14,Y` by 2 bytes.
 *
 * Drafted from the asm by tools/c-to-rom/draft.mts; the description is the knowledge entry's (confirmed).
 */
#include "soe.h"
#include "soe_ram.h"

SOE_BIND(alchemy_restore_secondary_target_from_15d4, 0x919F1D, RTS)
{
    SOE_AT(0x9F1D);
    r->a = ABS16(r, BG_TILEMAP_UPLOAD_ALIGN_PAD_ADDR);
    if (r->a == 0) {
        SOE_AT(0x9F29);
        r->a = (uint16_t)(ABSI16(r, 0x0014u, r->y) + 2u);
        ABSI16(r, 0x0014u, r->y) = r->a;
        soe_nz16(r, r->a);
        soe_carry(r, true);
        return;
    }
    SOE_AT(0x9F22);
    ABSI16(r, 0x0030u, r->y) = r->a;
    ABS16(r, BG_TILEMAP_UPLOAD_ALIGN_PAD_ADDR) = r->d;
    SOE_AT(0x9F29);
    r->a = (uint16_t)(ABSI16(r, 0x0014u, r->y) + 2u);
    ABSI16(r, 0x0014u, r->y) = r->a;
    soe_nz16(r, r->a);
    soe_carry(r, true);
}
