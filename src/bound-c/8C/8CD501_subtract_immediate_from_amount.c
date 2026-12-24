/*
 * $8C:D501 subtract_immediate_from_amount, RTS, 16-bit A, 16-bit X and Y.
 * Subtract an immediate 24-bit value from an amount.
 *
 * Handler of script opcode 0x7D. What it does, why it exists and how scripts use it: the opcode entry
 * `knowledge/opcodes/7d.md`, served at `soe://rom/assets/scripts/opcodes/7d.md`.
 *
 * Drafted from the asm by tools/c-to-rom/draft.mts; the description is the knowledge entry's (confirmed).
 */
#include "soe.h"
#include "soe_ram.h"

SOE_ENTRY_DB(subtract_immediate_from_amount, 0x8CEA43)

SOE_BIND(subtract_immediate_from_amount, 0x8CD501, RTS)
{
    SOE_AT(0xD501);
    soe_call_rtl(0x8CEA43u, r);   /* script_eval_expression */
    r->x = r->a;
    SOE_LOAD(0xD505, r->x);
    r->a = LONG16(SOE_DPPTR(r, 0x82u));
    DP16(r, 0x82u)++;
    DP16(r, 0x82u)++;
    DP16(r, 0x02u) = r->a;
    r->a = LONG16(SOE_DPPTR(r, 0x82u));
    DP16(r, 0x82u)++;
    DP16(r, 0x04u) = r->a & 0x00FFu;
    soe_carry(r, true);
    r->a = soe_sbc16(r, LONG16(0x000AC6u + r->x), DP16(r, 0x02u));
    LONG16(0x000AC6u + r->x) = r->a;
    soe_set_a8(r, soe_sbc8(r, LONG8(0x000AC8u + r->x), DP8(r, 0x04u)));
    LONG8(0x000AC8u + r->x) = SOE_A8(r);
    soe_carry(r, true);
}
