/*
 * $91:A060 alchemy_effect_clear_boy_flag_5a9_bit0, RTS, 16-bit A, 16-bit X and Y.
 * Clear flag bit 0 in $05A9 if source entity is the Boy.
 *
 * Checks if source entity `+$28,Y` is Boy (`$4E89`). If matched, clears flag bit 0 in `$05A9` (`TRB $05A9`), and
 * advances script PC `+$14,Y` by 2 bytes.
 *
 * Drafted from the asm by tools/c-to-rom/draft.mts; the description is the knowledge entry's (confirmed).
 */
#include "soe.h"
#include "soe_ram.h"

SOE_BIND(alchemy_effect_clear_boy_flag_5a9_bit0, 0x91A060, RTS)
{
    SOE_AT(0xA060);
    r->a = ABSI16(r, 0x0014u, r->y);
    ABSI16(r, 0x0014u, r->y) = (uint16_t)(r->a + 2u);
    r->x = r->a;
    r->a = ABSI16(r, 0x0028u, r->y);
    soe_cmp16(r, r->a, 0x4E89u);
    if (r->a != 0x4E89u) {
        SOE_AT(0xA077);
        return;
    }
    SOE_AT(0xA071);
    soe_bit_imm(r, ABS16(r, RING_MENU_STATUS_FLAGS_ADDR), 1u);
    ABS16(r, RING_MENU_STATUS_FLAGS_ADDR) &= (uint16_t)~1u;
    r->a = 1u;
    r->p = (uint8_t)((r->p & ~SOE_N) | ((int16_t)r->a < 0 ? SOE_N : 0));
    SOE_AT(0xA077);
}
