/*
 * $8F:D917 ai_wander_step (RTL), 16-bit A and X; Y = the entity record (DB-relative).
 *
 * Releases the entity's waypoint node (rec[$6A], when not negative), then steps a two-state wander timer:
 * rec[$78] = 4 (pause) or 5 (walk), rec[$7A] = the frame ($0B19) the state ends. While the timer runs it returns
 * with the flags of CMP $0B19. When a pause ends: walk (state 5, a random direction & $0C into rec[$22], a time of
 * 30 + ($0134 & $3F) + carry) and the walk animation (JML $90:824B). When a walk ends: pause (state 4, 20 + rng & $7F
 * + carry) and the default action animation (JML $90:828E). Any other state starts a walk at once.
 */

/*
 * Routine Rating & Verification:
 * - Target Routine:   ai_wander_step ($8FD917) [RTL]
 * - Test Method:      G1 differential testing (trampoline + 4th MB bridge in snes9x / cpu65816)
 * - Initial ROM ASM:  39 instructions (113 bytes)
 * - Compiled C ASM:   434 instructions [Calypsi 65816 -O1 --speed]
 * - Code Expansion:   11.1x instructions vs ROM
 * - ASM Closeness:    100% state parity per call (A, X, Y, S, D, DB, P, WRAM, I/O order match ROM)
 * - Rating Hash:      1b04a02868a89969
 * - Rating Status:    VALID (unmodified since rating)
 */
#include "soe.h"

SOE_BIND(ai_wander_step, 0x8FD917, RTL);
void ai_wander_step_bind(soe_regs r)
{
    const uint16_t y = r->y;
    uint16_t state, a;

    SOE_AT(0xD917);
    r->x = ABSI16(r, 0x006A, y);
    soe_nz16(r, r->x);                                       /* LDX: the flags the call is entered with */
    if ((r->x & 0x8000u) == 0) {
        soe_call_rtl(0x8F9916u, r);                          /* waypoint_node_release */
        ABSI16(r, 0x006A, y) = r->a;
    } else {
        SOE_AT(0xD923);
    }

    state = ABSI16(r, 0x0078, y);
    if (state == 4u || state == 5u) {
        if (state == 4u) SOE_AT(0xD939);
        else SOE_AT(0xD942);
        a = ABSI16(r, 0x007A, y);
        soe_cmp16(r, a, ABS16(r, 0x0B19));
        r->a = a;
        if (!(r->p & SOE_N)) return;                         /* the timer runs: RTL with CMP's flags */
        if (state == 4u) {
            SOE_AT(0xD965);
            goto walk;
        }
        SOE_AT(0xD94B);                                      /* a walk ended: pause */
        r->a = 4u;                                           /* LDA #4 (C stays CMP's: the RNG rolls it in) */
        soe_nz16(r, r->a);
        ABSI16(r, 0x0078, y) = 4u;
        soe_call_rtl(0x80859Bu, r);                          /* random_number_generator */
        a = soe_adc16(r, (uint16_t)(r->a & 0x007Fu), 0x0014u);
        a = soe_adc16(r, a, ABS16(r, 0x0B19));
        ABSI16(r, 0x007A, y) = a;
        r->a = a;
        soe_call_rtl(0x90828Eu, r);                          /* JML entity_start_default_action_anim */
        return;
    }
    soe_cmp16(r, state, 0x0005);                             /* CMP #5: its carry reaches the RNG */
    ABSI16(r, 0x007A, y) = 0;
    SOE_AT(0xD965);
walk:
    r->a = 5u;                                               /* LDA #5 */
    soe_nz16(r, r->a);
    ABSI16(r, 0x0078, y) = 5u;
    soe_call_rtl(0x80859Bu, r);                              /* random_number_generator: ROL takes C in */
    ABSI16(r, 0x0022, y) = (uint16_t)(r->a & 0x000Cu);
    a = (uint16_t)(ABS16(r, 0x0134) & 0x003Fu);
    a = soe_adc16(r, a, 0x001Eu);
    a = soe_adc16(r, a, ABS16(r, 0x0B19));
    ABSI16(r, 0x007A, y) = a;
    r->a = a;
    soe_call_rtl(0x90824Bu, r);                              /* JML entity_anim_set_walk */
}
