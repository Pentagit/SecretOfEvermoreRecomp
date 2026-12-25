/*
 * $80:DD93 fade_audio_and_video_to_black_sync, RTS, 16-bit A, 16-bit X and Y.
 * Synchronous audio volume and screen brightness fade-out loop.
 *
 * Simultaneously fades screen brightness and audio volume down to zero frame-by-frame. Waits for each VBlank
 * (`$80:858C`), decrements PPU brightness shadow `$0106`, scales brightness by 16 (`ASL x 4`) into stereo volume byte
 * `Y`, and sends APU command `$28` via `$8C:81FD` until complete silence and blackness are reached.
 *
 * Drafted from the asm by tools/c-to-rom/draft.mts; the description is the knowledge entry's (confirmed).
 */
#include "soe.h"
#include "soe_ram.h"

SOE_ENTRY_DB(fade_audio_and_video_to_black_sync, 0x80858C, 0x8C81FD)

SOE_BIND(fade_audio_and_video_to_black_sync, 0x80DD93, RTS)
{
    uint16_t before;

    SOE_AT(0xDD93);
    r->a = ABS16(r, JOYPAD1_TRIGGERED_ADDR) & 0x000Fu;
    soe_nz16(r, r->a);
    if (r->a == 0) {
        SOE_AT(0xDDC2);
        return;
    }
    SOE_AT(0xDD9B);
    ABS16(r, AUDIO_FADE_COUNTER_ADDR) = r->a;
    for (;;) {
        SOE_AT_LOOP(0xDD9E, r);
        soe_call_rtl(0x80858Cu, r);   /* wait_for_nmi */
        ABS16(r, JOYPAD1_TRIGGERED_ADDR) = (ABS16(r, JOYPAD1_TRIGGERED_ADDR) & 0x0080u) | ABS16(r, AUDIO_FADE_COUNTER_ADDR);
        r->a = (uint16_t)(ABS16(r, AUDIO_FADE_COUNTER_ADDR) << 3);
        before = r->a;
        r->a = 0x0028u;
        r->y = (uint16_t)(before << 1);
        soe_nz16(r, r->a);
        soe_carry(r, (before & 0x8000u) != 0);
        soe_call_rtl(0x8C81FDu, r);   /* apu_command_handshake */
        ABS16(r, AUDIO_FADE_COUNTER_ADDR)--;
        soe_nz16(r, ABS16(r, AUDIO_FADE_COUNTER_ADDR));
        if (ABS16(r, AUDIO_FADE_COUNTER_ADDR) == 0) {
            SOE_AT(0xDDC2);
            return;
        }
    }
}
