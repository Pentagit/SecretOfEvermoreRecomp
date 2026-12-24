/*
 * $8C:E6EA script_op_a9_attribute_bit, RTS, 16-bit A, 16-bit X and Y.
 * Script opcode 0xA9: set or clear an entity attribute.
 *
 * Handler of script opcode 0xA9. What it does, why it exists and how scripts use it: the opcode entry
 * `knowledge/opcodes/a9.md`, served at `soe://rom/assets/scripts/opcodes/a9.md`.
 *
 * Drafted from the asm by tools/c-to-rom/draft.mts; the description is the knowledge entry's (confirmed).
 */
#include "soe.h"
#include "soe_ram.h"

void script_entity_operand_bind(soe_regs r);   /* $8C:EC8E */
void sub_8CE73A_bind(soe_regs r);   /* $8C:E73A */

SOE_ENTRY_DB(script_op_a9_attribute_bit, 0x8CEA43, 0x8CE73A)

SOE_BIND(script_op_a9_attribute_bit, 0x8CE6EA, RTS)
{
    SOE_AT(0xE6EA);
    script_entity_operand_bind(soe_pass(r));
    soe_call_rtl(0x8CEA43u, r);   /* script_eval_expression */
    r->x = r->a;
    SOE_LOAD(0xE6F2, r->x);
    r->y = DP16(r, 0x4Cu);
    soe_nz16(r, r->y);
    switch (r->x) {
    case 0u: case 2u: case 4u: case 6u: case 8u: case 0x000Au: case 0x000Cu: case 0x000Eu: goto at_E730;
    case 0x0010u: goto at_E735;
    case 0x0012u: goto at_E73A;
    case 0x0014u: goto at_E752;
    case 0x0016u: goto at_E76A;
    case 0x0018u: goto at_E76F;
    case 0x001Au: goto at_E774;
    case 0x001Cu: goto at_E779;
    case 0x001Eu: goto at_E77E;
    case 0x0020u: goto at_E783;
    case 0x0022u: goto at_E788;
    case 0x0024u: goto at_E78D;
    case 0x0026u: goto at_E792;
    case 0x0028u: goto at_E7A7;
    case 0x002Au: goto at_E7AC;
    case 0x002Cu: goto at_E7C1;
    case 0x002Eu: goto at_E7C6;
    case 0x0030u: goto at_E7CB;
    case 0x0034u: goto at_E7D5;
    default: break;
    }
    soe_call_rts(0x8C0000u | LONG16(0x8C0000u | (0xE6F8u + r->x)), r);   /* a jump: the handler returns for this routine */
    return;
at_E7D5:
    SOE_AT(0xE7D5);
    r->a = 0x0800u;
    goto at_E7DF;
at_E7CB:
    SOE_AT(0xE7CB);
    r->a = 0x0040u;
    goto at_E7DF;
at_E7C6:
    SOE_AT(0xE7C6);
    r->a = 0xFFDFu;
    SOE_AT(0xE7E7);
    r->a &= ABSI16(r, 0x0014u, r->y);
    ABSI16(r, 0x0014u, r->y) = r->a;
    soe_nz16(r, r->a);
    soe_carry(r, true);
    return;
at_E7C1:
    SOE_AT(0xE7C1);
    r->a = 0x0020u;
at_E7DF:
    SOE_AT(0xE7DF);
    r->a |= ABSI16(r, 0x0014u, r->y);
    ABSI16(r, 0x0014u, r->y) = r->a;
    soe_nz16(r, r->a);
    soe_carry(r, true);
    return;
at_E7AC:
    SOE_AT(0xE7AC);
    r->a = 0x3FFFu;
    goto at_E7B9;
at_E7A7:
    SOE_AT(0xE7A7);
    r->a = 0xC000u;
    goto at_E7B1;
at_E792:
    SOE_AT(0xE792);
    r->a = 0xFF7Fu;
    goto at_E79F;
at_E78D:
    SOE_AT(0xE78D);
    r->a = 0x0080u;
    goto at_E797;
at_E788:
    SOE_AT(0xE788);
    r->a = 0xFBFFu;
    goto at_E79F;
at_E783:
    SOE_AT(0xE783);
    r->a = 0x0400u;
at_E797:
    SOE_AT(0xE797);
    r->a |= ABSI16(r, 0x0010u, r->y);
    ABSI16(r, 0x0010u, r->y) = r->a;
    soe_nz16(r, r->a);
    soe_carry(r, true);
    return;
at_E77E:
    SOE_AT(0xE77E);
    r->a = 0xBFFFu;
    goto at_E7B9;
at_E779:
    SOE_AT(0xE779);
    r->a = 0x4000u;
    goto at_E7B1;
at_E774:
    SOE_AT(0xE774);
    r->a = 0x1000u;
at_E7B1:
    SOE_AT(0xE7B1);
    r->a |= ABSI16(r, 0x0012u, r->y);
    ABSI16(r, 0x0012u, r->y) = r->a;
    soe_nz16(r, r->a);
    soe_carry(r, true);
    return;
at_E76F:
    SOE_AT(0xE76F);
    r->a = 0xEFFFu;
at_E7B9:
    SOE_AT(0xE7B9);
    r->a &= ABSI16(r, 0x0012u, r->y);
    ABSI16(r, 0x0012u, r->y) = r->a;
    soe_nz16(r, r->a);
    soe_carry(r, true);
    return;
at_E76A:
    SOE_AT(0xE76A);
    r->a = 0xFFFDu;
    goto at_E79F;
at_E752:
    SOE_AT(0xE752);
    ABSI16(r, 0x0010u, r->y) |= 2u;
    ABSI16(r, 0x0076u, r->y) = r->d;
    r->a = ABSI16(r, 0x0012u, r->y) & 0xFB87u;
    ABSI16(r, 0x0012u, r->y) = r->a;
    soe_nz16(r, r->a);
    soe_carry(r, true);
    return;
at_E73A:
    SOE_AT(0xE73A);
    sub_8CE73A_bind(soe_pass(r));
    return;
at_E735:
    SOE_AT(0xE735);
    r->a = 0xBFFFu;
at_E79F:
    SOE_AT(0xE79F);
    r->a &= ABSI16(r, 0x0010u, r->y);
    ABSI16(r, 0x0010u, r->y) = r->a;
    soe_nz16(r, r->a);
    soe_carry(r, true);
    return;
at_E730:
    SOE_AT(0xE730);
    ABSI16(r, 0x0022u, r->y) = r->a;
    soe_carry(r, true);
}
