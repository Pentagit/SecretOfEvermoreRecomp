/*
 * $80:B523 title_wait_frames_with_abort_poll, RTL, 16-bit A, 16-bit X and Y.
 * Title demo sequence frame delay with controller abort polling.
 *
 * Waits for the number of frames specified in direct-page `<$12` while continuously executing
 * `poll_title_input_and_signal_abort` (`$80:B506`). Breaks early if the player presses a button asserting `$0E67`.
 *
 * Drafted from the asm by tools/c-to-rom/draft.mts; the description is the knowledge entry's (confirmed).
 */
#include "soe.h"
#include "soe_ram.h"

SOE_BIND(title_wait_frames_with_abort_poll, 0x80B523, RTL)
{
    for (;;) {
        SOE_AT_LOOP(0xB523, r);
        soe_call_rtl(0x80B506u, r);   /* poll_title_input_and_signal_abort */
        r->a = ABS16(r, DEMO_ABORT_REQUESTED_ADDR);
        soe_nz16(r, r->a);
        if (r->a != 0) {
            SOE_AT(0xB530);
            return;
        }
        SOE_AT(0xB52C);
        DP16(r, 0x12u)--;
        soe_nz16(r, DP16(r, 0x12u));
        if (DP16(r, 0x12u) == 0) {
            SOE_AT(0xB530);
            return;
        }
    }
}
