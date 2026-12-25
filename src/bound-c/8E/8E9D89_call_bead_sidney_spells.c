/*
 * $8E:9D89 call_bead_sidney_spells, RTS, 16-bit A, 16-bit X and Y.
 * Call Bead: Sidney's spells ring.
 *
 * Fills `RING_CALL_BEAD_SPELLS` with Sidney's spells: Disrupt, Restore, Electra-Bolt.
 *
 * Drafted from the asm by tools/c-to-rom/draft.mts; the description is the knowledge entry's (confirmed).
 */
#include "soe.h"
#include "soe_ram.h"

SOE_BIND(call_bead_sidney_spells, 0x8E9D89, RTS)
{
    SOE_AT(0x9D89);
    ABS16(r, RING_CALL_BEAD_SPELLS_COUNT_ADDR) = 3u;
    ABS16(r, RING_CALL_BEAD_SPELLS_ITEMS_ADDR) = 0x0116u;
    ABS16(r, RING_CALL_BEAD_SPELLS_ITEMS_ADDR + 2u) = 0x0112u;
    ABS16(r, RING_CALL_BEAD_SPELLS_ITEMS_ADDR + 4u) = 0x0114u;
    r->a = ABS16(r, RING_CALL_BEAD_SPELLS_CURSOR_ADDR);
    soe_cmp16(r, r->a, 3u);
    if ((int16_t)(r->a - 3u) < 0) {
        SOE_AT(0x9DAD);
        return;
    }
    SOE_AT(0x9DA9);
    ABS16(r, RING_CALL_BEAD_SPELLS_CURSOR_ADDR) = r->d;
    r->a = r->d;
    soe_nz16(r, r->a);
    SOE_AT(0x9DAD);
}
