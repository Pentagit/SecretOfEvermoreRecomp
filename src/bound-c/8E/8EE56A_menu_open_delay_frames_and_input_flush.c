/*
 * $8E:E56A menu_open_delay_frames_and_input_flush, RTL, 16-bit A, 16-bit X and Y.
 * Menu open frame delay and joypad input filter flush.
 *
 * Standard frame delay and joypad input filter flush routine invoked when opening or closing full-screen menus. Ensures
 * previous button presses do not accidentally register on newly rendered UI screens.
 *
 * Drafted from the asm by tools/c-to-rom/draft.mts; the description is the knowledge entry's (likely).
 */
#include "soe.h"
#include "soe_ram.h"

SOE_ENTRY_DB(menu_open_delay_frames_and_input_flush, 0x80858C)

SOE_BIND(menu_open_delay_frames_and_input_flush, 0x8EE56A, RTL)
{
    SOE_AT(0xE56A);
    r->a = ABS16(r, JOYPAD1_TRIGGERED_ADDR) & 0x000Fu;
    ABS16(r, AUDIO_FADE_COUNTER_ADDR) = r->a;
    soe_nz16(r, r->a);
    for (;;) {
        SOE_AT_LOOP(0xE573, r);
        soe_call_rtl(0x80858Cu, r);   /* wait_for_nmi */
        r->a = (ABS16(r, JOYPAD1_TRIGGERED_ADDR) & 0x0080u) | ABS16(r, AUDIO_FADE_COUNTER_ADDR);
        ABS16(r, JOYPAD1_TRIGGERED_ADDR) = r->a;
        soe_nz16(r, r->a);
        if ((int16_t)r->a < 0) {
            SOE_AT(0xE58A);
            ABS16(r, AUDIO_FADE_COUNTER_ADDR) = 0u;
            soe_call_rtl(0x8085D8u, r);   /* wait_for_frame_and_prep_input_filter */
            return;
        }
        SOE_AT(0xE585);
        ABS16(r, AUDIO_FADE_COUNTER_ADDR)--;
        soe_nz16(r, ABS16(r, AUDIO_FADE_COUNTER_ADDR));
        if (ABS16(r, AUDIO_FADE_COUNTER_ADDR) == 0) {
            SOE_AT(0xE58A);
            ABS16(r, AUDIO_FADE_COUNTER_ADDR) = 0u;
            soe_call_rtl(0x8085D8u, r);   /* wait_for_frame_and_prep_input_filter */
            return;
        }
    }
}
