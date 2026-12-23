/*
 * Alchemy effect slots ($7E:3364, 8 of 64 bytes), 16-bit A, X, Y: small routines and opcodes that keep one going (knowledge
 * entries of these names). A slot's word + $14 is its script position in bank $91, 0 = free; + $12 where the script started.
 *   $91:973E alchemy_effect_slot_set_timer, RTL    starts effect X in slot Y: both words from the table $91:80A6;
 *   $91:9759 alloc_anim_alchemy_slot, RTL          Y = the first free slot, 0 when all are taken;
 *   $91:9B5C alchemy_effect_slot_deactivate, RTS   the opcode that ends an effect: position 0, C = 0 (no next opcode now).
 */

/*
 * Routine Rating & Verification:
 * - Target Routine:   alchemy_effect_slot_set_timer ($91973E) [RTL]
 * - Test Method:      G1 differential testing (trampoline + 4th MB bridge in snes9x / cpu65816)
 * - Initial ROM ASM:  9 instructions (18 bytes)
 * - Compiled C ASM:   219 instructions [Calypsi 65816 -O1 --speed]
 * - Code Expansion:   24.3x instructions vs ROM
 * - ASM Closeness:    100% state parity per call (A, X, Y, S, D, DB, P, WRAM, I/O order match ROM)
 * - Rating Hash:      66e2b52fda8744d3
 * - Rating Status:    VALID (unmodified since rating)
 */
#include "soe.h"

#define SLOTS          0x3364u
#define SLOTS_END      0x3564u
#define SLOT_BYTES     0x0040u
#define SLOT_START     0x12u
#define SLOT_POSITION  0x14u
#define EFFECT_SCRIPTS 0x9180A6u

SOE_BIND(alchemy_effect_slot_set_timer, 0x91973E, RTL)
{
    SOE_AT(0x973E);
    r->a = ROM16(EFFECT_SCRIPTS + r->x);
    LONG16(0x7E0000u + SLOT_START + r->y) = r->a;           /* DB = $7E, its own */
    LONG16(0x7E0000u + SLOT_POSITION + r->y) = r->a;
    soe_nz8(r, r->db);                                      /* PLB: the caller's DB */
}

SOE_BIND(alloc_anim_alchemy_slot, 0x919759, RTL)
{
    SOE_AT(0x9759);
    r->y = SLOTS;
    for (;;) {
        SOE_AT(0x9762);
        r->a = RAM16(SLOT_POSITION + r->y);
        if (r->a == 0) { SOE_AT(0x9775); break; }
        SOE_AT(0x9767);
        soe_carry(r, false);
        r->a = soe_adc16(r, r->y, SLOT_BYTES);
        r->y = r->a;
        soe_cmp16(r, r->a, SLOTS_END);
        if (!(r->p & SOE_N)) { SOE_AT(0x9772); r->y = 0; break; }
    }
    soe_nz8(r, r->db);                                      /* PLB */
}

SOE_BIND(alchemy_effect_slot_deactivate, 0x919B5C, RTS)
{
    SOE_AT(0x9B5C);
    r->a = r->d;                                            /* TDC: 0 */
    soe_nz16(r, r->a);
    ABSI16(r, SLOT_POSITION, r->y) = r->a;
    soe_carry(r, false);
}
