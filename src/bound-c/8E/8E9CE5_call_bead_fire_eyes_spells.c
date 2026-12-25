/*
 * $8E:9CE5 call_bead_fire_eyes_spells, RTS, 16-bit A, 16-bit X and Y.
 * Call Bead: Fire Eyes's spells ring.
 *
 * Fills `RING_CALL_BEAD_SPELLS` with Fire Eyes's spells: Flare, Heat Wave, Storm, Life Spark.
 *
 * Drafted from the asm by tools/c-to-rom/draft.mts; the description is the knowledge entry's (confirmed).
 */
#include "soe.h"
#include "soe_ram.h"

SOE_BIND(call_bead_fire_eyes_spells, 0x8E9CE5, RTS)
{
    SOE_AT(0x9CE5);
    ABS16(r, RING_CALL_BEAD_SPELLS_COUNT_ADDR) = 4u;
    ABS16(r, RING_CALL_BEAD_SPELLS_ITEMS_ADDR) = 0x00F8u;
    ABS16(r, RING_CALL_BEAD_SPELLS_ITEMS_ADDR + 2u) = 0x00FAu;
    ABS16(r, RING_CALL_BEAD_SPELLS_ITEMS_ADDR + 4u) = 0x00FCu;
    ABS16(r, RING_CALL_BEAD_SPELLS_ITEMS_ADDR + 6u) = 0x00FEu;
    r->a = ABS16(r, RING_CALL_BEAD_SPELLS_CURSOR_ADDR);
    soe_cmp16(r, r->a, 4u);
    if ((int16_t)(r->a - 4u) < 0) {
        SOE_AT(0x9D0F);
        return;
    }
    SOE_AT(0x9D0B);
    ABS16(r, RING_CALL_BEAD_SPELLS_CURSOR_ADDR) = r->d;
    r->a = r->d;
    soe_nz16(r, r->a);
    SOE_AT(0x9D0F);
}
