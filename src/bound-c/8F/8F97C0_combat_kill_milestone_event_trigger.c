/*
 * $8F:97C0 combat_kill_milestone_event_trigger (knowledge entry of that name), RTL, 16-bit A, X, Y.
 *
 * A kill by the Dog: its attack level $0B07 grows by 2 (256ths of a level), up to level 3 ($0300). When that reaches a new
 * level, the rest of the routine ($97D6, no recording has run it yet) starts the message and stays ROM code. DP $12 = the
 * skill before.
 */

/*
 * Routine Rating & Verification:
 * - Target Routine:   combat_kill_milestone_event_trigger ($8F97C0) [RTL]
 * - Test Method:      G1 differential testing (trampoline + 4th MB bridge in snes9x / cpu65816)
 * - Initial ROM ASM:  29 instructions (65 bytes)
 * - Compiled C ASM:   135 instructions [Calypsi 65816 -O1 --speed]
 * - Code Expansion:   4.7x instructions vs ROM
 * - ASM Closeness:    100% state parity per call (A, X, Y, S, D, DB, P, WRAM, I/O order match ROM)
 * - Rating Hash:      94a75b2a207bb07d
 * - Rating Status:    VALID (unmodified since rating)
 */
#include "soe.h"
#include "soe_ram.h"

#define DP_BEFORE        0x12
#define DOG_ATTACK_LEVEL 0x0B07u    /* the level in the high byte, the progress in the low one */
#define SKILL_MAX        0x0300u

SOE_BIND(combat_kill_milestone_event_trigger, 0x8F97C0, RTL)
{
    SOE_AT(0x97C0);
    r->a = ABS16(r, DOG_ATTACK_LEVEL);
    soe_cmp16(r, r->a, SKILL_MAX);
    if (!(r->p & SOE_N)) { SOE_AT(0x9800); return; }
    SOE_AT(0x97C8);
    DP16(r, DP_BEFORE) = r->a;
    r->a = (uint16_t)(r->a + 2u);
    ABS16(r, DOG_ATTACK_LEVEL) = r->a;
    r->a = (r->a ^ DP16(r, DP_BEFORE)) & 0xFF00;
    soe_nz16(r, r->a);
    if (r->a == 0) { SOE_AT(0x9800); return; }
    soe_call_rtl(0x8F97D6u, r);                             /* a new level */
}
