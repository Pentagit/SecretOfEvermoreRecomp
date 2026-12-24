/*
 * $90:882D animation_script_bind_palette_slot_6, RTS, 8-bit A, 16-bit X and Y.
 * Bind CGRAM palette slot 6 from animation script stream operand.
 *
 * Reads 16-bit sprite palette index from `[<$5D]`, uploads to CGRAM slot 6 via `func_90CE78` (`$90:CE78`), stores slot
 * index into entity palette attribute `+$0C,Y`, and advances script PC `<$5D` by 2 bytes.
 *
 * Drafted from the asm by tools/c-to-rom/draft.mts; the description is the knowledge entry's (confirmed).
 */
#include "soe.h"
#include "soe_ram.h"

void palette_cache_bind_slot_6_bind(soe_regs r);   /* $90:CE78 */

SOE_BIND(animation_script_bind_palette_slot_6, 0x90882D, RTS)
{
    SOE_AT(0x882D);
    r->a = LONG16(SOE_DPPTR(r, 0x5Du));
    soe_nz16(r, r->a);
    r->p &= (uint8_t)~SOE_M;
    palette_cache_bind_slot_6_bind(soe_pass(r));
    r->y = DP16(r, 0x4Cu);
    ABSI16(r, 0x000Cu, r->y) = r->a;
    r->x = (uint16_t)(DP16(r, 0x5Du) + 2u);
    SOE_AT(0x883E);
    DP16(r, 0x5Du) = r->x;
    soe_nz16(r, r->x);
    r->p |= SOE_M;
}
