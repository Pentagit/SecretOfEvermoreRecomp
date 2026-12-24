/*
 * $8C:D532 subtract_from_amount, RTS, 16-bit A, 16-bit X and Y.
 * Subtract an expression from a 24-bit amount.
 *
 * Handler of script opcode 0x85. What it does, why it exists and how scripts use it: the opcode entry
 * `knowledge/opcodes/85.md`, served at `soe://rom/assets/scripts/opcodes/85.md`.
 *
 * Drafted from the asm by tools/c-to-rom/draft.mts; the description is the knowledge entry's (confirmed).
 */
#include "soe.h"
#include "soe_ram.h"

SOE_ENTRY_DB(subtract_from_amount, 0x8CEA43)

SOE_BIND(subtract_from_amount, 0x8CD532, RTS)
{
    uint16_t saved_a;

    SOE_AT(0xD532);
    soe_call_rtl(0x8CEA43u, r);   /* script_eval_expression */
    saved_a = r->a;
    soe_call_rtl(0x8CEA43u, r);   /* script_eval_expression */
    soe_carry(r, true);
    r->a = soe_sbc16(r, LONG16(0x000AC6u + saved_a), DP16(r, 0x02u));
    LONG16(0x000AC6u + saved_a) = r->a;
    soe_set_a8(r, soe_sbc8(r, LONG8(0x000AC8u + saved_a), 0u));
    LONG8(0x000AC8u + saved_a) = SOE_A8(r);
    r->x = saved_a;
    soe_carry(r, true);
}
