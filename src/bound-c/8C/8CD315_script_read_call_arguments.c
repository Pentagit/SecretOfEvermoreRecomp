/*
 * $8C:D315 script_read_call_arguments, RTS, 16-bit A, 16-bit X and Y.
 * Script VM — read call arguments.
 *
 * Reads the argument list of opcodes `0xAF`-`0xB4`: a count n, then n expressions, stored as words at `$0E80`, `$0E82`,
 * ... for the called script to read. Called by JSR from those handlers before they read their call target.
 *
 * Drafted from the asm by tools/c-to-rom/draft.mts; the description is the knowledge entry's (confirmed).
 */
#include "soe.h"
#include "soe_ram.h"

SOE_ENTRY_DB(script_read_call_arguments, 0x8CEA43)

SOE_BIND(script_read_call_arguments, 0x8CD315, RTS)
{
    uint16_t saved_a;
    uint16_t saved_x;

    SOE_AT(0xD315);
    r->a = LONG16(SOE_DPPTR(r, 0x82u));
    DP16(r, 0x82u)++;
    r->a &= 0x00FFu;
    r->x = 0u;
    soe_nz16(r, r->x);
    do {
        SOE_AT_LOOP(0xD31F, r);
        saved_a = r->a;
        SOE_PUSH(0xD31F, saved_a);
        saved_x = r->x;
        SOE_PUSH(0xD320, saved_x);
        soe_call_rtl(0x8CEA43u, r);   /* script_eval_expression */
        LONG16(0x000E80u + saved_x) = r->a;
        r->a = (uint16_t)(saved_a - 1u);
        r->x = (uint16_t)(saved_x + 2u);
        soe_nz16(r, r->a);
    } while (r->a != 0);
    SOE_AT(0xD330);
}
