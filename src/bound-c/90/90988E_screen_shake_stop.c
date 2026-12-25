/*
 * $90:988E screen_shake_stop, RTL, 16-bit A, 16-bit X and Y.
 * Halt active screen shake and clear jitter offsets.
 *
 * Halts active screen tremor by zeroing the shake active flag (DP `$C3`), horizontal jitter offset (DP `$C5`), vertical
 * jitter offset (DP `$C7`), and countdown timer (DP `$C9`). Called directly by script opcode `0x8D` (`$8C:E385`) when
 * operand is 0.
 *
 * Drafted from the asm by tools/c-to-rom/draft.mts; the description is the knowledge entry's (confirmed).
 */
#include "soe.h"
#include "soe_ram.h"

SOE_BIND(screen_shake_stop, 0x90988E, RTL)
{
    SOE_AT(0x988E);
    DP16(r, 0xC3u) = 0u;
    DP16(r, 0xC5u) = 0u;
    DP16(r, 0xC7u) = 0u;
    DP16(r, 0xC9u) = 0u;
}
