/*
 * $91:B4C7 alchemy_clear_entity_bit_4000_and_apply_proc_60, RTS, 16-bit A, 16-bit X and Y.
 * Clear entity state flag bit $4000 and apply status proc $60.
 *
 * Clears flag bit `$4000` in `+$14,Y` and applies status proc `$60` via `func_91B9A7` (`$91:B9A7`).
 *
 * Drafted from the asm by tools/c-to-rom/draft.mts; the description is the knowledge entry's (confirmed).
 */
#include "soe.h"
#include "soe_ram.h"

SOE_BIND(alchemy_clear_entity_bit_4000_and_apply_proc_60, 0x91B4C7, RTS)
{
    SOE_AT(0xB4C7);
    r->a = ABSI16(r, 0x0014u, r->y) & 0xBFFFu;
    ABSI16(r, 0x0014u, r->y) = r->a;
    r->x = 0x0060u;
    soe_nz16(r, r->x);
    soe_carry(r, false);
    soe_call_rtl(0x91B9A7u, r);   /* status_effect_cure_and_remove */
}
