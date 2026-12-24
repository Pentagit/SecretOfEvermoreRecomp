/*
 * $91:CB3E alchemy_apply_corrosion_status_to_boy, RTS, 16-bit A, 16-bit X and Y.
 * Apply specialized corrosion status proc $98 to Boy party entity.
 *
 * Applies special status proc `$98` to Boy entity `$0F3E`. Sets status flags `$7E:23B1 = $FF`, status intensity counters
 * `$1580 = 3` and `$157E = 3`, applies status proc via `status_effect_apply` (`$91:B632`), and advances script PC
 * `+$14,Y` by 2.
 *
 * Drafted from the asm by tools/c-to-rom/draft.mts; the description is the knowledge entry's (confirmed).
 */
#include "soe.h"
#include "soe_ram.h"

SOE_BIND(alchemy_apply_corrosion_status_to_boy, 0x91CB3E, RTS)
{
    SOE_AT(0xCB3E);
    DP16(r, 0x6Cu) = r->y;
    RAM16(BARRIER_RADIUS_ADDR) = 0x00FFu;
    ABS16(r, BARRIER_WINDOW_ALIGN_PAD_ADDR) = 3u;
    ABS16(r, BARRIER_WINDOW_EXPANSION_RATE_ADDR) = 3u;
    r->a = 3u;
    r->x = 0x0098u;
    r->y = ABS16(r, ENTITY_PTR_BOY_ADDR);
    soe_nz16(r, r->x);
    soe_carry(r, false);
    soe_call_rtl(0x91B632u, r);   /* status_effect_apply */
    r->y = DP16(r, 0x6Cu);
    r->a = (uint16_t)(ABSI16(r, 0x0014u, r->y) + 2u);
    ABSI16(r, 0x0014u, r->y) = r->a;
    soe_nz16(r, r->a);
    soe_carry(r, false);
}
