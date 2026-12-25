/*
 * $8C:DA88 script_op_9d_walk_to, RTS, 16-bit A, 16-bit X and Y.
 * Script opcode 0x9D: walk an entity to a point.
 *
 * Handler of script opcode 0x9D. What it does, why it exists and how scripts use it: the opcode entry
 * `knowledge/opcodes/9d.md`, served at `soe://rom/assets/scripts/opcodes/9d.md`.
 *
 * Drafted from the asm by tools/c-to-rom/draft.mts; the description is the knowledge entry's (confirmed).
 */
#include "soe.h"
#include "soe_ram.h"

void script_entity_operand_bind(soe_regs r);   /* $8C:EC8E */
void script_face_target_or_jitter_bind(soe_regs r);   /* $8C:DAA6 */

SOE_ENTRY_DB(script_op_9d_walk_to, 0x8CEA43, 0x8CDAA6)

SOE_BIND(script_op_9d_walk_to, 0x8CDA88, RTS)
{
    SOE_AT(0xDA88);
    SOE_AT(0xDA90);
    script_entity_operand_bind(soe_pass(r));
    soe_call_rtl(0x8CEA43u, r);   /* script_eval_expression */
    DP16(r, 0x46u) = r->a;
    soe_call_rtl(0x8CEA43u, r);   /* script_eval_expression */
    DP16(r, 0x48u) = r->a;
    DP16(r, 0x12u) = 0u;
    r->a = 0u;
    soe_nz16(r, r->a);
    script_face_target_or_jitter_bind(soe_pass(r));
}
