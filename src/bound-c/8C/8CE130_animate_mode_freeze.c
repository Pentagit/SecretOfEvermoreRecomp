/*
 * $8C:E130 animate_mode_freeze, RTS, 16-bit A, 16-bit X and Y.
 * animate() mode 6 (FREEZE): entity +$10 bit $2000.
 *
 * Sets bit `$2000` of entity `+$10` (hides after a fall: gravity turns it into `$0001`), then falls into the animation
 * start. FREEZE in the compiler.
 *
 * Drafted from the asm by tools/c-to-rom/draft.mts; the description is the knowledge entry's (confirmed).
 */
#include "soe.h"
#include "soe_ram.h"

SOE_BIND(animate_mode_freeze, 0x8CE130, RTS)
{
    uint16_t pulled;

    SOE_AT(0xE130);
    ABSI16(r, 0x0010u, r->y) |= 0x2000u;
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
