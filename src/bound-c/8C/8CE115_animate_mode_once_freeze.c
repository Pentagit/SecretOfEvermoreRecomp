/*
 * $8C:E115 animate_mode_once_freeze, RTS, 16-bit A, 16-bit X and Y.
 * animate() mode 2 (ONCE_FREEZE): entity +$12 bit $0200.
 *
 * Sets bit `$0200` of entity `+$12`, then starts the animation. ONCE_FREEZE in the compiler.
 *
 * Drafted from the asm by tools/c-to-rom/draft.mts; the description is the knowledge entry's (confirmed).
 */
#include "soe.h"
#include "soe_ram.h"

SOE_BIND(animate_mode_once_freeze, 0x8CE115, RTS)
{
    uint16_t pulled;

    SOE_AT(0xE115);
    ABSI16(r, 0x0012u, r->y) = r->a | 0x0200u;
    SOE_AT(0xE139);
    pulled = soe_pull16(0x8CE139u);
    r->x = pulled;
    if ((int16_t)r->x < 0) {
        SOE_AT(0xE142);
        soe_carry(r, false);
        r->a = soe_adc16(r, r->x & 0x7FFFu, ABSI16(r, 0x0060u, r->y));
        r->x = r->a;
        SOE_LOAD(0xE14A, r->x);
        r->a = LONG16(0x8E0032u + r->x);
        soe_nz16(r, r->a);
        soe_call_rts(0x8CE14Fu, r);   /* sub_8CE14F */
        return;
    }
    SOE_AT(0xE13C);
    r->a = ROM16(0xC43C92u + r->x);
    soe_nz16(r, r->a);
    soe_call_rts(0x8CE14Fu, r);   /* sub_8CE14F */
}
