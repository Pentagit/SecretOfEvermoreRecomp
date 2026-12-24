/*
 * $8C:E0B0 script_op_78_animate, RTS, 16-bit A, 16-bit X and Y.
 * Script opcode 0x78: play an entity animation.
 *
 * Handler of script opcode 0x78. It evaluates the entity expression, fetches the animation word from the script pointer,
 * then evaluates the mode expression. Its gates, state writes and the six mode handlers (`animations/modes/` in Open
 * Evermore) are documented in animate.md.
 *
 * Drafted from the asm by tools/c-to-rom/draft.mts; the description is the knowledge entry's (confirmed).
 */
#include "soe.h"
#include "soe_ram.h"

void script_entity_operand_bind(soe_regs r);   /* $8C:EC8E */
void sub_8CE14F_bind(soe_regs r);   /* $8C:E14F */

SOE_WRAM_DB(script_op_78_animate)

SOE_ENTRY_DB(script_op_78_animate, 0x8CEA43)

SOE_BIND(script_op_78_animate, 0x8CE0B0, RTS)
{
    uint16_t saved_a;

    SOE_AT(0xE0B0);
    script_entity_operand_bind(soe_pass(r));
    r->a = LONG16(SOE_DPPTR(r, 0x82u));
    DP16(r, 0x82u)++;
    DP16(r, 0x82u)++;
    saved_a = r->a;
    SOE_PUSH(0xE0BA, saved_a);
    soe_nz16(r, DP16(r, 0x82u));
    soe_call_rtl(0x8CEA43u, r);   /* script_eval_expression */
    r->x = r->a;
    SOE_LOAD(0xE0BF, r->x);
    r->y = DP16(r, 0x4Cu);
    soe_cmp16(r, r->y, 0x4E89u);
    if (r->y >= 0x4E89u) {
        goto at_E0DF;
    }
    SOE_AT(0xE0C7);
    if (ABSI16(r, 0x002Au, r->y) != 0) {
        goto at_E0DF;
    }
    SOE_AT(0xE0CC);
    r->a = ABSI16(r, 0x0010u, r->y);
    if ((r->a & 8u) != 0) {
        goto at_E0D9;
    }
    SOE_AT(0xE0D4);
    if (ABS16(r, ANIMATION_PLAY_OVERRIDE_ADDR) != 0) {
        goto at_E0DF;
    }
at_E0D9:
    SOE_AT(0xE0D9);
    ABS16(r, ANIMATION_PLAY_OVERRIDE_ADDR) = 0u;
    r->a = saved_a;
    soe_nz16(r, r->a);
    soe_carry(r, true);
    return;
at_E0DF:
    SOE_AT(0xE0DF);
    ABS16(r, ANIMATION_PLAY_OVERRIDE_ADDR) = 0u;
    ABSI16(r, 0x002Eu, r->y) = 0x0400u;
    ABSI16(r, 0x0010u, r->y) = (ABSI16(r, 0x0010u, r->y) | 0x0040u) & 0xDFFEu;
    r->a = ABSI16(r, 0x0012u, r->y) & 0xFCFFu;
    ABSI16(r, 0x0012u, r->y) = r->a;
    soe_nz16(r, r->a);
    switch (r->x) {
    case 0u: goto at_E139;
    case 2u: goto at_E115;
    case 4u: goto at_E11D;
    case 6u: goto at_E130;
    case 8u: goto at_E10C;
    case 0x000Au: goto at_E125;
    default: break;
    }
    soe_call_rts(0x8C0000u | LONG16(0x8C0000u | (0xE100u + r->x)), r);   /* a jump: the handler returns for this routine */
    return;
at_E125:
    SOE_AT(0xE125);
    ABSI16(r, 0x0010u, r->y) |= 1u;
    goto at_E139;
at_E10C:
    SOE_AT(0xE10C);
    ABSI16(r, 0x0003u, r->y) = r->d;
    ABSI16(r, 0x0001u, r->y) = r->d;
    goto at_E139;
at_E130:
    SOE_AT(0xE130);
    ABSI16(r, 0x0010u, r->y) |= 0x2000u;
    goto at_E139;
at_E11D:
    SOE_AT(0xE11D);
    ABSI16(r, 0x0012u, r->y) = r->a | 0x0100u;
    goto at_E139;
at_E115:
    SOE_AT(0xE115);
    ABSI16(r, 0x0012u, r->y) = r->a | 0x0200u;
at_E139:
    SOE_AT(0xE139);
    r->x = saved_a;
    if ((int16_t)r->x < 0) {
        goto at_E142;
    }
    SOE_AT(0xE13C);
    r->a = ROM16(0xC43C92u + r->x);
    soe_nz16(r, r->a);
    sub_8CE14F_bind(soe_pass(r));
    return;
at_E142:
    SOE_AT(0xE142);
    soe_carry(r, false);
    r->a = soe_adc16(r, r->x & 0x7FFFu, ABSI16(r, 0x0060u, r->y));
    r->x = r->a;
    SOE_LOAD(0xE14A, r->x);
    r->a = LONG16(0x8E0032u + r->x);
    soe_nz16(r, r->a);
    sub_8CE14F_bind(soe_pass(r));
}
