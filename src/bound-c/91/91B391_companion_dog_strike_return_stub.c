/*
 * $91:B391 companion_dog_strike_return_stub, RTS, 16-bit A, 16-bit X and Y.
 * Companion dog combat strike subroutine return stub.
 *
 * Bare `RTS` return stub for companion dog strike operations.
 *
 * Drafted from the asm by tools/c-to-rom/draft.mts; the description is the knowledge entry's (confirmed).
 */
#include "soe.h"
#include "soe_ram.h"

SOE_BIND(companion_dog_strike_return_stub, 0x91B391, RTS)
{
    SOE_AT(0xB391);
}
