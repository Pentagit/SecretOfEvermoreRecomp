/*
 * $80:DDC3 screen_brightness_stepped_fade_down, RTS, 16-bit A, 16-bit X and Y.
 * Stepped PPU brightness fade-down synchronization loop.
 *
 * Stepped PPU brightness fade-down loop. Reads current brightness/inidisp bits 2-3 from `$0106`. Saves into `$0B7F`,
 * waits for NMI via `wait_for_nmi` (`$80:858C`), preserves forced blank bit 7, decrements brightness in steps of 4 (`SBC
 * #$04`), and repeats until negative.
 *
 * Drafted from the asm by tools/c-to-rom/draft.mts; the description is the knowledge entry's (confirmed).
 */
#include "soe.h"
#include "soe_ram.h"

SOE_ENTRY_DB(screen_brightness_stepped_fade_down, 0x80858C)

SOE_BIND(screen_brightness_stepped_fade_down, 0x80DDC3, RTS)
{
    SOE_AT(0xDDC3);
    r->a = ABS16(r, JOYPAD1_TRIGGERED_ADDR) & 0x000Cu;
    soe_nz16(r, r->a);
    if (r->a == 0) {
        SOE_AT(0xDDF7);
        return;
    }
    SOE_AT(0xDDCB);
    ABS16(r, AUDIO_FADE_COUNTER_ADDR) = r->a;
    do {
        SOE_AT_LOOP(0xDDCE, r);
        soe_call_rtl(0x80858Cu, r);   /* wait_for_nmi */
        ABS16(r, JOYPAD1_TRIGGERED_ADDR) = (ABS16(r, JOYPAD1_TRIGGERED_ADDR) & 0x0080u) | ABS16(r, AUDIO_FADE_COUNTER_ADDR);
        soe_carry(r, true);
        r->a = soe_sbc16(r, ABS16(r, AUDIO_FADE_COUNTER_ADDR), 4u);
        ABS16(r, AUDIO_FADE_COUNTER_ADDR) = r->a;
    } while (!(r->p & SOE_N));
    SOE_AT(0xDDEA);
    r->a = ABS16(r, JOYPAD1_TRIGGERED_ADDR) & 0x0080u;
    ABS16(r, JOYPAD1_TRIGGERED_ADDR) = r->a;
    soe_nz16(r, r->a);
    soe_call_rtl(0x80858Cu, r);   /* wait_for_nmi */
    SOE_AT(0xDDF7);
}
