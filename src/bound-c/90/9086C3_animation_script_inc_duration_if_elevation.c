/*
 * $90:86C3 animation_script_inc_duration_if_elevation (knowledge entry of that name), RTS, 8-bit A, 16-bit X, Y.
 *
 * An animation opcode: while the entity Y is off the ground or moves up or down (height or vertical speed not 0), the frame
 * lasts one tick longer, so the script waits there until it has landed.
 */

/*
 * Routine Rating & Verification:
 * - Target Routine:   animation_script_inc_duration_if_elevation ($9086C3) [RTS]
 * - Test Method:      G1 differential testing (trampoline + 4th MB bridge in snes9x / cpu65816)
 * - Initial ROM ASM:  8 instructions (17 bytes)
 * - Compiled C ASM:   151 instructions [Calypsi 65816 -O1 --speed]
 * - Code Expansion:   18.9x instructions vs ROM
 * - ASM Closeness:    100% state parity per call (A, X, Y, S, D, DB, P, WRAM, I/O order match ROM)
 * - Rating Hash:      c520f78548501314
 * - Rating Status:    VALID (unmodified since rating)
 */
#include "soe.h"
#include "soe_ram.h"

SOE_BIND(animation_script_inc_duration_if_elevation, 0x9086C3, RTS)
{
    uint16_t timer;

    SOE_AT(0x86C3);
    r->a = ABSI16(r, ENTITY_RECORD_HEIGHT_OFF, r->y) | ABSI16(r, ENTITY_RECORD_VSPEED_OFF, r->y);
    soe_nz16(r, r->a);
    if (r->a != 0) {
        SOE_AT(0x86CD);
        r->x = r->y;
        timer = (uint16_t)(ABSI16(r, ENTITY_RECORD_ANIM_TIMER_OFF, r->x) + 1u);
        ABSI16(r, ENTITY_RECORD_ANIM_TIMER_OFF, r->x) = timer;
        soe_nz16(r, timer);
    } else {
        SOE_AT(0x86D1);
    }
    r->p = (uint8_t)((r->p & ~SOE_X) | SOE_M);
}
