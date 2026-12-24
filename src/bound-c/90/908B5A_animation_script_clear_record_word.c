/*
 * $90:8B5A animation_script_clear_record_word, RTS, 8-bit A, 16-bit X and Y.
 * Clear 16-bit word at specified animation record offset.
 *
 * Reads offset Y from `[<$5D]`, clears 16-bit word at `(<12),Y` in animation record, and advances script PC `<$5D` by 1
 * byte.
 *
 * Drafted from the asm by tools/c-to-rom/draft.mts; the description is the knowledge entry's (confirmed).
 */
#include "soe.h"
#include "soe_ram.h"

SOE_BIND(animation_script_clear_record_word, 0x908B5A, RTS)
{
    SOE_AT(0x8B5A);
    DP16(r, 0x12u) = r->y;
    r->a = r->d;
    soe_set_a8(r, LONG8(SOE_DPPTR(r, 0x5Du)));
    ABSI16(r, DP16(r, 0x12u), r->a) = r->d;
    DP16(r, 0x5Du)++;
    r->a = r->d;
    r->y = DP16(r, 0x12u);
    soe_nz16(r, DP16(r, 0x5Du));
}
