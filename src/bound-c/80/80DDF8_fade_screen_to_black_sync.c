/*
 * $80:DDF8 fade_screen_to_black_sync, RTS, 16-bit A, 16-bit X and Y.
 * Synchronous frame-by-frame screen fade-to-black loop.
 *
 * Blocks execution while performing a synchronous fade-out to black. Reads active brightness bits from `$0106`: if
 * non-zero, waits for each VBlank NMI frame via `$80:858C`, decrements brightness shadow `$0106` by 1 per frame while
 * preserving forced blank bit 7, and terminates when brightness reaches zero.
 *
 * Drafted from the asm by tools/c-to-rom/draft.mts; the description is the knowledge entry's (confirmed).
 */
#include "soe.h"
#include "soe_ram.h"

SOE_ENTRY_DB(fade_screen_to_black_sync, 0x80858C)

SOE_BIND(fade_screen_to_black_sync, 0x80DDF8, RTS)
{
    SOE_AT(0xDDF8);
    r->a = ABS16(r, JOYPAD1_TRIGGERED_ADDR) & 0x000Fu;
    soe_nz16(r, r->a);
    if (r->a == 0) {
        SOE_AT(0xDE18);
        return;
    }
    SOE_AT(0xDE00);
    ABS16(r, AUDIO_FADE_COUNTER_ADDR) = r->a;
    for (;;) {
        SOE_AT_LOOP(0xDE03, r);
        soe_call_rtl(0x80858Cu, r);   /* wait_for_nmi */
        r->a = (ABS16(r, JOYPAD1_TRIGGERED_ADDR) & 0x0080u) | ABS16(r, AUDIO_FADE_COUNTER_ADDR);
        ABS16(r, JOYPAD1_TRIGGERED_ADDR) = r->a;
        ABS16(r, AUDIO_FADE_COUNTER_ADDR)--;
        soe_nz16(r, ABS16(r, AUDIO_FADE_COUNTER_ADDR));
        if (ABS16(r, AUDIO_FADE_COUNTER_ADDR) == 0) {
            SOE_AT(0xDE18);
            return;
        }
    }
}
