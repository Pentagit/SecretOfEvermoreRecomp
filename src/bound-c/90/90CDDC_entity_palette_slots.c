/*
 * $90:CDDC entity_apply_palette_slot, RTL, $90:CE15 palette_slot_assign_to_entity, RTL, both 16-bit A, X, Y, and $90:CED6
 * entity_restore_stolen_palette_slot_4, RTS, 8-bit A (knowledge entries of those names).
 *
 * An entity record has its palette slot three times: + $0C as drawn, + $74 as it should be and + $75 as it was before
 * something borrowed the slot. Slots 12 and 14 are the Boy's and the Dog's own.
 *   $CDDC  gives entity Y its old slot back; for 12 and 14 the character's palette ($0A2F, $0A79) is loaded again as well;
 *   $CE15  gives entity Y the slot in A;
 *   $CED6  gives everyone in the list from Y on (record + $5E = the next) whose slot is the borrowed 4 its old one back.
 */

/*
 * Routine Rating & Verification:
 * - Target Routine:   entity_apply_palette_slot ($90CDDC) [RTL]
 * - Test Method:      G1 differential testing (trampoline + 4th MB bridge in snes9x / cpu65816)
 * - Initial ROM ASM:  29 instructions (57 bytes)
 * - Compiled C ASM:   438 instructions [Calypsi 65816 -O1 --speed]
 * - Code Expansion:   15.1x instructions vs ROM
 * - ASM Closeness:    100% state parity per call (A, X, Y, S, D, DB, P, WRAM, I/O order match ROM)
 * - Rating Hash:      e7199ba1367bf738
 * - Rating Status:    VALID (unmodified since rating)
 */
#include "soe.h"
#include "soe_ram.h"

#define OWN_SLOT          0x74u
#define SLOT_BEFORE       0x75u
#define BOY_SLOT          0x000Cu
#define DOG_SLOT          0x000Eu
#define BORROWED_SLOT     0x04
#define PALETTE_IN_SLOT   0x1278u   /* by slot (even numbers): the palette loaded there */
#define BOY_OWN_PALETTE       0x0A2Fu
#define DOG_OWN_PALETTE       0x0A79u

/** A character's palette into slot X = A ($90:CF3A), X and Y kept. */
static void load_character(soe_regs r, uint16_t palette)
{
    uint16_t x = r->x, y = r->y;

    r->x = r->a;
    r->a = ABS16(r, palette);
    ABSI16(r, PALETTE_IN_SLOT, r->x) = r->a;
    soe_nz16(r, r->a);
    soe_call_rtl(0x90CF3Au, r);                             /* load_sprite_palette */
    r->y = y;
    r->x = x;
    soe_nz16(r, x);                                         /* PLX */
}

SOE_BIND(entity_apply_palette_slot, 0x90CDDC, RTL)
{
    uint8_t slot;

    SOE_AT(0xCDDC);
    slot = ABSI8(r, SLOT_BEFORE, r->y);
    r->a = (uint16_t)((r->d & 0xFF00) | slot);              /* TDC, then an 8-bit load */
    ABSI8(r, ENTITY_RECORD_PALETTE_SLOT_OFF, r->y) = slot;
    ABSI8(r, OWN_SLOT, r->y) = slot;
    soe_cmp16(r, r->a, BOY_SLOT);
    if (r->p & SOE_Z) { SOE_AT(0xCDF5); load_character(r, BOY_OWN_PALETTE); return; }
    SOE_AT(0xCDEF);
    soe_cmp16(r, r->a, DOG_SLOT);
    if (r->p & SOE_Z) { SOE_AT(0xCE05); load_character(r, DOG_OWN_PALETTE); }
}

SOE_BIND(palette_slot_assign_to_entity, 0x90CE15, RTL)
{
    SOE_AT(0xCE15);
    ABSI8(r, ENTITY_RECORD_PALETTE_SLOT_OFF, r->y) = SOE_A8(r);
    ABSI8(r, OWN_SLOT, r->y) = SOE_A8(r);
    r->p &= (uint8_t)~(SOE_M | SOE_X);
}

SOE_BIND(entity_restore_stolen_palette_slot_4, 0x90CED6, RTS)
{
    do {
        SOE_AT_LOOP(0xCED6, r);
        soe_set_a8(r, ABSI8(r, OWN_SLOT, r->y));
        soe_cmp8(r, SOE_A8(r), BORROWED_SLOT);
        if (r->p & SOE_Z) {
            SOE_AT(0xCEDD);
            soe_set_a8(r, ABSI8(r, SLOT_BEFORE, r->y));
            ABSI8(r, OWN_SLOT, r->y) = SOE_A8(r);
            ABSI8(r, ENTITY_RECORD_PALETTE_SLOT_OFF, r->y) = SOE_A8(r);
        } else {
            SOE_AT(0xCEE6);
        }
        r->x = ABSI16(r, ENTITY_RECORD_NEXT_OFF, r->y);
        r->y = r->x;
        soe_nz16(r, r->y);
    } while (r->y != 0);
    SOE_AT(0xCEEC);
}
