/*
 * $8E:8D05 call_bead_callers, RTS, 16-bit A, 16-bit X and Y.
 * Call Bead: build the callers ring and switch to it.
 *
 * Using the Call Bead: fills `RING_CALL_BEAD_CALLERS` (Fire Eyes always; Horace, Camellia and Sidney by progress flags
 * `$225C` bit 7, `$225D` bits 0 and 1) and switches to the callers flow.
 *
 * Drafted from the asm by tools/c-to-rom/draft.mts; the description is the knowledge entry's (confirmed).
 */
#include "soe.h"
#include "soe_ram.h"

void joypad_acknowledge_or_clear_buttons_bind(soe_regs r);   /* $80:8597 */

SOE_BIND(call_bead_callers, 0x8E8D05, RTS)
{
    SOE_AT(0x8D05);
    joypad_acknowledge_or_clear_buttons_bind(soe_pass(r));
    ABS16(r, RING_CALL_BEAD_CALLERS_COUNT_ADDR) = 1u;
    ABS16(r, RING_CALL_BEAD_CALLERS_ITEMS_ADDR) = 0x00F0u;
    r->a = RAM16(ALCHEMY_KNOWN_FLAGS_4_ADDR);
    r->x = 2u;
    if ((r->a & 0x0080u) != 0) {
        SOE_AT(0x8D21);
        ABS16(r, RING_CALL_BEAD_CALLERS_COUNT_ADDR)++;
        ABSI16(r, RING_CALL_BEAD_CALLERS_ITEMS_ADDR, r->x) = 0x00F2u;
        r->x += 2u;
    }
    SOE_AT(0x8D2C);
    r->a = RAM16(SHOP_MENU_OPTION_FLAGS_ADDR);
    if ((r->a & 1u) != 0) {
        SOE_AT(0x8D35);
        ABS16(r, RING_CALL_BEAD_CALLERS_COUNT_ADDR)++;
        ABSI16(r, RING_CALL_BEAD_CALLERS_ITEMS_ADDR, r->x) = 0x00F4u;
        r->x += 2u;
    }
    SOE_AT(0x8D40);
    r->a = RAM16(SHOP_MENU_OPTION_FLAGS_ADDR);
    if ((r->a & 2u) != 0) {
        SOE_AT(0x8D49);
        ABS16(r, RING_CALL_BEAD_CALLERS_COUNT_ADDR)++;
        ABSI16(r, RING_CALL_BEAD_CALLERS_ITEMS_ADDR, r->x) = 0x00F6u;
    }
    SOE_AT(0x8D52);
    r->a = ABS16(r, RING_CALL_BEAD_CALLERS_CURSOR_ADDR);
    if ((int16_t)(r->a - ABS16(r, RING_CALL_BEAD_CALLERS_COUNT_ADDR)) >= 0) {
        SOE_AT(0x8D5A);
        ABS16(r, RING_CALL_BEAD_CALLERS_CURSOR_ADDR) = 0u;
    }
    SOE_AT(0x8D5D);
    r->y = DP16(r, 0x97u);
    DP16(r, 0x97u) = 0x99B0u;
    r->a = 8u;
    r->x = 0u;
    soe_nz16(r, r->a);
    soe_carry(r, true);
}
