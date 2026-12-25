/*
 * $90:8C09 animation_script_branch_if_entity_active (knowledge entry of that name), RTS, 8-bit A, 16-bit X, Y.
 *
 * An animation opcode with a jump target: when the entity this one belongs to (record + $80) has flag $0100 and mode bit
 * $0040, the script goes on at the word behind the opcode; otherwise it steps over that word.
 */

/*
 * Routine Rating & Verification:
 * - Target Routine:   animation_script_branch_if_entity_active ($908C09) [RTS]
 * - Test Method:      G1 differential testing (trampoline + 4th MB bridge in snes9x / cpu65816)
 * - Initial ROM ASM:  19 instructions (39 bytes)
 * - Compiled C ASM:   221 instructions [Calypsi 65816 -O1 --speed]
 * - Code Expansion:   11.6x instructions vs ROM
 * - ASM Closeness:    100% state parity per call (A, X, Y, S, D, DB, P, WRAM, I/O order match ROM)
 * - Rating Hash:      60598a68d4b988db
 * - Rating Status:    VALID (unmodified since rating)
 */
#include "soe.h"
#include "soe_ram.h"

#define DP_SCRIPT        0x5D       /* 24-bit; the opcodes step its low word */
#define RECORD_OWNER_OFF 0x80u
#define OWNER_FLAG       0x0100u
#define OWNER_MODE       0x0040u

SOE_BIND(animation_script_branch_if_entity_active, 0x908C09, RTS)
{
    uint32_t at;
    bool jumps = false;

    SOE_AT(0x8C09);
    r->x = ABSI16(r, RECORD_OWNER_OFF, r->y);
    if (r->x != 0) {
        SOE_AT(0x8C0E);
        r->a = ABSI16(r, ENTITY_RECORD_FLAGS_OFF, r->x);
        if (r->a & OWNER_FLAG) {
            SOE_AT(0x8C18);
            r->a = ABSI16(r, ENTITY_RECORD_MODE_OFF, r->x);
            jumps = (r->a & OWNER_MODE) != 0;
            if (jumps) SOE_AT(0x8C29);
        } else {
            SOE_AT(0x8C20);
        }
    } else {
        SOE_AT(0x8C22);
    }
    if (jumps) {
        at = SOE_DPPTR(r, DP_SCRIPT);
        r->a = LONG16(at);
        DP16(r, DP_SCRIPT) = r->a;
        soe_nz16(r, r->a);
    } else {
        r->x = (uint16_t)(DP16(r, DP_SCRIPT) + 2u);
        DP16(r, DP_SCRIPT) = r->x;
        soe_nz16(r, r->x);
    }
    r->p = (uint8_t)((r->p & ~SOE_X) | SOE_M);
}
