/*
 * $80:B72B title_demo_sequence_return_stub, RTL, 16-bit A, 16-bit X and Y.
 * Title screen demo sequence return subroutine stub.
 *
 * Bare `RTL` stub for title screen demo sequence subroutines.
 *
 * Drafted from the asm by tools/c-to-rom/draft.mts; the description is the knowledge entry's (confirmed).
 */
#include "soe.h"
#include "soe_ram.h"

SOE_BIND(title_demo_sequence_return_stub, 0x80B72B, RTL)
{
    SOE_AT(0xB72B);
}
