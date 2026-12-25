/*
 * $8C:DDB0 script_op_4e_bind_entity, RTS, 16-bit A, 16-bit X and Y.
 * Script opcode 0x4e — bind entity.
 *
 * Handler of script opcode 0x4E. It decrements the old bound entity's `+$3E` reference count when nonzero, increments
 * the evaluated entity's `+$3E` count when nonzero, stores the new entity address at the current slot's `+$0D`, and
 * returns carry set. The host-side model is documented in `docs/disassembly/script-vm/opcode-4e-bind-entity.md`.
 *
 * Drafted from the asm by tools/c-to-rom/draft.mts; the description is the knowledge entry's (likely).
 */
#include "soe.h"
#include "soe_ram.h"

void script_entity_operand_bind(soe_regs r);   /* $8C:EC8E */

SOE_BIND(script_op_4e_bind_entity, 0x8CDDB0, RTS)
{
    SOE_AT(0xDDB0);
    script_entity_operand_bind(soe_pass(r));
    r->y = DP16(r, 0x7Eu);
    r->x = ABSI16(r, 0x000Du, r->y);
    if (r->x != 0) {
        SOE_AT(0xDDBB);
        ABSI16(r, 0x003Eu, r->x)--;
    }
    SOE_AT(0xDDBE);
    r->x = DP16(r, 0x4Cu);
    if (r->x == 0) {
        SOE_AT(0xDDC5);
        ABSI16(r, 0x000Du, r->y) = r->x;
        r->a = r->x;
        soe_nz16(r, r->a);
        soe_carry(r, true);
        return;
    }
    SOE_AT(0xDDC2);
    ABSI16(r, 0x003Eu, r->x)++;
    SOE_AT(0xDDC5);
    ABSI16(r, 0x000Du, r->y) = r->x;
    r->a = r->x;
    soe_nz16(r, r->a);
    soe_carry(r, true);
}
