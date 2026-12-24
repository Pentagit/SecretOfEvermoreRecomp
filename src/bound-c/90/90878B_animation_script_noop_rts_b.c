/*
 * $90:878B animation_script_noop_rts_b, RTS, 8-bit A, 16-bit X and Y.
 * Animation script no-operation subroutine stub B.
 *
 * Bare `RTS` no-operation routine serving as opcode terminator or default hook.
 *
 * Drafted from the asm by tools/c-to-rom/draft.mts; the description is the knowledge entry's (confirmed).
 */
#include "soe.h"
#include "soe_ram.h"

SOE_BIND(animation_script_noop_rts_b, 0x90878B, RTS)
{
    SOE_AT(0x878B);
}
