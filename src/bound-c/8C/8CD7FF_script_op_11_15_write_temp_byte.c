/*
 * $8C:D7FF script_op_11_15_write_temp_byte, RTS, 16-bit A, 16-bit X and Y.
 * Script opcodes 0x11 and 0x15 write a temporary byte.
 *
 * Opcodes `0x11` and `0x15` share this handler. It fetches a 16-bit destination offset, adds it to `$2834`, evaluates an
 * expression, stores the expression's low byte to the computed address through data bank `$7E`, and returns carry set
 * for same-turn continuation. The surrounding expression evaluator owns any pointer advancement caused by the expression
 * itself.
 *
 * Drafted from the asm by tools/c-to-rom/draft.mts; the description is the knowledge entry's (confirmed).
 */
#include "soe.h"
#include "soe_ram.h"

void sub_8CD807_bind(soe_regs r);   /* $8C:D807 */

SOE_ENTRY_DB(script_op_11_15_write_temp_byte, 0x8CD807)

SOE_BIND(script_op_11_15_write_temp_byte, 0x8CD7FF, RTS)
{
    SOE_AT(0xD7FF);
    r->a = 0x2834u;
    soe_nz16(r, r->a);
    sub_8CD807_bind(soe_pass(r));
}
