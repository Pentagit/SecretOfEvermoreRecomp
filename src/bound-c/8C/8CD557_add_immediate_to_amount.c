/*
 * $8C:D557 add_immediate_to_amount, RTS, 16-bit A, 16-bit X and Y.
 * Add an immediate 24-bit value to an amount.
 *
 * Handler of script opcode 0x7C. What it does, why it exists and how scripts use it: the opcode entry
 * `knowledge/opcodes/7c.md`, served at `soe://rom/assets/scripts/opcodes/7c.md`.
 *
 * Drafted from the asm by tools/c-to-rom/draft.mts; the description is the knowledge entry's (confirmed).
 */
#include "soe.h"
#include "soe_ram.h"

SOE_ENTRY_DB(add_immediate_to_amount, 0x8CEA43)

SOE_BIND(add_immediate_to_amount, 0x8CD557, RTS)
{
    SOE_AT(0xD557);
    soe_call_rtl(0x8CEA43u, r);   /* script_eval_expression */
    r->x = r->a;
    SOE_LOAD(0xD55B, r->x);
    r->a = LONG16(SOE_DPPTR(r, 0x82u));
    DP16(r, 0x82u)++;
    DP16(r, 0x82u)++;
    DP16(r, 0x02u) = r->a;
    r->a = LONG16(SOE_DPPTR(r, 0x82u));
    DP16(r, 0x82u)++;
    DP16(r, 0x04u) = r->a & 0x00FFu;
    soe_carry(r, false);
    r->a = soe_adc16(r, DP16(r, 0x02u), LONG16(0x000AC6u + r->x));
    LONG16(0x000AC6u + r->x) = r->a;
    soe_set_a8(r, soe_adc8(r, DP8(r, 0x04u), LONG8(0x000AC8u + r->x)));
    LONG8(0x000AC8u + r->x) = SOE_A8(r);
    soe_carry(r, true);
}
