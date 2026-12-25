/*
 * $8F:C382 entity_move_inc_by_2, RTS, 16-bit A, 16-bit X and Y.
 * Increment accumulator by 2.
 *
 * Increments accumulator by 2 (`INC; INC; RTS`).
 *
 * Drafted from the asm by tools/c-to-rom/draft.mts; the description is the knowledge entry's (confirmed).
 */
#include "soe.h"
#include "soe_ram.h"

SOE_BIND(entity_move_inc_by_2, 0x8FC382, RTS)
{
    SOE_AT(0xC382);
    r->a += 2u;
    soe_nz16(r, r->a);
}
