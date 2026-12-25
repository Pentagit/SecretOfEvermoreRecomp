/*
 * $8C:E385 script_op_8d, RTS, 16-bit A, 16-bit X and Y.
 * Script opcode 0x8d.
 *
 * Handler of script opcode 0x8D. What it does, why it exists and how scripts use it: the opcode entry
 * `knowledge/opcodes/8d.md`, served at `soe://rom/assets/scripts/opcodes/8d.md`.
 *
 * Drafted from the asm by tools/c-to-rom/draft.mts; the description is the knowledge entry's (confirmed).
 */
#include "soe.h"
#include "soe_ram.h"

void screen_shake_start_bind(soe_regs r);   /* $90:9897 */

SOE_BIND(script_op_8d, 0x8CE385, RTS)
{
    SOE_AT(0xE385);
    r->a = LONG16(SOE_DPPTR(r, 0x82u));
    DP16(r, 0x82u)++;
    r->a &= 0x00FFu;
    soe_nz16(r, r->a);
    if (r->a == 0) {
        SOE_AT(0xE394);
        soe_call_rtl(0x90988Eu, r);   /* screen_shake_stop */
        soe_carry(r, true);
        return;
    }
    SOE_AT(0xE38E);
    screen_shake_start_bind(soe_pass(r));
    soe_carry(r, true);
}
