/*
 * $8C:DAD4 script_op_2d_unfreeze_mask, RTS, 16-bit A, 16-bit X and Y.
 * Script opcode 0x2d unfreezes entities by mask.
 *
 * The handler reads an operand mask and unfreezes the current thread's bound entity, Boy, then Dog according to bits
 * `0x08`, `0x01`, and `0x02`. Before each `$8F:CD4D` call it stores the selected entity pointer in DP `$4C`.
 *
 * Drafted from the asm by tools/c-to-rom/draft.mts; the description is the knowledge entry's (confirmed).
 */
#include "soe.h"
#include "soe_ram.h"

SOE_ENTRY_DB(script_op_2d_unfreeze_mask, 0x8CDADB)

SOE_BIND(script_op_2d_unfreeze_mask, 0x8CDAD4, RTS)
{
    SOE_AT(0xDAD4);
    r->a = LONG16(SOE_DPPTR(r, 0x82u));
    DP16(r, 0x82u)++;
    r->a &= 0x00FFu;
    soe_nz16(r, r->a);
    soe_call_rts(0x8CDADBu, r);   /* unfreeze_characters */
}
