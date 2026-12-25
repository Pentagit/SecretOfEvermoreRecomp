/*
 * $8C:E040 move_entity_by_pixel_offset, RTS, 16-bit A, 16-bit X and Y.
 * Move an entity by pixel offsets.
 *
 * Handler of script opcode 0xB9. What it does, why it exists and how scripts use it: the opcode entry
 * `knowledge/opcodes/b9.md`, served at `soe://rom/assets/scripts/opcodes/b9.md`.
 *
 * Drafted from the asm by tools/c-to-rom/draft.mts; the description is the knowledge entry's (confirmed).
 */
#include "soe.h"
#include "soe_ram.h"

void script_entity_operand_bind(soe_regs r);   /* $8C:EC8E */

SOE_WRAM_DB(move_entity_by_pixel_offset)

SOE_ENTRY_DB(move_entity_by_pixel_offset, 0x8CEA43, 0x8FAF48, 0x8FC2E4)

SOE_BIND(move_entity_by_pixel_offset, 0x8CE040, RTS)
{
    SOE_AT(0xE040);
    script_entity_operand_bind(soe_pass(r));
    soe_call_rtl(0x8CEA43u, r);   /* script_eval_expression */
    DP16(r, 0x46u) = r->a;
    soe_call_rtl(0x8CEA43u, r);   /* script_eval_expression */
    DP16(r, 0x48u) = r->a;
    if ((r->a | DP16(r, 0x46u)) == 0) {
        SOE_AT(0xE081);
        ABS16(r, SCRIPT_MOVE_COLLISION_RESULT_ADDR) = 1u;
        r->a = 1u;
        soe_nz16(r, r->a);
        soe_carry(r, true);
        return;
    }
    SOE_AT(0xE054);
    r->y = DP16(r, 0x4Cu);
    r->a = ABSI16(r, 0x0010u, r->y);
    r->p = (uint8_t)((r->p & ~SOE_N) | ((int16_t)r->a < 0 ? SOE_N : 0));
    soe_bit_imm(r, r->a, 8u);
    if ((r->a & 8u) != 0) {
        SOE_AT(0xE089);
        ABS16(r, SCRIPT_MOVE_COLLISION_RESULT_ADDR) = 0u;
        soe_carry(r, true);
        return;
    }
    SOE_AT(0xE05E);
    DP16(r, 0x46u) = (uint16_t)(ABSI16(r, 0x001Au, r->y) + DP16(r, 0x46u));
    soe_carry(r, false);
    r->a = soe_adc16(r, ABSI16(r, 0x001Cu, r->y), DP16(r, 0x48u));
    DP16(r, 0x48u) = r->a;
    r->a = ABSI16(r, 0x0010u, r->y) & 0xF7FFu;
    ABSI16(r, 0x0010u, r->y) = r->a;
    soe_nz16(r, r->a);
    soe_call_rtl(0x8FAF48u, r);   /* probe_metatile_collision */
    if (!(r->p & SOE_C)) {
        SOE_AT(0xE089);
        ABS16(r, SCRIPT_MOVE_COLLISION_RESULT_ADDR) = 0u;
        soe_carry(r, true);
        return;
    }
    SOE_AT(0xE07D);
    soe_call_rtl(0x8FC2E4u, r);   /* entity_set_position_with_z */
    SOE_AT(0xE081);
    ABS16(r, SCRIPT_MOVE_COLLISION_RESULT_ADDR) = 1u;
    r->a = 1u;
    soe_nz16(r, r->a);
    soe_carry(r, true);
}
