/*
 * $91:C5D6 alchemy_vfx_steal_palette_slot_4, RTS, 16-bit A, 16-bit X and Y.
 * Steal CGRAM palette slot 4 for alchemy visual effect.
 *
 * Advances script PC `+$14,Y` by 4 bytes. Reads palette index from `$91:0002,X`, invokes `palette_steal_slot_4`
 * (`$90:CE92`), and stores allocated slot index into entity palette field `+$0C,Y`.
 *
 * Drafted from the asm by tools/c-to-rom/draft.mts; the description is the knowledge entry's (confirmed).
 */
#include "soe.h"
#include "soe_ram.h"

SOE_BIND(alchemy_vfx_steal_palette_slot_4, 0x91C5D6, RTS)
{
    SOE_AT(0xC5D6);
    r->a = ABSI16(r, 0x0014u, r->y);
    r->x = r->a;
    SOE_LOAD(0xC5D9, r->x);
    soe_carry(r, false);
    r->a = soe_adc16(r, r->a, 4u);
    ABSI16(r, 0x0014u, r->y) = r->a;
    r->a = LONG16(0x910002u + r->x);
    soe_nz16(r, r->a);
    soe_call_rtl(0x90CE92u, r);   /* palette_steal_slot_4 */
    ABSI16(r, 0x000Cu, r->y) = r->a;
    soe_carry(r, true);
}
