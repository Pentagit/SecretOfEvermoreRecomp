/*
 * $8C:D588 add_to_amount, RTS, 16-bit A, 16-bit X and Y.
 * Add an expression to a 24-bit amount.
 *
 * Handler of script opcode 0x84. What it does, why it exists and how scripts use it: the opcode entry
 * `knowledge/opcodes/84.md`, served at `soe://rom/assets/scripts/opcodes/84.md`.
 *
 * Drafted from the asm by tools/c-to-rom/draft.mts; the description is the knowledge entry's (confirmed).
 */
#include "soe.h"
#include "soe_ram.h"

SOE_ENTRY_DB(add_to_amount, 0x8CEA43)

SOE_BIND(add_to_amount, 0x8CD588, RTS)
{
    uint16_t saved_a;

    SOE_AT(0xD588);
    soe_call_rtl(0x8CEA43u, r);   /* script_eval_expression */
    saved_a = r->a;
    soe_call_rtl(0x8CEA43u, r);   /* script_eval_expression */
    soe_carry(r, false);
    r->a = soe_adc16(r, r->a, LONG16(0x000AC6u + saved_a));
    LONG16(0x000AC6u + saved_a) = r->a;
    r->a = r->d;
    soe_set_a8(r, soe_adc8(r, (uint8_t)r->d, LONG8(0x000AC8u + saved_a)));
    LONG8(0x000AC8u + saved_a) = SOE_A8(r);
    r->x = saved_a;
    soe_carry(r, true);
}
