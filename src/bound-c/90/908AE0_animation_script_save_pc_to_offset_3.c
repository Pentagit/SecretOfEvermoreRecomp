/*
 * $90:8AE0 animation_script_save_pc_to_offset_3, RTS, 8-bit A, 16-bit X and Y.
 * Save active animation script 24-bit PC into backup pointer +$03.
 *
 * Saves active 24-bit script PC `<$5D..$5E>` into backup pointer `+$03..+$04,Y`.
 *
 * Drafted from the asm by tools/c-to-rom/draft.mts; the description is the knowledge entry's (confirmed).
 */
#include "soe.h"
#include "soe_ram.h"

SOE_BIND(animation_script_save_pc_to_offset_3, 0x908AE0, RTS)
{
    SOE_AT(0x8AE0);
    ABSI8(r, 0x0003u, r->y) = DP8(r, 0x5Du);
    soe_set_a8(r, DP8(r, 0x5Eu));
    ABSI8(r, 0x0004u, r->y) = SOE_A8(r);
    soe_nz8(r, SOE_A8(r));
}
