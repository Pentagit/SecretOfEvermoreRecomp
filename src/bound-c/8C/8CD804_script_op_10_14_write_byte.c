/*
 * $8C:D804 script_op_10_14_write_byte, RTS, 16-bit A, 16-bit X and Y.
 * Script opcodes 0x10, 0x14 — write byte.
 *
 * The shared handler writes the low byte of an expression to `$7E:2258 + u16 offset`. Opcodes `0x10` and `0x14` use the
 * same routine and continue in the same turn.
 *
 * Drafted from the asm by tools/c-to-rom/draft.mts; the description is the knowledge entry's (confirmed).
 */
#include "soe.h"
#include "soe_ram.h"

void sub_8CD807_bind(soe_regs r);   /* $8C:D807 */

SOE_ENTRY_DB(script_op_10_14_write_byte, 0x8CD807)

SOE_BIND(script_op_10_14_write_byte, 0x8CD804, RTS)
{
    SOE_AT(0xD804);
    r->a = 0x2258u;
    soe_nz16(r, r->a);
    sub_8CD807_bind(soe_pass(r));
}
