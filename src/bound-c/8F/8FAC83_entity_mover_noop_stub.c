/*
 * $8F:AC83 entity_mover_noop_stub, RTS, 16-bit A, 16-bit X and Y.
 * Entity movement null step / no-operation handler.
 *
 * Bare `RTS` no-operation routine serving as null step / default return for entity movement handlers (e.g. called by
 * `$8F:AFAE`).
 *
 * Drafted from the asm by tools/c-to-rom/draft.mts; the description is the knowledge entry's (confirmed).
 */
#include "soe.h"
#include "soe_ram.h"

SOE_BIND(entity_mover_noop_stub, 0x8FAC83, RTS)
{
    SOE_AT(0xAC83);
}
