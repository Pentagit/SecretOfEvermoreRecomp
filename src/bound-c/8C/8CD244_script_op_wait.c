/*
 * $8C:D244 script_op_wait, RTS, 16-bit A, 16-bit X and Y.
 * Script opcode 0x2e — wait for an entity, the text box or the camera.
 *
 * Handler of script opcode 0x2E. What it does, why it exists and how scripts use it: the opcode entry
 * `knowledge/opcodes/2e.md`, served at `soe://rom/assets/scripts/opcodes/2e.md`.
 *
 * Drafted from the asm by tools/c-to-rom/draft.mts; the description is the knowledge entry's (confirmed).
 */
#include "soe.h"
#include "soe_ram.h"

void sub_8CD291_bind(soe_regs r);   /* $8C:D291 */

SOE_WRAM_DB(script_op_wait)

SOE_ENTRY_DB(script_op_wait, 0x8CEA43, 0x8CD291)

SOE_BIND(script_op_wait, 0x8CD244, RTS)
{
    SOE_AT(0xD244);
    soe_call_rtl(0x8CEA43u, r);   /* script_eval_expression */
    soe_cmp16(r, r->a, 0x2000u);
    if (r->a < 0x2000u) {
        SOE_AT(0xD299);
        r->y = DP16(r, 0x7Eu);
        if ((r->a & 0x0100u) != 0) {
            SOE_AT(0xD2CE);
            r->a &= 0x00FFu;
            soe_cmp16(r, r->a, ABS16(r, ROOM_OBJECTS_COUNT_ADDR));
            if (r->a >= ABS16(r, ROOM_OBJECTS_COUNT_ADDR)) {
                SOE_AT(0xD2DF);
                soe_carry(r, false);
                return;
            }
            SOE_AT(0xD2D6);
            ABSI16(r, 0x0005u, r->y) = r->a;
            ABSI16(r, 0x0003u, r->y) = 0x000Au;
            r->a = 0x000Au;
            soe_nz16(r, r->a);
            SOE_AT(0xD2DF);
            soe_carry(r, false);
            return;
        }
        SOE_AT(0xD2A0);
        r->a--;
        if (r->a == 0) {
            SOE_AT(0xD2A8);
            r->a = ABS16(r, TRIGGER_SCRIPT_LOCK_ADDR);
            soe_nz16(r, r->a);
            if ((int16_t)r->a < 0) {
                SOE_AT(0xD2DF);
                soe_carry(r, false);
                return;
            }
            SOE_AT(0xD2AD);
            ABSI16(r, 0x0005u, r->y) = r->a;
            ABSI16(r, 0x0003u, r->y) = 8u;
            r->a = 8u;
            soe_nz16(r, r->a);
            soe_carry(r, false);
            return;
        }
        SOE_AT(0xD2A3);
        r->a--;
        soe_nz16(r, r->a);
        if (r->a == 0) {
            SOE_AT(0xD2B8);
            ABSI8(r, 0x0005u, r->y) = DP8(r, 0xBFu);
            ABSI8(r, 0x0006u, r->y) = DP8(r, 0xC1u);
            soe_set_a8(r, DP8(r, 0xC1u));
            ABSI16(r, 0x0003u, r->y) = 0x000Cu;
            r->a = 0x000Cu;
            soe_nz16(r, r->a);
            soe_carry(r, false);
            return;
        }
        SOE_AT(0xD2A6);
        SOE_AT(0xD28F);
        soe_carry(r, false);
        return;
    }
    SOE_AT(0xD24D);
    r->x = ABSI16(r, 0x006Cu, r->a);
    r->y = r->a;
    if ((int16_t)r->x >= 0) {
        SOE_AT(0xD253);
        r->a = ABSI16(r, WAYPOINT_NODE_COORDS_PRE_PAD_ADDR, r->x);
        soe_cmp16(r, r->a, DP16(r, 0x7Eu));
        if (r->a == DP16(r, 0x7Eu)) {
            SOE_AT(0xD25A);
            ABSI16(r, WAYPOINT_NODE_COORDS_PRE_PAD_ADDR + 2u, r->x) = 0x0010u;
            r->x = DP16(r, 0x7Eu);
            ABSI16(r, 0x0005u, r->x) = 0x0010u;
            r->a = 0x0010u;
            soe_nz16(r, r->x);
            sub_8CD291_bind(soe_pass(r));
            return;
        }
    }
    SOE_AT(0xD267);
    r->a = ABSI16(r, 0x0010u, r->y);
    r->p = (uint8_t)((r->p & ~SOE_N) | ((int16_t)r->a < 0 ? SOE_N : 0));
    soe_bit_imm(r, r->a, 0x0100u);
    if ((r->a & 0x0100u) == 0) {
        SOE_AT(0xD28F);
        soe_carry(r, false);
        return;
    }
    SOE_AT(0xD26F);
    soe_bit_imm(r, r->a, 0x0040u);
    if ((r->a & 0x0040u) == 0) {
        SOE_AT(0xD28F);
        soe_carry(r, false);
        return;
    }
    SOE_AT(0xD274);
    soe_bit_imm(r, r->a, 0x2001u);
    if ((r->a & 0x2001u) != 0) {
        SOE_AT(0xD28F);
        soe_carry(r, false);
        return;
    }
    SOE_AT(0xD279);
    r->a = ABSI16(r, 0x0088u, r->y);
    soe_nz16(r, r->a);
    if (r->a != 0) {
        SOE_AT(0xD28F);
        soe_carry(r, false);
        return;
    }
    SOE_AT(0xD27E);
    r->x = DP16(r, 0x7Eu);
    ABSI16(r, 0x0088u, r->y) = r->x;
    ABSI16(r, 0x008Au, r->y) = 0x0020u;
    ABSI16(r, 0x0005u, r->x) = 0x0020u;
    r->a = 0x0020u;
    soe_nz16(r, r->a);
    sub_8CD291_bind(soe_pass(r));
}
