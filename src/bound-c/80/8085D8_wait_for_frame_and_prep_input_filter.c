/*
 * $80:85D8 wait_for_frame_and_prep_input_filter, RTL, 16-bit A, 16-bit X and Y.
 * Two-frame synchronized transition wait with input filter setup.
 *
 * Suspends CPU thread execution across two complete vertical blanking intervals to cleanly engage joypad input filtering
 * and hook NMI vectors during screen transitions and dialogue activations. Configures input filter register `$7E:0106`
 * to `0x008F` and clears scratch counter DP `$72`.
 *
 * Drafted from the asm by tools/c-to-rom/draft.mts; the description is the knowledge entry's (confirmed).
 */
#include "soe.h"
#include "soe_ram.h"

void snes_install_dummy_irq_vector_bind(soe_regs r);   /* $80:857F */

SOE_ENTRY_DB(wait_for_frame_and_prep_input_filter, 0x80858C)

SOE_BIND(wait_for_frame_and_prep_input_filter, 0x8085D8, RTL)
{
    SOE_AT(0x85D8);
    soe_call_rtl(0x80858Cu, r);   /* wait_for_nmi */
    snes_install_dummy_irq_vector_bind(soe_pass(r));
    ABS16(r, JOYPAD1_TRIGGERED_ADDR) = 0x008Fu;
    r->a = 0x008Fu;
    soe_nz16(r, r->a);
    soe_call_rtl(0x80858Cu, r);   /* wait_for_nmi */
    DP16(r, 0x72u) = 0u;
}
