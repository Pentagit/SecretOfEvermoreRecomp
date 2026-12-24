/*
 * $90:886D animation_script_unpack_hitbox_definitions, RTS, 8-bit A, 16-bit X and Y.
 * Unpack animation hitbox descriptor records to entity buffer.
 *
 * Unpacks multi-frame animation hitbox descriptors into entity buffer at `+$86,Y` via `func_8FCA02` (`$8F:CA02`).
 *
 * Drafted from the asm by tools/c-to-rom/draft.mts; the description is the knowledge entry's (confirmed).
 */
#include "soe.h"
#include "soe_ram.h"

SOE_ENTRY_DB(animation_script_unpack_hitbox_definitions, 0x8FCA02)

SOE_BIND(animation_script_unpack_hitbox_definitions, 0x90886D, RTS)
{
    SOE_AT(0x886D);
    r->x = ABSI16(r, 0x0086u, r->y);
    soe_nz16(r, r->x);
    r->p &= (uint8_t)~SOE_M;
    soe_call_rtl(0x8FCA02u, r);   /* entity_animation_script_unpack_frames */
    r->y = DP16(r, 0x4Cu);
    soe_nz16(r, r->y);
    r->p |= SOE_M;
}
