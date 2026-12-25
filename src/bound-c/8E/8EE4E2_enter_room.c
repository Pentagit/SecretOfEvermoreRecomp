/*
 * $8E:E4E2 enter_room, RTL, 16-bit A, 16-bit X and Y.
 * Enter room: stop sound, reset room state, look up enter script, run frames until ready.
 *
 * Primary room loading orchestrator: silences current sound via APU commands $1A/$1C, resets room camera, collision, and
 * scratch RAM via $90:8E90, launches the room's enter script via $8C:CE99, and executes field frame ticks ($8E:E41E)
 * until system flags $7E:22EA bits 3, 4, 5 (tiles loaded, entities placed, palette fade ready) are all asserted. Also
 * spawns default player/companion scripts when $05A9 bits 1/2 are set.
 *
 * Drafted from the asm by tools/c-to-rom/draft.mts; the description is the knowledge entry's (confirmed).
 */
#include "soe.h"
#include "soe_ram.h"

void script_start_room_enter_script_bind(soe_regs r);   /* $8C:CE99 */

SOE_ENTRY_DB(enter_room, 0x8C81FD, 0x8EE41E)

SOE_BIND(enter_room, 0x8EE4E2, RTL)
{
    bool kept;

    SOE_AT(0xE4E2);
    r->p &= (uint8_t)~SOE_I;
    r->a = 0x001Au;
    r->y = 0u;
    soe_nz16(r, r->y);
    soe_call_rtl(0x8C81FDu, r);   /* apu_command_handshake */
    r->a = 0x001Cu;
    r->y = 0x8000u;
    soe_nz16(r, r->a);
    soe_call_rtl(0x8C81FDu, r);   /* apu_command_handshake */
    soe_call_rtl(0x908E90u, r);   /* reset_per_room_state */
    script_start_room_enter_script_bind(soe_pass(r));
    ABS16(r, HUD_POPUP_QUEUE_HEAD_PTR_ADDR) = 0x3074u;
    ABS16(r, JOYPAD_BUTTON_HOLD_TIMER_ADDR)++;
    r->a = 0x3074u;
    soe_nz16(r, ABS16(r, JOYPAD_BUTTON_HOLD_TIMER_ADDR));
    for (;;) {
        SOE_AT_LOOP(0xE508, r);
        soe_bit_imm(r, ABS16(r, RING_MENU_STATUS_FLAGS_ADDR), 2u);
        ABS16(r, RING_MENU_STATUS_FLAGS_ADDR) &= (uint16_t)~2u;
        if (r->p & SOE_Z) {
            SOE_AT(0xE527);
            soe_bit_imm(r, ABS16(r, RING_MENU_STATUS_FLAGS_ADDR), 4u);
            ABS16(r, RING_MENU_STATUS_FLAGS_ADDR) &= (uint16_t)~4u;
            r->a = 4u;
            kept = r->p & SOE_Z;
            r->p = (uint8_t)((r->p & ~SOE_N) | ((int16_t)r->a < 0 ? SOE_N : 0));
            if (!kept) {
                SOE_AT(0xE52F);
                DP16(r, 0x98u) = 0x8E99u;
                DP16(r, 0x97u) = 0x9998u;
                ABS16(r, RING_MENU_CALLER_ACTOR_ADDR) = 0x4F37u;
                r->a = 0x4F37u;
                soe_nz16(r, r->a);
                soe_call_rtl(0x8EA091u, r);   /* conditional_setup_hook */
            }
        } else {
            SOE_AT(0xE510);
            DP16(r, 0x98u) = 0x8E99u;
            DP16(r, 0x97u) = 0x998Cu;
            ABS16(r, RING_MENU_CALLER_ACTOR_ADDR) = 0x4E89u;
            r->a = 0x4E89u;
            soe_nz16(r, r->a);
            soe_call_rtl(0x8EA091u, r);   /* conditional_setup_hook */
        }
        SOE_AT(0xE543);
        soe_call_rtl(0x8EE41Eu, r);   /* per_frame_field_tick */
        r->a = RAM16(GAMEPLAY_FLAGS_22EA_ADDR);
        r->p = (uint8_t)((r->p & ~SOE_N) | ((int16_t)r->a < 0 ? SOE_N : 0));
        soe_bit_imm(r, r->a, 8u);
        if ((r->a & 8u) != 0) {
            SOE_AT(0xE550);
            r->a = RAM16(GAMEPLAY_FLAGS_22EA_ADDR);
            r->p = (uint8_t)((r->p & ~SOE_N) | ((int16_t)r->a < 0 ? SOE_N : 0));
            soe_bit_imm(r, r->a, 0x0010u);
            if ((r->a & 0x0010u) != 0) {
                SOE_AT(0xE559);
                r->a = RAM16(GAMEPLAY_FLAGS_22EA_ADDR);
                r->p = (uint8_t)((r->p & ~SOE_N) | ((int16_t)r->a < 0 ? SOE_N : 0));
                soe_bit_imm(r, r->a, 0x0020u);
                if ((r->a & 0x0020u) != 0) {
                    SOE_AT(0xE562);
                    soe_call_rtl(0x8EE592u, r);   /* room_transition_audio_fadeout_and_dsp_reset */
                    return;
                }
            }
        }
        SOE_AT(0xE567);
    }
}
