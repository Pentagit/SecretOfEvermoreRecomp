/*
 * $8C:DF0D script_op_70_face_towards_entity, RTS, 16-bit A, 16-bit X and Y.
 * Script opcode 0x70 — face towards entity.
 *
 * Handler of script opcode 0x70. What it does, why it exists and how scripts use it: the opcode entry
 * `knowledge/opcodes/70.md`, served at `soe://rom/assets/scripts/opcodes/70.md`.
 *
 * Drafted from the asm by tools/c-to-rom/draft.mts; the description is the knowledge entry's (confirmed).
 */
#include "soe.h"
#include "soe_ram.h"

void script_entity_operand_bind(soe_regs r);   /* $8C:EC8E */

SOE_ENTRY_DB(script_op_70_face_towards_entity, 0x8CDF33)

SOE_BIND(script_op_70_face_towards_entity, 0x8CDF0D, RTS)
{
    uint16_t saved_y;

    SOE_AT(0xDF0D);
    script_entity_operand_bind(soe_pass(r));
    saved_y = r->y;
    script_entity_operand_bind(soe_pass(r));
    r->x = saved_y;
    soe_nz16(r, r->x);
    soe_call_rtl(0x8CDF33u, r);   /* entity_compute_facing_towards */
    soe_carry(r, true);
}
