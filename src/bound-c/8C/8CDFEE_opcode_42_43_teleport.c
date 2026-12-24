/**
 * Routine: $8C:DFEE (script_op_42_teleport_tile)
 * Bank: $8C (ROM Offset: $0CDFEE)
 * Calling convention: RTS
 */

#include "soe.h"
#include "soe_ram.h"

void script_entity_operand_bind(soe_regs r);   /* $8C:EC8E */
void entity_set_position_with_z_bind(soe_regs r);   /* $8F:C2E4 */


SOE_WRAM_DB(script_op_42_teleport_tile)

SOE_ENTRY_DB(script_op_42_teleport_tile, 0x8FC2D1, 0x8FC2E4)

/* The body is a draft (tools/c-to-rom/draft.mts --replace): the hand-written one was off where the recordings do not go
 * (the recomp's bind check: registers, flags or clocks). */
SOE_BIND(script_op_42_teleport_tile, 0x8CDFEE, RTS)
{
    SOE_AT(0xDFEE);
    script_entity_operand_bind(soe_pass(r));
    r->a = LONG16(SOE_DPPTR(r, 0x82u));
    DP16(r, 0x82u)++;
    DP16(r, 0x82u)++;
    DP16(r, 0x46u) = (uint16_t)((r->a & 0x00FFu) << 3);
    DP16(r, 0x48u) = (uint16_t)((r->a >> 8) << 3);
    soe_carry(r, (((r->a >> 8) << 2) & 0x8000u) != 0);
    SOE_AT(0xE01D);
    r->y = DP16(r, 0x4Cu);
    r->a = ABSI16(r, 0x0010u, r->y);
    r->p = (uint8_t)((r->p & ~SOE_N) | ((int16_t)r->a < 0 ? SOE_N : 0));
    soe_bit_imm(r, r->a, 8u);
    if ((r->a & 8u) != 0) {
        SOE_AT(0xE030);
        soe_carry(r, true);
        return;
    }
    SOE_AT(0xE027);
    r->a = ABS16(r, QUEUED_ROOM_EXIT_TRIGGER_0_ADDR);
    soe_nz16(r, r->a);
    if ((int16_t)r->a >= 0) {
        SOE_AT(0xE032);
        DP16(r, 0x44u) = r->a;
        ABS16(r, QUEUED_ROOM_EXIT_TRIGGER_0_ADDR) = 0xFFFFu;
        r->a = 0xFFFFu;
        soe_nz16(r, r->a);
        entity_set_position_with_z_bind(soe_pass(r));
        soe_carry(r, true);
        return;
    }
    SOE_AT(0xE02C);
    soe_call_rtl(0x8FC2D1u, r);   /* entity_set_position */
    SOE_AT(0xE030);
    soe_carry(r, true);
}
