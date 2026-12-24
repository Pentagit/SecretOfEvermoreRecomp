/*
 * $8C:C609 wait_script_thread_ready_and_lock, RTL, 16-bit A, 16-bit X and Y.
 * Script thread ready check and cutscene lock acquirer.
 *
 * Waits for background script thread `$0B79` bit `$80` to finish executing before acquiring cutscene lock bit `$0040`
 * via `$8C:C55D`.
 *
 * Drafted from the asm by tools/c-to-rom/draft.mts; the description is the knowledge entry's (confirmed).
 */
#include "soe.h"
#include "soe_ram.h"

SOE_ENTRY_DB(wait_script_thread_ready_and_lock, 0x8EE41E)

SOE_BIND(wait_script_thread_ready_and_lock, 0x8CC609, RTL)
{
    SOE_AT(0xC609);
    r->a = ABS16(r, JOYPAD_EDGE_TRIGGER_MASK_ADDR);
    r->p = (uint8_t)((r->p & ~SOE_N) | ((int16_t)r->a < 0 ? SOE_N : 0));
    soe_bit_imm(r, r->a, 0x0040u);
    if ((r->a & 0x0040u) != 0) {
        SOE_AT(0xC626);
        return;
    }
    for (;;) {
        SOE_AT_LOOP(0xC611, r);
        soe_bit_imm(r, r->a, 0x0080u);
        if ((r->a & 0x0080u) == 0) {
            break;
        }
        SOE_AT(0xC616);
        soe_call_rtl(0x8EE41Eu, r);   /* per_frame_field_tick */
        r->a = ABS16(r, JOYPAD_EDGE_TRIGGER_MASK_ADDR);
        soe_nz16(r, r->a);
    }
    SOE_AT(0xC61F);
    r->a = 0x0040u;
    soe_nz16(r, r->a);
    soe_call_rtl(0x8CC55Du, r);   /* cutscene_dialogue_activate */
    SOE_AT(0xC626);
}
