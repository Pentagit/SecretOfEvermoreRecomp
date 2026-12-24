/*
 * $8C:DB2A script_op_2c_freeze_mask, RTS, 16-bit A, 16-bit X and Y.
 * Script opcode 0x2c freezes entities by mask.
 *
 * The handler conditionally freezes the current thread's bound entity, Boy, then Dog according to operand bits `0x08`,
 * `0x01`, and `0x02`, respectively. Before each `$8F:CD78` call it stores the selected entity pointer in DP `$4C`.
 *
 * Drafted from the asm by tools/c-to-rom/draft.mts; the description is the knowledge entry's (confirmed).
 */
#include "soe.h"
#include "soe_ram.h"

void freeze_characters_bind(soe_regs r);   /* $8C:DB31 */

SOE_ENTRY_DB(script_op_2c_freeze_mask, 0x8CDB31)

SOE_BIND(script_op_2c_freeze_mask, 0x8CDB2A, RTS)
{
    SOE_AT(0xDB2A);
    r->a = LONG16(SOE_DPPTR(r, 0x82u));
    DP16(r, 0x82u)++;
    r->a &= 0x00FFu;
    soe_nz16(r, r->a);
    freeze_characters_bind(soe_pass(r));
}
