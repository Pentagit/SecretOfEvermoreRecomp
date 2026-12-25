/*
 * $8C:DC56 script_op_91_set_brightness, RTS, 16-bit A, 16-bit X and Y.
 * Script opcode 0x91 — set brightness.
 *
 * Handler of script opcode 0x91. What it does, why it exists and how scripts use it: the opcode entry
 * `knowledge/opcodes/91.md`, served at `soe://rom/assets/scripts/opcodes/91.md`.
 *
 * Drafted from the asm by tools/c-to-rom/draft.mts; the description is the knowledge entry's (confirmed).
 */
#include "soe.h"
#include "soe_ram.h"

void camera_center_and_clamp_bind(soe_regs r);   /* $90:94AB */

SOE_ENTRY_DB(script_op_91_set_brightness, 0x9094AB, 0x8CEA43)

SOE_BIND(script_op_91_set_brightness, 0x8CDC56, RTS)
{
    SOE_AT(0xDC56);
    r->a = ABS16(r, JOYPAD1_HELD_ADDR + 1u);
    soe_nz16(r, r->a);
    if ((int16_t)r->a >= 0) {
        SOE_AT(0xDC5B);
        soe_bit_imm(r, r->a, 0x0F00u);
        if ((r->a & 0x0F00u) != 0) {
            SOE_AT(0xDC6B);
            soe_call_rtl(0x8CEA43u, r);   /* script_eval_expression */
            ABS16(r, JOYPAD1_TRIGGERED_ADDR) = r->a;
            soe_carry(r, true);
            return;
        }
        SOE_AT(0xDC60);
        soe_call_rtl(0x8085D8u, r);   /* wait_for_frame_and_prep_input_filter */
    }
    SOE_AT(0xDC64);
    camera_center_and_clamp_bind(soe_pass(r));
    ABS16(r, JOYPAD1_TRIGGERED_ADDR) = 0u;
    SOE_AT(0xDC6B);
    soe_call_rtl(0x8CEA43u, r);   /* script_eval_expression */
    ABS16(r, JOYPAD1_TRIGGERED_ADDR) = r->a;
    soe_carry(r, true);
}
