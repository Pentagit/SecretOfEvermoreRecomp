/*
 * $8E:9D5E call_bead_camellia_spells, RTS, 16-bit A, 16-bit X and Y.
 * Call Bead: Camellia's spells ring.
 *
 * Fills `RING_CALL_BEAD_SPELLS` with Camellia's spells: Shock Wave, Shield, Plague, Hypnotize.
 *
 * Drafted from the asm by tools/c-to-rom/draft.mts; the description is the knowledge entry's (confirmed).
 */
#include "soe.h"
#include "soe_ram.h"

SOE_BIND(call_bead_camellia_spells, 0x8E9D5E, RTS)
{
    SOE_AT(0x9D5E);
    ABS16(r, RING_CALL_BEAD_SPELLS_COUNT_ADDR) = 4u;
    ABS16(r, RING_CALL_BEAD_SPELLS_ITEMS_ADDR) = 0x010Au;
    ABS16(r, RING_CALL_BEAD_SPELLS_ITEMS_ADDR + 2u) = 0x010Cu;
    ABS16(r, RING_CALL_BEAD_SPELLS_ITEMS_ADDR + 4u) = 0x010Eu;
    ABS16(r, RING_CALL_BEAD_SPELLS_ITEMS_ADDR + 6u) = 0x0110u;
    r->a = ABS16(r, RING_CALL_BEAD_SPELLS_CURSOR_ADDR);
    soe_cmp16(r, r->a, 4u);
    if ((int16_t)(r->a - 4u) < 0) {
        SOE_AT(0x9D88);
        return;
    }
    SOE_AT(0x9D84);
    ABS16(r, RING_CALL_BEAD_SPELLS_CURSOR_ADDR) = r->d;
    r->a = r->d;
    soe_nz16(r, r->a);
    SOE_AT(0x9D88);
}
