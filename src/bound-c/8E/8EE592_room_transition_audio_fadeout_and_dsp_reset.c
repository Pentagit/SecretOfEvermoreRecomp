/*
 * $8E:E592 room_transition_audio_fadeout_and_dsp_reset, RTL, 16-bit A, 16-bit X and Y.
 * Step-down master volume fade-out, SFX mute, and DSP echo reset.
 *
 * Executes the room transition audio ramp-down sequence. Sequentially steps down volume in decrements of 16 across 15
 * frames via APU command `0x0028`, issues silence command `0x001A`, clears reverberating DSP delay echoes via command
 * `0x001C`, and resets sound state latches in `$80:85D8` to cleanly introduce the new room's acoustic landscape. Full
 * disassembly and clean C reconstruction: `docs/disassembly/maps/room-spawn-align.md`.
 *
 * Drafted from the asm by tools/c-to-rom/draft.mts; the description is the knowledge entry's (confirmed).
 */
#include "soe.h"
#include "soe_ram.h"

SOE_ENTRY_DB(room_transition_audio_fadeout_and_dsp_reset, 0x80858C, 0x8C81FD)

SOE_BIND(room_transition_audio_fadeout_and_dsp_reset, 0x8EE592, RTL)
{
    uint16_t before;

    SOE_AT(0xE592);
    r->a = ABS16(r, JOYPAD1_TRIGGERED_ADDR) & 0x000Fu;
    ABS16(r, AUDIO_FADE_COUNTER_ADDR) = r->a;
    soe_nz16(r, r->a);
    for (;;) {
        SOE_AT_LOOP(0xE59B, r);
        soe_call_rtl(0x80858Cu, r);   /* wait_for_nmi */
        r->a = (uint16_t)(ABS16(r, AUDIO_FADE_COUNTER_ADDR) << 3);
        before = r->a;
        r->a = 0x0028u;
        r->y = (uint16_t)(before << 1);
        soe_nz16(r, r->a);
        soe_carry(r, (before & 0x8000u) != 0);
        soe_call_rtl(0x8C81FDu, r);   /* apu_command_handshake */
        r->a = (ABS16(r, JOYPAD1_TRIGGERED_ADDR) & 0x0080u) | ABS16(r, AUDIO_FADE_COUNTER_ADDR);
        ABS16(r, JOYPAD1_TRIGGERED_ADDR) = r->a;
        ABS16(r, AUDIO_FADE_COUNTER_ADDR)--;
        soe_nz16(r, ABS16(r, AUDIO_FADE_COUNTER_ADDR));
        if ((int16_t)ABS16(r, AUDIO_FADE_COUNTER_ADDR) < 0) {
            break;
        }
        SOE_AT(0xE5BF);
        if (r->p & SOE_Z) {
            break;
        }
    }
    SOE_AT(0xE5C1);
    ABS16(r, AUDIO_FADE_COUNTER_ADDR) = 0u;
    r->a = 0x001Au;
    r->y = 0u;
    soe_nz16(r, r->y);
    soe_call_rtl(0x8C81FDu, r);   /* apu_command_handshake */
    r->a = 0x001Cu;
    r->y = 0x8000u;
    soe_nz16(r, r->a);
    soe_call_rtl(0x8C81FDu, r);   /* apu_command_handshake */
    soe_call_rtl(0x8085D8u, r);   /* wait_for_frame_and_prep_input_filter */
}
