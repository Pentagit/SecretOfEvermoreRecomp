/*
 * $8C:DD41 decrement_entity_reference, RTS, 16-bit A, 16-bit X and Y.
 * Decrement an entity reference count.
 *
 * Handler of script opcode 0x9C. What it does, why it exists and how scripts use it: the opcode entry
 * `knowledge/opcodes/9c.md`, served at `soe://rom/assets/scripts/opcodes/9c.md`.
 *
 * Drafted from the asm by tools/c-to-rom/draft.mts; the description is the knowledge entry's (confirmed).
 */
#include "soe.h"
#include "soe_ram.h"

void script_entity_operand_bind(soe_regs r);   /* $8C:EC8E */

SOE_BIND(decrement_entity_reference, 0x8CDD41, RTS)
{
    SOE_AT(0xDD41);
    script_entity_operand_bind(soe_pass(r));
    ABSI16(r, 0x003Eu, r->y)--;
    r->x = r->y;
    soe_nz16(r, ABSI16(r, 0x003Eu, r->y));
    soe_carry(r, true);
}
