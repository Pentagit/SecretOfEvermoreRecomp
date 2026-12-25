/*
 * $8C:D9FD script_op_50_text_in_window, RTS, 16-bit A, 16-bit X and Y.
 * Script opcode 0x50 — text in window.
 *
 * Handler of script opcode 0x50. It resolves a selected window record, consumes a 16-bit dialogue string key, unpacks
 * the string through `$8C:CCF5`, and renders it through `$8C:9E03`. The host-side model is documented in
 * `docs/disassembly/script-vm/opcode-50-51-text.md`.
 *
 * Drafted from the asm by tools/c-to-rom/draft.mts; the description is the knowledge entry's (confirmed).
 */
#include "soe.h"
#include "soe_ram.h"

void script_window_record_operand_bind(soe_regs r);   /* $8C:D967 */
void decode_dialogue_string_key_bind(soe_regs r);   /* $8C:CCF5 */

SOE_OWN_DB(script_op_50_text_in_window)

SOE_BIND(script_op_50_text_in_window, 0x8CD9FD, RTS)
{
    uint8_t caller_db;

    SOE_AT(0xD9FD);
    caller_db = r->db;
    r->db = 0x80u;
    soe_nz8(r, 0x80u);
    script_window_record_operand_bind(soe_pass(r));
    DP16(r, 0x8Eu) = r->a;
    SOE_AT(0xDA15);
    r->a = LONG16(SOE_DPPTR(r, 0x82u));
    DP16(r, 0x82u)++;
    DP16(r, 0x82u)++;
    soe_nz16(r, DP16(r, 0x82u));
    decode_dialogue_string_key_bind(soe_pass(r));
    r->y = DP16(r, 0x8Eu);
    soe_nz16(r, r->y);
    soe_call_rtl(0x8C9E03u, r);   /* dialogue_format_and_append_line */
    r->db = caller_db;
    soe_nz8(r, caller_db);
    soe_carry(r, true);
}
