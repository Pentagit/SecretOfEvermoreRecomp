/*
 * $8C:E85D script_op_b6_palette_cycle, RTS, 16-bit A, 16-bit X and Y.
 * Script opcode 0xB6: start a palette cycle.
 *
 * Handler of script opcode 0xB6. What it does, why it exists and how scripts use it: the opcode entry
 * `knowledge/opcodes/b6.md`, served at `soe://rom/assets/scripts/opcodes/b6.md`.
 *
 * Drafted from the asm by tools/c-to-rom/draft.mts; the description is the knowledge entry's (likely).
 */
#include "soe.h"
#include "soe_ram.h"

void palette_cycle_setup_bind(soe_regs r);   /* $90:D50F */

SOE_ENTRY_DB(script_op_b6_palette_cycle, 0x8CEA43, 0x8CE899)

SOE_BIND(script_op_b6_palette_cycle, 0x8CE85D, RTS)
{
    uint16_t saved_a;
    uint16_t saved_a_2;
    uint16_t saved_a_3;

    SOE_AT(0xE85D);
    soe_call_rtl(0x8CEA43u, r);   /* script_eval_expression */
    saved_a = r->a;
    soe_call_rtl(0x8CE899u, r);   /* alchemy_spell_palette_cycle_update */
    soe_call_rtl(0x8CEA43u, r);   /* script_eval_expression */
    saved_a_2 = r->a;
    soe_call_rtl(0x8CEA43u, r);   /* script_eval_expression */
    saved_a_3 = r->a;
    soe_call_rtl(0x8CEA43u, r);   /* script_eval_expression */
    DP16(r, 0x08u) = r->a;
    soe_carry(r, true);
    r->a = soe_sbc16(r, saved_a_3, saved_a_2);
    DP16(r, 0x06u) = (uint16_t)(r->a + 1u);
    DP16(r, 0x04u) = saved_a_2;
    r->a = (uint16_t)(saved_a << 1);
    DP16(r, 0x02u) = r->a;
    soe_nz16(r, r->a);
    soe_carry(r, (saved_a & 0x8000u) != 0);
    palette_cycle_setup_bind(soe_pass(r));
    soe_carry(r, true);
}
