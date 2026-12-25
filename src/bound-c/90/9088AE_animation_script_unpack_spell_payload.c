/*
 * $90:88AE animation_script_unpack_spell_payload, RTS, 8-bit A, 16-bit X and Y.
 * Unpack spell bytecode payload into entity buffer.
 *
 * Unpacks spell bytecode payload into entity buffer at `+$86,Y` via `spell_script_payload_unpack` (`$8F:C8DE`).
 *
 * Drafted from the asm by tools/c-to-rom/draft.mts; the description is the knowledge entry's (confirmed).
 */
#include "soe.h"
#include "soe_ram.h"

SOE_ENTRY_DB(animation_script_unpack_spell_payload, 0x8FC8DE)

SOE_BIND(animation_script_unpack_spell_payload, 0x9088AE, RTS)
{
    SOE_AT(0x88AE);
    r->x = ABSI16(r, 0x0086u, r->y);
    soe_nz16(r, r->x);
    r->p &= (uint8_t)~SOE_M;
    soe_call_rtl(0x8FC8DEu, r);   /* spell_script_payload_unpack */
    r->y = DP16(r, 0x4Cu);
    soe_nz16(r, r->y);
    r->p |= SOE_M;
}
