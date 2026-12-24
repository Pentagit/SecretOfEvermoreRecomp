/*
 * $8E:9D10 call_bead_horace_spells, RTS, 16-bit A, 16-bit X and Y.
 * Call Bead: Horace's spells ring.
 *
 * Fills `RING_CALL_BEAD_SPELLS` with Horace's spells: Time Warp, First Aid, Confound, then Regenerate if `$22DB` bit 7
 * and Aura if bit 6.
 *
 * Drafted from the asm by tools/c-to-rom/draft.mts; the description is the knowledge entry's (confirmed).
 */
#include "soe.h"
#include "soe_ram.h"

SOE_BIND(call_bead_horace_spells, 0x8E9D10, RTS)
{
    SOE_AT(0x9D10);
    ABS16(r, RING_CALL_BEAD_SPELLS_COUNT_ADDR) = 3u;
    ABS16(r, RING_CALL_BEAD_SPELLS_ITEMS_ADDR) = 0x0100u;
    ABS16(r, RING_CALL_BEAD_SPELLS_ITEMS_ADDR + 2u) = 0x0102u;
    ABS16(r, RING_CALL_BEAD_SPELLS_ITEMS_ADDR + 4u) = 0x0104u;
    r->a = RAM16(WEAPONS_OWNED_FLAGS_1_ADDR);
    r->x = 6u;
    if ((r->a & 0x0080u) != 0) {
        SOE_AT(0x9D34);
        ABS16(r, RING_CALL_BEAD_SPELLS_ITEMS_ADDR + 6u) = 0x0106u;
        ABS16(r, RING_CALL_BEAD_SPELLS_COUNT_ADDR)++;
        r->x += 2u;
    }
    SOE_AT(0x9D3F);
    r->a = RAM16(WEAPONS_OWNED_FLAGS_1_ADDR);
    if ((r->a & 0x0040u) != 0) {
        SOE_AT(0x9D48);
        ABSI16(r, RING_CALL_BEAD_SPELLS_ITEMS_ADDR, r->x) = 0x0108u;
        ABS16(r, RING_CALL_BEAD_SPELLS_COUNT_ADDR)++;
    }
    SOE_AT(0x9D51);
    r->a = ABS16(r, RING_CALL_BEAD_SPELLS_CURSOR_ADDR);
    soe_cmp16(r, r->a, ABS16(r, RING_CALL_BEAD_SPELLS_COUNT_ADDR));
    if ((int16_t)(r->a - ABS16(r, RING_CALL_BEAD_SPELLS_COUNT_ADDR)) < 0) {
        SOE_AT(0x9D5D);
        return;
    }
    SOE_AT(0x9D59);
    ABS16(r, RING_CALL_BEAD_SPELLS_CURSOR_ADDR) = r->d;
    r->a = r->d;
    soe_nz16(r, r->a);
    SOE_AT(0x9D5D);
}
