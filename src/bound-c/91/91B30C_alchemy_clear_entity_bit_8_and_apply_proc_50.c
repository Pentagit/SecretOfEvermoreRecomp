/*
 * $91:B30C alchemy_clear_entity_bit_8_and_apply_proc_50, RTS, 16-bit A, 16-bit X and Y.
 * Clear entity state flag bit 8 and apply status proc $50.
 *
 * Clears flag bit `$0008` in `+$14,Y`, clears status timer `+$AC,Y = 0`, and applies status proc `$50` via `func_91B9A7`
 * (`$91:B9A7`).
 *
 * Drafted from the asm by tools/c-to-rom/draft.mts; the description is the knowledge entry's (confirmed).
 */
#include "soe.h"
#include "soe_ram.h"

SOE_BIND(alchemy_clear_entity_bit_8_and_apply_proc_50, 0x91B30C, RTS)
{
    SOE_AT(0xB30C);
    ABSI16(r, 0x0014u, r->y) &= 0xFFF7u;
    ABSI16(r, 0x00ACu, r->y) = r->d;
    r->a = r->d;
    r->x = 0x0050u;
    soe_nz16(r, r->x);
    soe_carry(r, false);
    soe_call_rtl(0x91B9A7u, r);   /* status_effect_cure_and_remove */
}
