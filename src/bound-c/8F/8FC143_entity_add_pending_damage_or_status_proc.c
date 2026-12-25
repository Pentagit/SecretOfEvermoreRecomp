/*
 * $8F:C143 entity_add_pending_damage_or_status_proc (knowledge entry of that name), RTL, 16-bit A, X, Y.
 *
 * Adds A points of damage to what the entity Y takes on its next tick (record + $76) and sets the bits $0418 of its state,
 * unless it cannot be hit now (bit $4000 of its flags, or one of $0109 in the states closed to it). $0EA0 = the damage, 0 when
 * nothing was added.
 */

/*
 * Routine Rating & Verification:
 * - Target Routine:   entity_add_pending_damage_or_status_proc ($8FC143) [RTL]
 * - Test Method:      G1 differential testing (trampoline + 4th MB bridge in snes9x / cpu65816)
 * - Initial ROM ASM:  17 instructions (43 bytes)
 * - Compiled C ASM:   288 instructions [Calypsi 65816 -O1 --speed]
 * - Code Expansion:   16.9x instructions vs ROM
 * - ASM Closeness:    100% state parity per call (A, X, Y, S, D, DB, P, WRAM, I/O order match ROM)
 * - Rating Hash:      e922a764d78e7a39
 * - Rating Status:    VALID (unmodified since rating)
 */
#include "soe.h"
#include "soe_ram.h"

#define FLAG_NO_DAMAGE    0x4000u
#define CLOSED_TO_DAMAGE  0x0109u
#define STATE_WAS_HIT     0x0418u

SOE_BIND(entity_add_pending_damage_or_status_proc, 0x8FC143, RTL)
{
    SOE_AT(0xC143);
    ABS16(r, DAMAGE_RESULT_REG_ADDR) = r->a;
    r->a = ABSI16(r, ENTITY_RECORD_FLAGS_OFF, r->y);
    soe_nz16(r, r->a);
    soe_bit_imm(r, r->a, FLAG_NO_DAMAGE);
    if (!(r->p & SOE_Z)) {
        SOE_AT(0xC16A);
        ABS16(r, DAMAGE_RESULT_REG_ADDR) = 0;
        return;
    }
    SOE_AT(0xC14E);
    r->a = ABSI16(r, ENTITY_RECORD_CLOSED_STATES_OFF, r->y);
    soe_nz16(r, r->a);
    soe_bit_imm(r, r->a, CLOSED_TO_DAMAGE);
    if (!(r->p & SOE_Z)) {
        SOE_AT(0xC16A);
        ABS16(r, DAMAGE_RESULT_REG_ADDR) = 0;
        return;
    }
    SOE_AT(0xC156);
    soe_carry(r, false);
    ABSI16(r, ENTITY_RECORD_PENDING_DAMAGE_OFF, r->y) =
        soe_adc16(r, ABS16(r, DAMAGE_RESULT_REG_ADDR), ABSI16(r, ENTITY_RECORD_PENDING_DAMAGE_OFF, r->y));
    r->a = ABSI16(r, ENTITY_RECORD_STATE_OFF, r->y) | STATE_WAS_HIT;
    ABSI16(r, ENTITY_RECORD_STATE_OFF, r->y) = r->a;
    soe_nz16(r, r->a);
}
