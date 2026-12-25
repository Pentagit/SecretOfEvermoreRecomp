/*
 * $91:9750 alchemy_effect_bytecode_indirect_dispatch, RTL, 16-bit A, 16-bit X and Y.
 * Dispatch alchemy bytecode opcode handler through indirect vector.
 *
 * Dispatches alchemy bytecode instruction vector. Reads 16-bit vector index from `$91:0000,X` into X and executes
 * handler via indirect jump `JSR ($8000,X)`.
 *
 * Drafted from the asm by tools/c-to-rom/draft.mts; the description is the knowledge entry's (confirmed).
 */
#include "soe.h"
#include "soe_ram.h"

SOE_BIND(alchemy_effect_bytecode_indirect_dispatch, 0x919750, RTL)
{
    SOE_AT(0x9750);
    r->a = LONG16(0x910000u + r->x);
    r->x = r->a;
    SOE_LOAD(0x9754, r->x);
    soe_nz16(r, r->x);
    soe_call_rts(0x910000u | LONG16(0x910000u | (0x8000u + r->x)), r);
}
