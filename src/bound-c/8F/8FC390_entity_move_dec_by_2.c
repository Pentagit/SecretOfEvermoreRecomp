/*
 * $8F:C390 entity_move_dec_by_2, RTS, 16-bit A, 16-bit X and Y.
 * Decrement accumulator by 2.
 *
 * Decrements accumulator by 2 (`DEC; DEC; RTS`).
 *
 * Drafted from the asm by tools/c-to-rom/draft.mts; the description is the knowledge entry's (confirmed).
 */
#include "soe.h"
#include "soe_ram.h"

SOE_BIND(entity_move_dec_by_2, 0x8FC390, RTS)
{
    SOE_AT(0xC390);
    r->a -= 2u;
    soe_nz16(r, r->a);
}
