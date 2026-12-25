/*
 * $8C:D99E script_op_52_message, RTS, 16-bit A, 16-bit X and Y.
 * Script opcode 0x52 — message.
 *
 * Handler of script opcode 0x52. If `$7E:23D3` is zero and bit 15 of `$7E:0B2B` is clear, resets the subtitle
 * queue/window, then resolves a 16-bit string key through `$8C:CD33` and enqueues the resulting far pointer through
 * `$8C:C521`. It returns carry set. The host-side model is documented in
 * `docs/disassembly/script-vm/opcode-52-subtext.md`.
 *
 * Drafted from the asm by tools/c-to-rom/draft.mts; the description is the knowledge entry's (confirmed).
 */
#include "soe.h"
#include "soe_ram.h"

void cutscene_script_enqueue_bind(soe_regs r);   /* $8C:C521 */

SOE_OWN_DB(script_op_52_message)

SOE_BIND(script_op_52_message, 0x8CD99E, RTS)
{
    uint8_t caller_db;

    SOE_AT(0xD99E);
    caller_db = r->db;
    r->db = 0x80u;
    if (RAM16(SUBTITLE_ACTIVE_FLAG_ADDR) == 0) {
        SOE_AT(0xD9AA);
        r->a = RAM16(CHOICE_PROMPT_STATE_ADDR);
        soe_nz16(r, r->a);
        if ((int16_t)r->a >= 0) {
            SOE_AT(0xD9AF);
            soe_call_rtl(0x8CC4F6u, r);   /* cutscene_dialogue_queue_reset */
        }
    }
    SOE_AT(0xD9B3);
    r->a = LONG16(SOE_DPPTR(r, 0x82u));
    DP16(r, 0x82u)++;
    DP16(r, 0x82u)++;
    soe_nz16(r, DP16(r, 0x82u));
    soe_call_rtl(0x8CCD33u, r);   /* string_resolve_and_decompress */
    cutscene_script_enqueue_bind(soe_pass(r));
    r->db = caller_db;
    soe_nz8(r, caller_db);
    soe_carry(r, true);
}
