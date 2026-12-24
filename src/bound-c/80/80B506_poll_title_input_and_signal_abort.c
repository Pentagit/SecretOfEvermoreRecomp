/*
 * $80:B506 poll_title_input_and_signal_abort, RTL, 16-bit A, 16-bit X and Y.
 * Title screen demo sequence input poller and abort signaler.
 *
 * Waits for VBlank (`$80:858C`), polls controller input `$0104` against abort mask `$0E69`, and raises skip flag `$0E67
 * = 1` if the player presses Start or action buttons during opening title roll and demo sequences.
 *
 * Drafted from the asm by tools/c-to-rom/draft.mts; the description is the knowledge entry's (confirmed).
 */
#include "soe.h"
#include "soe_ram.h"

SOE_ENTRY_DB(poll_title_input_and_signal_abort, 0x80858C)

SOE_BIND(poll_title_input_and_signal_abort, 0x80B506, RTL)
{
    SOE_AT(0xB506);
    soe_call_rtl(0x80858Cu, r);   /* wait_for_nmi */
    r->a = ABS16(r, JOYPAD1_HELD_ADDR);
    soe_bit16(r, r->a, ABS16(r, DEMO_ABORT_BUTTON_MASK_ADDR));
    if (!(r->p & SOE_Z)) {
        SOE_AT(0xB513);
        ABS16(r, DEMO_ABORT_REQUESTED_ADDR) = 1u;
        r->a = 1u;
        soe_nz16(r, r->a);
        return;
    }
    SOE_AT(0xB512);
}
