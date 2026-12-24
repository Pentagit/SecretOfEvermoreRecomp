/*
 * $91:9EC0 alchemy_effect_clear_flag_1000_source, RTS, 16-bit A, 16-bit X and Y.
 * Clear status flag bit $1000 on source entity.
 *
 * Clears flag bit `$1000` in status word `+$10,X` on source entity `+$28,Y` (`AND #$EFFF`), and advances script PC
 * `+$14,Y` by 2 bytes.
 *
 * Drafted from the asm by tools/c-to-rom/draft.mts; the description is the knowledge entry's (confirmed).
 */
#include "soe.h"
#include "soe_ram.h"

SOE_BIND(alchemy_effect_clear_flag_1000_source, 0x919EC0, RTS)
{
    SOE_AT(0x9EC0);
    r->x = ABSI16(r, 0x0028u, r->y);
    ABSI16(r, 0x0010u, r->x) &= 0xEFFFu;
    r->a = (uint16_t)(ABSI16(r, 0x0014u, r->y) + 2u);
    ABSI16(r, 0x0014u, r->y) = r->a;
    soe_nz16(r, r->a);
    soe_carry(r, true);
}
