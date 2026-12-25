/*
 * $8C:E430 queue_adjusted_entity_damage, RTS, 16-bit A, 16-bit X and Y.
 * Queue adjusted damage for an entity.
 *
 * Handler of script opcode 0x92. What it does, why it exists and how scripts use it: the opcode entry
 * `knowledge/opcodes/92.md`, served at `soe://rom/assets/scripts/opcodes/92.md`.
 *
 * Drafted from the asm by tools/c-to-rom/draft.mts; the description is the knowledge entry's (confirmed).
 */
#include "soe.h"
#include "soe_ram.h"

void script_entity_operand_bind(soe_regs r);   /* $8C:EC8E */
void calc_damage_with_defense_and_variance_bind(soe_regs r);   /* $8F:C06D */

SOE_WRAM_DB(queue_adjusted_entity_damage)

SOE_ENTRY_DB(queue_adjusted_entity_damage, 0x8CEA43, 0x8FC06D, 0x8FC121, 0x8FC16E)

SOE_BIND(queue_adjusted_entity_damage, 0x8CE430, RTS)
{
    SOE_AT(0xE430);
    r->a = ABS16(r, SCRIPT_DAMAGE_REDIRECT_FLAG_ADDR);
    ABS16(r, SCRIPT_DAMAGE_REDIRECT_FLAG_ADDR) = 0u;
    soe_nz16(r, r->a);
    if (r->a != 0) {
        SOE_AT(0xE467);
        script_entity_operand_bind(soe_pass(r));
        soe_call_rtl(0x8CEA43u, r);   /* script_eval_expression */
        r->y = DP16(r, 0x4Cu);
        r->a = ABSI16(r, 0x002Au, r->y);
        soe_nz16(r, r->a);
        if (r->a == 0) {
            SOE_AT(0xE484);
            soe_carry(r, true);
            return;
        }
        SOE_AT(0xE476);
        r->a = ABSI16(r, 0x0010u, r->y);
        r->p = (uint8_t)((r->p & ~SOE_N) | ((int16_t)r->a < 0 ? SOE_N : 0));
        soe_bit_imm(r, r->a, 0x1000u);
        if ((r->a & 0x1000u) != 0) {
            SOE_AT(0xE484);
            soe_carry(r, true);
            return;
        }
        SOE_AT(0xE47E);
        r->a = DP16(r, 0x02u);
        soe_nz16(r, r->a);
        soe_call_rtl(0x8FC16Eu, r);   /* queue_entity_damage */
        SOE_AT(0xE484);
        soe_carry(r, true);
        return;
    }
    SOE_AT(0xE438);
    script_entity_operand_bind(soe_pass(r));
    soe_call_rtl(0x8CEA43u, r);   /* script_eval_expression */
    r->y = DP16(r, 0x4Cu);
    r->a = ABSI16(r, 0x002Au, r->y);
    soe_nz16(r, r->a);
    if (r->a == 0) {
        SOE_AT(0xE465);
        soe_carry(r, true);
        return;
    }
    SOE_AT(0xE447);
    r->a = ABSI16(r, 0x0010u, r->y);
    r->p = (uint8_t)((r->p & ~SOE_N) | ((int16_t)r->a < 0 ? SOE_N : 0));
    soe_bit_imm(r, r->a, 0x1000u);
    if ((r->a & 0x1000u) != 0) {
        SOE_AT(0xE465);
        soe_carry(r, true);
        return;
    }
    SOE_AT(0xE44F);
    if (ABS16(r, SCRIPT_DAMAGE_TRANSFORM_FLAG_ADDR) != 0) {
        SOE_AT(0xE454);
        ABS16(r, SCRIPT_DAMAGE_TRANSFORM_FLAG_ADDR) = 0u;
        r->a = DP16(r, 0x02u);
        soe_nz16(r, r->a);
        calc_damage_with_defense_and_variance_bind(soe_pass(r));
        DP16(r, 0x02u) = r->a;
    }
    SOE_AT(0xE45F);
    r->a = DP16(r, 0x02u);
    soe_nz16(r, r->a);
    soe_call_rtl(0x8FC121u, r);   /* queue_entity_damage_with_knockback_flags */
    SOE_AT(0xE465);
    soe_carry(r, true);
}
