/*
 * $8C:C5E2 wait_cutscene_script_completion, RTL, 16-bit A, 16-bit X and Y.
 * Cutscene and event script execution wait loop.
 *
 * Blocks until an active cutscene or event script completes execution. Polls cutscene status word `$0B79`: while bit
 * `$40` (cutscene active) remains asserted, repeatedly advances the game engine by calling `$8E:E41E`, returning when
 * the script finishes and clears the flag.
 *
 * Drafted from the asm by tools/c-to-rom/draft.mts; the description is the knowledge entry's (confirmed).
 */
#include "soe.h"
#include "soe_ram.h"

void cutscene_pause_activate_bind(soe_regs r);   /* $8C:C543 */

SOE_ENTRY_DB(wait_cutscene_script_completion, 0x8EE41E)

SOE_BIND(wait_cutscene_script_completion, 0x8CC5E2, RTL)
{
    SOE_AT(0xC5E2);
    cutscene_pause_activate_bind(soe_pass(r));
    soe_call_rtl(0x8CC4F6u, r);   /* cutscene_dialogue_queue_reset */
    r->a = ABS16(r, JOYPAD_EDGE_TRIGGER_MASK_ADDR);
    r->p = (uint8_t)((r->p & ~SOE_N) | ((int16_t)r->a < 0 ? SOE_N : 0));
    soe_bit_imm(r, r->a, 0x0040u);
    if ((r->a & 0x0040u) == 0) {
        SOE_AT(0xC5F2);
        soe_bit_imm(r, r->a, 0xFFBFu);
        if ((r->a & 0xFFBFu) != 0) {
            SOE_AT(0xC608);
            return;
        }
    }
    for (;;) {
        SOE_AT_LOOP(0xC5F7, r);
        soe_bit_imm(r, r->a, 0x0040u);
        if ((r->a & 0x0040u) == 0) {
            break;
        }
        SOE_AT(0xC5FC);
        soe_call_rtl(0x8EE41Eu, r);   /* per_frame_field_tick */
        r->a = ABS16(r, JOYPAD_EDGE_TRIGGER_MASK_ADDR);
        soe_nz16(r, r->a);
    }
    SOE_AT(0xC605);
    r->a = 0x0080u;
    soe_nz16(r, r->a);
    SOE_AT(0xC608);
}
