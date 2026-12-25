/*
 * $8C:D7D1 script_op_18_1c_write_word, RTS, 16-bit A, 16-bit X and Y.
 * Script opcodes 0x18, 0x1c — write word.
 *
 * The shared handler reads a 16-bit offset, evaluates an expression, and writes the resulting word to `$7E:2258 +
 * offset`. Opcodes `0x18` and `0x1C` use this routine and continue in the same turn.
 *
 * Drafted from the asm by tools/c-to-rom/draft.mts; the description is the knowledge entry's (verified).
 */
#include "soe.h"
#include "soe_ram.h"

void sub_8CD7D4_bind(soe_regs r);   /* $8C:D7D4 */

SOE_ENTRY_DB(script_op_18_1c_write_word, 0x8CD7D4)

SOE_BIND(script_op_18_1c_write_word, 0x8CD7D1, RTS)
{
    SOE_AT(0xD7D1);
    r->a = 0x2258u;
    soe_nz16(r, r->a);
    sub_8CD7D4_bind(soe_pass(r));
}
