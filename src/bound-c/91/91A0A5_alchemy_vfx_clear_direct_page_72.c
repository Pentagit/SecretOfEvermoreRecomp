/*
 * $91:A0A5 alchemy_vfx_clear_direct_page_72, RTS, 16-bit A, 16-bit X and Y.
 * Clear direct page parameter <$72 and advance effect script PC.
 *
 * Clears direct page parameter `<$72 = 0` and advances script PC `+$14,Y` by 2 bytes.
 *
 * Drafted from the asm by tools/c-to-rom/draft.mts; the description is the knowledge entry's (confirmed).
 */
#include "soe.h"
#include "soe_ram.h"

SOE_BIND(alchemy_vfx_clear_direct_page_72, 0x91A0A5, RTS)
{
    SOE_AT(0xA0A5);
    ABSI16(r, 0x0014u, r->y) += 2u;
    DP16(r, 0x72u) = r->d;
    r->a = r->d;
    soe_nz16(r, r->a);
    soe_carry(r, true);
}
