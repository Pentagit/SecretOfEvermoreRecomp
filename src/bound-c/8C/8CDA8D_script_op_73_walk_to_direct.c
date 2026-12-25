/*
 * $8C:DA8D script_op_73_walk_to_direct, RTS, 16-bit A, 16-bit X and Y.
 * Script opcode 0x73: walk an entity to a point, ignoring terrain.
 *
 * Handler of script opcode 0x73. What it does, why it exists and how scripts use it: the opcode entry
 * `knowledge/opcodes/73.md`, served at `soe://rom/assets/scripts/opcodes/73.md`.
 *
 * Drafted from the asm by tools/c-to-rom/draft.mts; the description is the knowledge entry's (confirmed).
 */
#include "soe.h"
#include "soe_ram.h"

void script_entity_operand_bind(soe_regs r);   /* $8C:EC8E */
void script_face_target_or_jitter_bind(soe_regs r);   /* $8C:DAA6 */

SOE_ENTRY_DB(script_op_73_walk_to_direct, 0x8CEA43, 0x8CDAA6)

SOE_BIND(script_op_73_walk_to_direct, 0x8CDA8D, RTS)
{
    SOE_AT(0xDA8D);
    script_entity_operand_bind(soe_pass(r));
    soe_call_rtl(0x8CEA43u, r);   /* script_eval_expression */
    DP16(r, 0x46u) = r->a;
    soe_call_rtl(0x8CEA43u, r);   /* script_eval_expression */
    DP16(r, 0x48u) = r->a;
    DP16(r, 0x12u) = 1u;
    r->a = 1u;
    soe_nz16(r, r->a);
    script_face_target_or_jitter_bind(soe_pass(r));
}
