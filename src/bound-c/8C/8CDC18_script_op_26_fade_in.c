/*
 * $8C:DC18 script_op_26_fade_in, RTS, 16-bit A, 16-bit X and Y.
 * Script opcode 0x26 fades in.
 *
 * The handler conditionally synchronizes the transition, centers the camera, resets brightness to zero, and starts a
 * stepped fade to 15.
 *
 * Drafted from the asm by tools/c-to-rom/draft.mts; the description is the knowledge entry's (confirmed).
 */
#include "soe.h"
#include "soe_ram.h"

void camera_center_and_clamp_bind(soe_regs r);   /* $90:94AB */

SOE_ENTRY_DB(script_op_26_fade_in, 0x9094AB)

SOE_BIND(script_op_26_fade_in, 0x8CDC18, RTS)
{
    SOE_AT(0xDC18);
    r->a = ABS16(r, JOYPAD1_HELD_ADDR + 1u);
    soe_nz16(r, r->a);
    if ((int16_t)r->a >= 0) {
        SOE_AT(0xDC1D);
        soe_bit_imm(r, r->a, 0x0F00u);
        if ((r->a & 0x0F00u) != 0) {
            SOE_AT(0xDC2D);
            ABS16(r, AUDIO_TARGET_VOLUME_ADDR) = 0x800Fu;
            r->a = 0x800Fu;
            soe_nz16(r, r->a);
            soe_carry(r, true);
            return;
        }
        SOE_AT(0xDC22);
        soe_call_rtl(0x8085D8u, r);   /* wait_for_frame_and_prep_input_filter */
    }
    SOE_AT(0xDC26);
    camera_center_and_clamp_bind(soe_pass(r));
    ABS16(r, JOYPAD1_TRIGGERED_ADDR) = 0u;
    SOE_AT(0xDC2D);
    ABS16(r, AUDIO_TARGET_VOLUME_ADDR) = 0x800Fu;
    r->a = 0x800Fu;
    soe_nz16(r, r->a);
    soe_carry(r, true);
}
