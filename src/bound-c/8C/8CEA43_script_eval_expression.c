/*
 * $8C:EA43 script_eval_expression, RTL, 16-bit A, 16-bit X and Y.
 * Script VM — evaluate one expression.
 *
 * Evaluates the expression at the script pointer into a 32-bit value (DP `$02` low, `$04` high) and returns the low word
 * in A. Each byte's low 7 bits pick a sub-op from `$8C:F041`; bit 7 marks the last byte. Called by about 70 opcode
 * handlers. `$8C:EC8E` is the same plus storing the result as the entity to act on (DP `$4C`, also in Y). Format:
 * docs/scripts/vm.md.
 *
 * Drafted from the asm by tools/c-to-rom/draft.mts; the description is the knowledge entry's (confirmed).
 */
#include "soe.h"
#include "soe_ram.h"

#define RDDIVL      0x4214u
#define RDMPYL      0x4216u
#define WRDIVB      0x4206u
#define WRDIVL      0x4204u
#define WRMPYA      0x4202u
#define WRMPYB      0x4203u

void random_number_generator_bind(soe_regs r);   /* $80:859B */

SOE_BIND(script_eval_expression, 0x8CEA43, RTL)
{
    uint8_t caller_db_4;
    uint8_t caller_db_3;
    uint8_t caller_db;
    uint8_t caller_db_2;
    uint16_t saved_a;
    uint16_t saved_a_2;
    uint16_t pulled;
    uint16_t pulled_2;
    uint16_t pulled_3;
    uint16_t pulled_4;
    uint16_t pulled_5;
    uint16_t pulled_6;
    uint16_t pulled_7;
    uint16_t pulled_8;
    uint16_t pulled_9;
    uint16_t pulled_10;
    uint16_t pulled_11;
    uint16_t pulled_12;
    uint16_t pulled_13;
    uint16_t pulled_14;
    uint16_t pulled_15;
    uint16_t pulled_16;
    uint16_t pulled_17;
    uint16_t pulled_18;
    uint16_t pulled_19;
    uint16_t pulled_20;
    uint16_t pulled_21;
    uint16_t pulled_22;
    uint16_t pulled_23;
    uint16_t pulled_24;
    uint16_t pulled_25;
    uint16_t pulled_26;
    uint16_t pulled_27;
    uint16_t pulled_28;
    uint16_t pulled_29;
    uint16_t pulled_30;
    uint16_t pulled_31;
    uint16_t pulled_32;
    uint16_t pulled_33;
    uint16_t pulled_34;
    uint16_t io_value;
    uint16_t pulled_35;
    uint16_t pulled_36;
    uint16_t pulled_37;
    uint8_t io_value_7;
    uint8_t io_value_10;
    uint8_t io_value_12;
    bool kept;
    bool kept_2;
    bool kept_3;
    bool kept_4;

    SOE_AT(0xEA43);
    r->p |= SOE_M | SOE_X;
    DP8(r, 0x8Au) = 0u;
    r->x &= 0x00FFu;
    r->y &= 0x00FFu;
at_EA4F:
    SOE_AT_LOOP(0xEA4F, r);
    soe_set_a8(r, LONG8(SOE_DPPTR(r, 0x82u)));
    DP8(r, 0x82u)++;
    if (DP8(r, 0x82u) != 0) {
        goto at_EA57;
    }
    SOE_AT(0xEA55);
    DP8(r, 0x83u)++;
at_EA57:
    SOE_AT(0xEA57);
    soe_carry(r, (SOE_A8(r) & 0x80u) != 0);
    DP8(r, 0x8Au) = soe_rol8(r, DP8(r, 0x8Au));
    soe_set_a8(r, (uint8_t)(SOE_A8(r) << 1));
    r->x = SOE_A8(r);
    SOE_LOAD(0xEA5A, r->x);
    r->p &= (uint8_t)~(SOE_M | SOE_X);
    soe_nz8(r, r->x);
    switch (r->x) {
    case 0u: goto at_EA62;
    case 2u: goto at_EA8C;
    case 4u: goto at_EA9D;
    case 8u: goto at_EABB;
    case 0x000Au: goto at_ED51;
    case 0x000Cu: goto at_ED97;
    case 0x000Eu: goto at_EDEC;
    case 0x0010u: goto at_EE38;
    case 0x0012u: goto at_EE34;
    case 0x0014u: goto at_ED41;
    case 0x0016u: goto at_ED8B;
    case 0x001Au: goto at_EE20;
    case 0x001Cu: goto at_EE1C;
    case 0x001Eu: goto at_ED2F;
    case 0x0024u: goto at_EE04;
    case 0x0026u: goto at_EE00;
    case 0x0028u: goto at_EAC8;
    case 0x002Cu: goto at_EAE1;
    case 0x002Eu: goto at_EE4C;
    case 0x0030u: goto at_EEC4;
    case 0x0034u: goto at_EAFB;
    case 0x0036u: goto at_EAF1;
    case 0x0038u: goto at_EB05;
    case 0x003Au: goto at_EB16;
    case 0x003Cu: goto at_EB6A;
    case 0x003Eu: goto at_EBB0;
    case 0x0040u: goto at_EBD5;
    case 0x0042u: goto at_EB8D;
    case 0x0044u: goto at_EB3C;
    case 0x0046u: goto at_EB53;
    case 0x0048u: goto at_EC03;
    case 0x004Au: goto at_EBFA;
    case 0x004Cu: goto at_EC0C;
    case 0x004Eu: goto at_EC15;
    case 0x0050u: goto at_EC2A;
    case 0x0052u: goto at_ED26;
    case 0x0054u: goto at_EC56;
    case 0x0056u: goto at_EC96;
    case 0x0058u: goto at_EC3F;
    case 0x005Au: goto at_EC61;
    case 0x005Cu: goto at_EF14;
    case 0x0060u: case 0x0062u: case 0x0064u: case 0x0066u: case 0x0068u: case 0x006Au: case 0x006Cu: case 0x006Eu:
    case 0x0070u: case 0x0072u: case 0x0074u: case 0x0076u: case 0x0078u: case 0x007Au: case 0x007Cu: case 0x007Eu: goto at_EA73;
    case 0x0080u: case 0x0082u: case 0x0084u: case 0x0086u: case 0x0088u: case 0x008Au: case 0x008Cu: case 0x008Eu:
    case 0x0090u: case 0x0092u: case 0x0094u: case 0x0096u: case 0x0098u: case 0x009Au: case 0x009Cu: case 0x009Eu: goto at_EA65;
    case 0x00A0u: goto at_EF20;
    case 0x00A2u: goto at_EF2A;
    case 0x00A4u: goto at_EF34;
    case 0x00A6u: goto at_EF3E;
    case 0x00A8u: goto at_EF50;
    case 0x00AAu: goto at_EF6D;
    case 0x00AEu: goto at_EF5C;
    case 0x00B0u: goto at_EF8E;
    case 0x00B4u: goto at_EFA2;
    case 0x00B6u: goto at_EFE6;
    case 0x00B8u: goto at_EC74;
    case 0x00C0u: case 0x00C2u: case 0x00C4u: case 0x00C6u: case 0x00C8u: case 0x00CAu: case 0x00CCu: case 0x00CEu:
    case 0x00D0u: case 0x00D2u: case 0x00D4u: case 0x00D6u: case 0x00D8u: case 0x00DAu: case 0x00DCu: case 0x00DEu: goto at_EA7E;
    default: break;
    }
    soe_call_rtl(0x8C0000u | LONG16(0x8C0000u | (0xF041u + r->x)), r);   /* a jump: the handler returns for this routine */
    return;
at_EA7E:
    SOE_AT(0xEA7E);
    soe_carry(r, (r->a & 1u) != 0);
    r->a = soe_adc16(r, (r->a >> 1) & 0x000Fu, 0x0010u);
    DP16(r, 0x02u) = r->a;
    DP16(r, 0x04u) = 0u;
    goto at_EA49;
at_EC74:
    SOE_AT(0xEC74);
    DP16(r, 0x04u) = 0u;
    r->y = DP16(r, 0x02u);
    soe_carry(r, false);
    r->a = soe_sbc16(r, ABSI16(r, 0x002Au, r->y), ABSI16(r, 0x0076u, r->y));
    if (!(r->p & SOE_N)) {
        goto at_EC86;
    }
    SOE_AT(0xEC81);
    DP16(r, 0x02u) = 0u;
    goto at_EA49;
at_EC86:
    SOE_AT(0xEC86);
    DP16(r, 0x02u) = 1u;
    r->a = 1u;
    goto at_EA49;
at_EFE6:
    SOE_AT(0xEFE6);
    ABS16(r, RING_MENU_CALLER_ACTOR_ADDR) = DP16(r, 0x02u);
    DP16(r, 0x98u) = 0x8E99u;
    r->x = ABS16(r, SHOP_MODE_CONFIG_MASK_ADDR);
    SOE_LOAD(0xEFF0, r->x);
    r->a = ROM16(0x8CF037u + r->x);
    if (r->a == 0) {
        goto at_F01A;
    }
    SOE_AT(0xEFF9);
    DP16(r, 0x97u) = r->a;
    caller_db_4 = r->db;
    r->db = 0x80u;
    soe_nz8(r, 0x80u);
    soe_call_rtl(0x8E9EBEu, r);   /* shop_inventory_menu_setup */
    r->db = caller_db_4;
    DP16(r, 0x04u) = 0u;
    r->a = ABS16(r, RING_MENU_STATUS_FLAGS_ADDR);
    if ((r->a & 0x0010u) != 0) {
        goto at_F01F;
    }
    SOE_AT(0xF010);
    if ((r->a & 0x0020u) != 0) {
        goto at_F027;
    }
    SOE_AT(0xF015);
    if ((r->a & 0x0040u) == 0) {
        goto at_F01A;
    }
    SOE_AT(0xF02F);
    DP16(r, 0x02u) = 3u;
    r->a = 3u;
    goto at_EA49;
at_F027:
    SOE_AT(0xF027);
    DP16(r, 0x02u) = 2u;
    r->a = 2u;
    goto at_EA49;
at_F01F:
    SOE_AT(0xF01F);
    DP16(r, 0x02u) = 1u;
    r->a = 1u;
    goto at_EA49;
at_F01A:
    SOE_AT(0xF01A);
    DP16(r, 0x02u) = 0u;
    goto at_EA49;
at_EFA2:
    SOE_AT(0xEFA2);
    ABS16(r, RING_MENU_CALLER_ACTOR_ADDR) = DP16(r, 0x02u);
    DP16(r, 0x98u) = 0x8E99u;
    r->x = ABS16(r, SHOP_MODE_CONFIG_MASK_ADDR);
    SOE_LOAD(0xEFAC, r->x);
    r->a = ROM16(0x8CE37Bu + r->x);
    if (r->a == 0) {
        goto at_EFD1;
    }
    SOE_AT(0xEFB5);
    DP16(r, 0x97u) = r->a;
    caller_db_3 = r->db;
    r->db = 0x80u;
    soe_nz8(r, 0x80u);
    soe_call_rtl(0x8E9FA8u, r);   /* shop_mode_catalog_loader */
    r->db = caller_db_3;
    DP16(r, 0x04u) = 0u;
    r->a = ABS16(r, RING_MENU_STATUS_FLAGS_ADDR);
    if ((r->a & 0x0020u) != 0) {
        goto at_EFD6;
    }
    SOE_AT(0xEFCC);
    if ((r->a & 0x0010u) == 0) {
        goto at_EFD1;
    }
    SOE_AT(0xEFDE);
    DP16(r, 0x02u) = 2u;
    r->a = 2u;
    goto at_EA49;
at_EFD6:
    SOE_AT(0xEFD6);
    DP16(r, 0x02u) = 1u;
    r->a = 1u;
    goto at_EA49;
at_EFD1:
    SOE_AT(0xEFD1);
    DP16(r, 0x02u) = 0u;
    goto at_EA49;
at_EF8E:
    SOE_AT(0xEF8E);
    r->a = ABS16(r, FIELD_FRAME_COUNTER_ADDR);
    DP16(r, 0x02u) = r->a;
    DP16(r, 0x04u) = 0u;
    goto at_EA49;
at_EF5C:
    SOE_AT(0xEF5C);
    DP16(r, 0x02u) = 0u;
    r->a = ABS16(r, CAMERA_TARGET_ACTOR_PTR_ADDR);
    soe_cmp16(r, r->a, ABS16(r, ENTITY_PTR_DOG_ADDR));
    if (r->a != ABS16(r, ENTITY_PTR_DOG_ADDR)) {
        goto at_EF68;
    }
    SOE_AT(0xEF66);
    DP16(r, 0x02u)++;
at_EF68:
    SOE_AT(0xEF68);
    DP16(r, 0x04u) = 0u;
    goto at_EA49;
at_EF6D:
    SOE_AT(0xEF6D);
    r->x = DP16(r, 0x02u);
    SOE_LOAD(0xEF6D, r->x);
    DP16(r, 0x02u) = ABSI16(r, DIRECT_PAGE_BLOCK_ADDR, r->x);
    DP16(r, 0x04u) = 0xFFFFu;
    r->a = 0xFFFFu;
    goto at_EA49;
at_EF50:
    SOE_AT(0xEF50);
    r->x = DP16(r, 0x7Eu);
    SOE_LOAD(0xEF50, r->x);
    r->a = ABSI16(r, 0x0009u, r->x);
    DP16(r, 0x02u) = r->a;
    DP16(r, 0x04u) = 0u;
    goto at_EA49;
at_EF3E:
    SOE_AT(0xEF3E);
    r->a = ABS16(r, CAMERA_TARGET_ACTOR_PTR_ADDR);
    if (r->a == 0) {
        goto at_EF49;
    }
    SOE_AT(0xEF43);
    r->a = r->a ^ 0x4E89u ^ 0x4F37u;
at_EF49:
    SOE_AT(0xEF49);
    DP16(r, 0x02u) = r->a;
    DP16(r, 0x04u) = 0u;
    goto at_EA49;
at_EF34:
    SOE_AT(0xEF34);
    r->a = ABS16(r, CAMERA_TARGET_ACTOR_PTR_ADDR);
    DP16(r, 0x02u) = r->a;
    DP16(r, 0x04u) = 0u;
    goto at_EA49;
at_EF2A:
    SOE_AT(0xEF2A);
    r->a = ABS16(r, ENTITY_PTR_DOG_ADDR);
    DP16(r, 0x02u) = r->a;
    DP16(r, 0x04u) = 0u;
    goto at_EA49;
at_EF20:
    SOE_AT(0xEF20);
    r->a = ABS16(r, ENTITY_PTR_BOY_ADDR);
    DP16(r, 0x02u) = r->a;
    DP16(r, 0x04u) = 0u;
    goto at_EA49;
at_EA65:
    SOE_AT(0xEA65);
    DP16(r, 0x02u) = (r->a >> 1) | 0xFFF0u;
    DP16(r, 0x04u) = 0xFFFFu;
    kept = (r->a & 1u) != 0;
    r->a = 0xFFFFu;
    soe_carry(r, kept);
    goto at_EA49;
at_EA73:
    SOE_AT(0xEA73);
    kept_2 = (r->a & 1u) != 0;
    r->a = (r->a >> 1) & 0x000Fu;
    DP16(r, 0x02u) = r->a;
    DP16(r, 0x04u) = 0u;
    soe_carry(r, kept_2);
    goto at_EA49;
at_EF14:
    SOE_AT(0xEF14);
    r->x = DP16(r, 0x7Eu);
    SOE_LOAD(0xEF14, r->x);
    r->a = ABSI16(r, 0x000Du, r->x);
    DP16(r, 0x02u) = r->a;
    DP16(r, 0x04u) = 0u;
    goto at_EA49;
at_EC61:
    SOE_AT(0xEC61);
    r->x = ABS16(r, LAST_SPAWNED_ENTITY_ADDR);
    SOE_LOAD(0xEC61, r->x);
    DP16(r, 0x02u) = r->x;
    DP16(r, 0x04u) = 0u;
    r->a = ABSI16(r, 0x003Eu, r->x);
    if (r->a != 0) {
        goto at_EC71;
    }
    SOE_AT(0xEC6D);
    r->a++;
    ABSI16(r, 0x003Eu, r->x) = r->a;
at_EC71:
    SOE_AT(0xEC71);
    goto at_EA49;
at_EC3F:
    SOE_AT(0xEC3F);
    caller_db = r->db;
    r->db = 0x80u;
    r->a = DP16(r, 0x02u);
    r->y = 0x034Du;
    soe_nz16(r, r->y);
    soe_call_rtl(0x8CA7C6u, r);   /* dialogue_text_typewriter_render_and_input_wait */
    DP16(r, 0x02u) = r->a;
    DP16(r, 0x04u) = 0u;
    r->db = caller_db;
    goto at_EA49;
at_EC96:
    SOE_AT(0xEC96);
    caller_db_2 = r->db;
    r->db = 0x80u;
    soe_nz8(r, 0x80u);
    random_number_generator_bind(soe_pass(r));
    DP16(r, 0x10u) = r->a;
    r->x = DP16(r, 0x02u);
    r->y = r->a;
    if ((r->x & 0xFF00u) == 0) {
        goto at_ECF5;
    }
    SOE_AT(0xECAB);
    r->p |= SOE_X;
    soe_io_write8(WRMPYA, r->x & 0x00FFu);
    soe_io_write8(WRMPYB, r->y & 0x00FFu);
    r->a = soe_io_read16(RDMPYL);
    DP16(r, 0x0Au) = r->a;
    soe_io_write8(WRMPYA, DP8(r, 0x03u));
    r->y = DP8(r, 0x11u);
    soe_io_write8(WRMPYB, (uint8_t)r->y);
    r->a = soe_io_read16(RDMPYL);
    DP16(r, 0x0Cu) = r->a;
    soe_io_write8(WRMPYA, DP8(r, 0x02u));
    soe_io_write8(WRMPYB, (uint8_t)r->y);
    r->a = soe_io_read16(RDMPYL);
    soe_carry(r, false);
    r->a = soe_adc16(r, r->a, DP16(r, 0x0Bu));
    DP16(r, 0x0Bu) = r->a;
    r->x = DP8(r, 0x03u);
    soe_io_write8(WRMPYA, (uint8_t)r->x);
    r->y = DP8(r, 0x10u);
    soe_io_write8(WRMPYB, (uint8_t)r->y);
    if (!(r->p & SOE_C)) {
        goto at_ECE6;
    }
    SOE_AT(0xECE4);
    DP16(r, 0x0Du)++;
at_ECE6:
    SOE_AT(0xECE6);
    r->a = soe_io_read16(RDMPYL);
    soe_carry(r, false);
    r->a = soe_adc16(r, r->a, DP16(r, 0x0Bu));
    DP16(r, 0x0Bu) = r->a;
    if (!(r->p & SOE_C)) {
        goto at_ECF3;
    }
    SOE_AT(0xECF1);
    DP16(r, 0x0Du)++;
at_ECF3:
    SOE_AT(0xECF3);
    goto at_ED1A;
at_ECF5:
    SOE_AT(0xECF5);
    r->p |= SOE_X;
    r->x &= 0x00FFu;
    soe_io_write8(WRMPYA, (uint8_t)r->x);
    soe_io_write8(WRMPYB, r->y & 0x00FFu);
    r->a = soe_io_read16(RDMPYL);
    DP16(r, 0x0Au) = r->a;
    soe_io_write8(WRMPYA, (uint8_t)r->x);
    r->y = DP8(r, 0x11u);
    soe_io_write8(WRMPYB, (uint8_t)r->y);
    DP16(r, 0x0Cu) = 0u;
    r->a = soe_io_read16(RDMPYL);
    soe_carry(r, false);
    r->a = soe_adc16(r, r->a, DP16(r, 0x0Bu));
    DP16(r, 0x0Bu) = r->a;
    if (!(r->p & SOE_C)) {
        goto at_ED1A;
    }
    SOE_AT(0xED18);
    DP16(r, 0x0Du)++;
at_ED1A:
    SOE_AT(0xED1A);
    r->p &= (uint8_t)~SOE_X;
    r->db = caller_db_2;
    r->a = DP16(r, 0x0Cu);
    DP16(r, 0x02u) = r->a;
    DP16(r, 0x04u) = 0u;
    goto at_EA49;
at_EC56:
    SOE_AT(0xEC56);
    random_number_generator_bind(soe_pass(r));
    DP16(r, 0x02u) = r->a;
    DP16(r, 0x04u) = 0u;
    goto at_EA49;
at_ED26:
    SOE_AT(0xED26);
    saved_a = DP16(r, 0x02u);
    SOE_PUSH(0xED28, saved_a);
    r->a = DP16(r, 0x04u);
    saved_a_2 = r->a;
    SOE_PUSH(0xED2B, saved_a_2);
    goto at_EA49;
at_EC2A:
    SOE_AT(0xEC2A);
    pulled = soe_pull16(0x8CEC2Au);
    pulled_2 = soe_pull16(0x8CEC2Bu);
    r->a = pulled_2;
    if (r->a == 0) {
        goto at_EC3A;
    }
    SOE_AT(0xEC2E);
    r->a = DP16(r, 0x02u);
    if (r->a == 0) {
        goto at_EC3A;
    }
    SOE_AT(0xEC32);
    DP16(r, 0x02u) = 1u;
    r->a = 1u;
    goto at_EA49;
at_EC3A:
    SOE_AT(0xEC3A);
    DP16(r, 0x02u) = 0u;
    goto at_EA49;
at_EC15:
    SOE_AT(0xEC15);
    pulled_3 = soe_pull16(0x8CEC15u);
    pulled_4 = soe_pull16(0x8CEC16u);
    if (pulled_4 != 0) {
        goto at_EC22;
    }
    SOE_AT(0xEC19);
    r->a = DP16(r, 0x02u);
    if (r->a != 0) {
        goto at_EC22;
    }
    SOE_AT(0xEC1D);
    DP16(r, 0x02u) = 0u;
    goto at_EA49;
at_EC22:
    SOE_AT(0xEC22);
    DP16(r, 0x02u) = 1u;
    r->a = 1u;
    goto at_EA49;
at_EC0C:
    SOE_AT(0xEC0C);
    pulled_5 = soe_pull16(0x8CEC0Cu);
    pulled_6 = soe_pull16(0x8CEC0Du);
    r->a = pulled_6 ^ DP16(r, 0x02u);
    DP16(r, 0x02u) = r->a;
    goto at_EA49;
at_EBFA:
    SOE_AT(0xEBFA);
    pulled_7 = soe_pull16(0x8CEBFAu);
    pulled_8 = soe_pull16(0x8CEBFBu);
    r->a = pulled_8 | DP16(r, 0x02u);
    DP16(r, 0x02u) = r->a;
    goto at_EA49;
at_EC03:
    SOE_AT(0xEC03);
    pulled_9 = soe_pull16(0x8CEC03u);
    pulled_10 = soe_pull16(0x8CEC04u);
    r->a = pulled_10 & DP16(r, 0x02u);
    DP16(r, 0x02u) = r->a;
    goto at_EA49;
at_EB53:
    SOE_AT(0xEB53);
    pulled_11 = soe_pull16(0x8CEB53u);
    pulled_12 = soe_pull16(0x8CEB54u);
    r->a = pulled_12;
    soe_cmp16(r, pulled_12, DP16(r, 0x02u));
    if (pulled_12 != DP16(r, 0x02u)) {
        goto at_EB60;
    }
    SOE_AT(0xEB59);
    DP16(r, 0x02u) = 0u;
    DP16(r, 0x04u) = 0u;
    goto at_EA49;
at_EB60:
    SOE_AT(0xEB60);
    DP16(r, 0x02u) = 1u;
    DP16(r, 0x04u) = 0u;
    r->a = 1u;
    goto at_EA49;
at_EB3C:
    SOE_AT(0xEB3C);
    pulled_13 = soe_pull16(0x8CEB3Cu);
    pulled_14 = soe_pull16(0x8CEB3Du);
    r->a = pulled_14;
    soe_cmp16(r, pulled_14, DP16(r, 0x02u));
    if (pulled_14 != DP16(r, 0x02u)) {
        goto at_EB4C;
    }
    SOE_AT(0xEB42);
    DP16(r, 0x02u) = 1u;
    DP16(r, 0x04u) = 0u;
    r->a = 1u;
    goto at_EA49;
at_EB4C:
    SOE_AT(0xEB4C);
    DP16(r, 0x02u) = 0u;
    DP16(r, 0x04u) = 0u;
    goto at_EA49;
at_EB8D:
    SOE_AT(0xEB8D);
    r->a = DP16(r, 0x04u);
    if ((int16_t)DP16(r, 0x02u) < 0) {
        goto at_EB94;
    }
    SOE_AT(0xEB93);
    r->a = r->d;
at_EB94:
    SOE_AT(0xEB94);
    DP16(r, 0x10u) = r->a;
    pulled_15 = soe_pull16(0x8CEB96u);
    pulled_16 = soe_pull16(0x8CEB97u);
    r->a = pulled_15;
    r->x = pulled_16;
    if ((int16_t)r->x < 0) {
        goto at_EB9B;
    }
    SOE_AT(0xEB9A);
    r->a = r->d;
at_EB9B:
    SOE_AT(0xEB9B);
    DP16(r, 0x0Cu) = r->a;
    DP16(r, 0x04u) = 0u;
    soe_carry(r, true);
    r->a = soe_sbc16(r, r->x, DP16(r, 0x02u));
    DP16(r, 0x02u) = 0u;
    r->a = soe_sbc16(r, DP16(r, 0x0Cu), DP16(r, 0x10u));
    if (r->p & SOE_N) {
        goto at_EBAD;
    }
    SOE_AT(0xEBAB);
    DP16(r, 0x02u)++;
at_EBAD:
    SOE_AT(0xEBAD);
    goto at_EA49;
at_EBD5:
    SOE_AT(0xEBD5);
    pulled_17 = soe_pull16(0x8CEBD5u);
    pulled_18 = soe_pull16(0x8CEBD6u);
    DP16(r, 0x0Eu) = pulled_18;
    r->a = pulled_17;
    if ((int16_t)pulled_18 < 0) {
        goto at_EBDC;
    }
    SOE_AT(0xEBDB);
    r->a = r->d;
at_EBDC:
    SOE_AT(0xEBDC);
    DP16(r, 0x10u) = r->a;
    r->a = DP16(r, 0x04u);
    r->x = DP16(r, 0x02u);
    if ((int16_t)r->x < 0) {
        goto at_EBE5;
    }
    SOE_AT(0xEBE4);
    r->a = r->d;
at_EBE5:
    SOE_AT(0xEBE5);
    DP16(r, 0x0Cu) = r->a;
    DP16(r, 0x04u) = 0u;
    DP16(r, 0x02u) = 0u;
    soe_carry(r, true);
    r->a = soe_sbc16(r, r->x, DP16(r, 0x0Eu));
    r->a = soe_sbc16(r, DP16(r, 0x0Cu), DP16(r, 0x10u));
    if (r->p & SOE_N) {
        goto at_EBF7;
    }
    SOE_AT(0xEBF5);
    DP16(r, 0x02u)++;
at_EBF7:
    SOE_AT(0xEBF7);
    goto at_EA49;
at_EBB0:
    SOE_AT(0xEBB0);
    pulled_19 = soe_pull16(0x8CEBB0u);
    pulled_20 = soe_pull16(0x8CEBB1u);
    DP16(r, 0x0Eu) = pulled_20;
    r->a = pulled_19;
    if ((int16_t)pulled_20 < 0) {
        goto at_EBB7;
    }
    SOE_AT(0xEBB6);
    r->a = r->d;
at_EBB7:
    SOE_AT(0xEBB7);
    DP16(r, 0x10u) = r->a;
    r->a = DP16(r, 0x04u);
    r->x = DP16(r, 0x02u);
    if ((int16_t)r->x < 0) {
        goto at_EBC0;
    }
    SOE_AT(0xEBBF);
    r->a = r->d;
at_EBC0:
    SOE_AT(0xEBC0);
    DP16(r, 0x0Cu) = r->a;
    DP16(r, 0x04u) = 0u;
    DP16(r, 0x02u) = 0u;
    soe_carry(r, true);
    r->a = soe_sbc16(r, r->x, DP16(r, 0x0Eu));
    r->a = soe_sbc16(r, DP16(r, 0x0Cu), DP16(r, 0x10u));
    if (!(r->p & SOE_N)) {
        goto at_EBD2;
    }
    SOE_AT(0xEBD0);
    DP16(r, 0x02u)++;
at_EBD2:
    SOE_AT(0xEBD2);
    goto at_EA49;
at_EB6A:
    SOE_AT(0xEB6A);
    r->a = DP16(r, 0x04u);
    if ((int16_t)DP16(r, 0x02u) < 0) {
        goto at_EB71;
    }
    SOE_AT(0xEB70);
    r->a = r->d;
at_EB71:
    SOE_AT(0xEB71);
    DP16(r, 0x10u) = r->a;
    pulled_21 = soe_pull16(0x8CEB73u);
    pulled_22 = soe_pull16(0x8CEB74u);
    r->a = pulled_21;
    r->x = pulled_22;
    if ((int16_t)r->x < 0) {
        goto at_EB78;
    }
    SOE_AT(0xEB77);
    r->a = r->d;
at_EB78:
    SOE_AT(0xEB78);
    DP16(r, 0x0Cu) = r->a;
    DP16(r, 0x04u) = 0u;
    soe_carry(r, true);
    r->a = soe_sbc16(r, r->x, DP16(r, 0x02u));
    DP16(r, 0x02u) = 0u;
    r->a = soe_sbc16(r, DP16(r, 0x0Cu), DP16(r, 0x10u));
    if (!(r->p & SOE_N)) {
        goto at_EB8A;
    }
    SOE_AT(0xEB88);
    DP16(r, 0x02u)++;
at_EB8A:
    SOE_AT(0xEB8A);
    goto at_EA49;
at_EB16:
    SOE_AT(0xEB16);
    pulled_23 = soe_pull16(0x8CEB16u);
    r->a = pulled_23;
    if (r->a != 0) {
        goto at_EB29;
    }
    SOE_AT(0xEB19);
    pulled_24 = soe_pull16(0x8CEB19u);
    DP16(r, 0x04u) = 0u;
    r->a = pulled_24;
    goto at_EB1C;
at_EB29:
    SOE_AT(0xEB29);
    DP16(r, 0x04u) = r->a;
    pulled_25 = soe_pull16(0x8CEB2Bu);
    r->a = pulled_25;
    if ((int16_t)r->a >= 0) {
        goto at_EB1C;
    }
    SOE_AT(0xEB2E);
    r->x = DP16(r, 0x02u);
    soe_nz16(r, r->x);
    if (r->x == 0) {
        goto at_EB26;
    }
at_EB32:
    SOE_AT_LOOP(0xEB32, r);
    soe_carry(r, true);
    r->a = soe_ror16(r, r->a);
    r->x--;
    soe_nz16(r, r->x);
    if (r->x != 0) {
        goto at_EB32;
    }
    SOE_AT(0xEB37);
    DP16(r, 0x02u) = r->a;
    goto at_EA49;
at_EB1C:
    SOE_AT(0xEB1C);
    r->x = DP16(r, 0x02u);
    soe_nz16(r, r->x);
    if (r->x == 0) {
        goto at_EB26;
    }
at_EB20:
    SOE_AT_LOOP(0xEB20, r);
    r->x--;
    kept_3 = (r->a & 1u) != 0;
    r->a = r->a >> 1;
    soe_nz16(r, r->x);
    soe_carry(r, kept_3);
    if (r->x != 0) {
        goto at_EB20;
    }
    SOE_AT(0xEB24);
    DP16(r, 0x02u) = r->a;
at_EB26:
    SOE_AT(0xEB26);
    goto at_EA49;
at_EB05:
    SOE_AT(0xEB05);
    pulled_26 = soe_pull16(0x8CEB05u);
    DP16(r, 0x04u) = pulled_26;
    pulled_27 = soe_pull16(0x8CEB08u);
    r->a = pulled_27;
    r->x = DP16(r, 0x02u);
    soe_nz16(r, r->x);
    if (r->x == 0) {
        goto at_EB13;
    }
at_EB0D:
    SOE_AT_LOOP(0xEB0D, r);
    r->x--;
    kept_4 = (r->a & 0x8000u) != 0;
    r->a = (uint16_t)(r->a << 1);
    soe_nz16(r, r->x);
    soe_carry(r, kept_4);
    if (r->x != 0) {
        goto at_EB0D;
    }
    SOE_AT(0xEB11);
    DP16(r, 0x02u) = r->a;
at_EB13:
    SOE_AT(0xEB13);
    goto at_EA49;
at_EAF1:
    SOE_AT(0xEAF1);
    pulled_28 = soe_pull16(0x8CEAF1u);
    pulled_29 = soe_pull16(0x8CEAF2u);
    soe_carry(r, true);
    r->a = soe_sbc16(r, pulled_29, DP16(r, 0x02u));
    DP16(r, 0x02u) = r->a;
    goto at_EA49;
at_EAFB:
    SOE_AT(0xEAFB);
    pulled_30 = soe_pull16(0x8CEAFBu);
    pulled_31 = soe_pull16(0x8CEAFCu);
    soe_carry(r, false);
    r->a = soe_adc16(r, pulled_31, DP16(r, 0x02u));
    DP16(r, 0x02u) = r->a;
    goto at_EA49;
at_EEC4:
    SOE_AT(0xEEC4);
    pulled_32 = soe_pull16(0x8CEEC7u);
    r->x = 0u;
    if ((int16_t)pulled_32 >= 0) {
        goto at_EED4;
    }
    SOE_AT(0xEECA);
    pulled_33 = soe_pull16(0x8CEECAu);
    r->a = pulled_33;
    if ((int16_t)r->a >= 0) {
        goto at_EED5;
    }
    SOE_AT(0xEECD);
    r->a = (uint16_t)((r->a - 1u) ^ 0xFFFFu);
    r->x--;
    goto at_EED5;
at_EED4:
    SOE_AT(0xEED4);
    pulled_34 = soe_pull16(0x8CEED4u);
    r->a = pulled_34;
at_EED5:
    SOE_AT(0xEED5);
    soe_io_write16(WRDIVL, r->a);
    if ((int16_t)DP16(r, 0x04u) >= 0) {
        goto at_EEEC;
    }
    SOE_AT(0xEEDD);
    r->a = DP16(r, 0x02u);
    if ((int16_t)r->a >= 0) {
        goto at_EEEE;
    }
    SOE_AT(0xEEE1);
    DP16(r, 0x02u) = (uint16_t)((r->a - 1u) ^ 0xFFFFu);
    r->x ^= 0xFFFFu;
at_EEEC:
    SOE_AT(0xEEEC);
    r->a = DP16(r, 0x02u);
at_EEEE:
    SOE_AT(0xEEEE);
    r->p |= SOE_M;
    soe_io_write8(WRDIVB, SOE_A8(r));
    r->p &= (uint8_t)~SOE_M;
    if ((int16_t)r->x < 0) {
        goto at_EF05;
    }
    SOE_AT(0xEEF9);
    DP16(r, 0x04u) = 0u;
    r->a = soe_io_read16(RDDIVL);
    DP16(r, 0x02u) = r->a;
    goto at_EA49;
at_EF05:
    SOE_AT(0xEF05);
    DP16(r, 0x04u) = 0xFFFFu;
    io_value = soe_io_read16(RDDIVL);
    r->a = (uint16_t)((0xFFFFu ^ io_value) + 1u);
    DP16(r, 0x02u) = r->a;
    goto at_EA49;
at_EE4C:
    SOE_AT(0xEE4C);
    pulled_35 = soe_pull16(0x8CEE4Fu);
    r->y = 0u;
    if (pulled_35 == 0) {
        goto at_EE6D;
    }
    SOE_AT(0xEE52);
    pulled_36 = soe_pull16(0x8CEE52u);
    r->a = pulled_36;
    if ((int16_t)r->a >= 0) {
        goto at_EE6E;
    }
    SOE_AT(0xEE55);
    r->a = (uint16_t)((r->a - 1u) ^ 0xFFFFu);
    DP16(r, 0x06u) = r->a;
    DP16(r, 0x0Au) = r->a;
    r->a = DP16(r, 0x04u);
    r->y++;
    if (r->a == 0) {
        goto at_EE78;
    }
    goto at_EE62;
at_EE6D:
    SOE_AT(0xEE6D);
    pulled_37 = soe_pull16(0x8CEE6Du);
    r->a = pulled_37;
at_EE6E:
    SOE_AT(0xEE6E);
    DP16(r, 0x06u) = r->a;
    DP16(r, 0x0Au) = r->a;
    if (DP16(r, 0x04u) != 0) {
        goto at_EE62;
    }
    SOE_AT(0xEE76);
    r->a = DP16(r, 0x02u);
    goto at_EE78;
at_EE62:
    SOE_AT(0xEE62);
    r->a = DP16(r, 0x02u);
    if ((int16_t)r->a >= 0) {
        goto at_EE78;
    }
    SOE_AT(0xEE66);
    r->a = (uint16_t)((r->a - 1u) ^ 0xFFFFu);
    r->y++;
at_EE78:
    SOE_AT(0xEE78);
    DP16(r, 0x08u) = r->a;
    r->db = 0x80u;
    r->a = (uint16_t)(r->a << 8 | r->a >> 8);
    r->p |= SOE_M;
    soe_set_a8(r, DP8(r, 0x06u));
    soe_io_write16(WRMPYA, r->a);
    r->p &= (uint8_t)~SOE_M;
    r->a = soe_io_read16(RDMPYL);
    soe_io_write16(WRMPYA, DP16(r, 0x07u));
    r->p |= SOE_M;
    io_value_7 = soe_io_read8(RDMPYL);
    r->a = (uint16_t)(r->a << 8 | r->a >> 8);
    r->x = DP16(r, 0x09u);
    soe_io_write16(WRMPYA, r->x);
    soe_set_a8(r, (uint8_t)(((uint8_t)(r->a << 8 | r->a >> 8)) + io_value_7));
    r->y--;
    if (r->y == 0) {
        goto at_EEAE;
    }
    SOE_AT(0xEE9F);
    io_value_10 = soe_io_read8(RDMPYL);
    soe_carry(r, false);
    soe_set_a8(r, soe_adc8(r, SOE_A8(r), io_value_10));
    r->db = 0x7Eu;
    r->p &= (uint8_t)~SOE_M;
    r->a = (uint16_t)(r->a << 8 | r->a >> 8);
    DP16(r, 0x02u) = r->a;
    DP16(r, 0x04u) = 0u;
    goto at_EA49;
at_EEAE:
    SOE_AT(0xEEAE);
    io_value_12 = soe_io_read8(RDMPYL);
    soe_carry(r, false);
    soe_set_a8(r, soe_adc8(r, SOE_A8(r), io_value_12));
    r->db = 0x7Eu;
    r->p &= (uint8_t)~SOE_M;
    DP16(r, 0x02u) = (uint16_t)(((r->a - 1u) ^ 0xFFFFu) << 8 | (uint16_t)((r->a - 1u) ^ 0xFFFFu) >> 8);
    DP16(r, 0x04u) = 0xFFFFu;
    r->a = 0xFFFFu;
    goto at_EA49;
at_EAE1:
    SOE_AT(0xEAE1);
    DP16(r, 0x02u) = (uint16_t)((DP16(r, 0x02u) - 1u) ^ 0xFFFFu);
    DP16(r, 0x04u) = 0xFFFFu;
    r->a = 0xFFFFu;
    goto at_EA49;
at_EAC8:
    SOE_AT(0xEAC8);
    r->a = DP16(r, 0x02u);
    if (r->a == 0) {
        goto at_EAD1;
    }
    SOE_AT(0xEACC);
    DP16(r, 0x02u) = 0u;
    goto at_EA49;
at_EAD1:
    SOE_AT(0xEAD1);
    r->a++;
    DP16(r, 0x02u) = r->a;
    goto at_EA49;
at_EE00:
    SOE_AT(0xEE00);
    DP16(r, 0x04u) = 0u;
    goto at_EE09;
at_EE04:
    SOE_AT(0xEE04);
    DP16(r, 0x04u) = 0xFFFFu;
at_EE09:
    SOE_AT(0xEE09);
    r->a = LONG16(SOE_DPPTR(r, 0x82u));
    DP16(r, 0x82u)++;
    soe_carry(r, false);
    r->a = soe_adc16(r, r->a & 0x00FFu, DP16(r, 0x7Eu));
    r->x = r->a;
    SOE_LOAD(0xEE13, r->x);
    r->a = ABSI16(r, 0x000Fu, r->x);
    DP16(r, 0x02u) = r->a;
    goto at_EA49;
at_ED2F:
    SOE_AT(0xED2F);
    r->a = LONG16(SOE_DPPTR(r, 0x82u));
    DP16(r, 0x82u)++;
    soe_carry(r, (((r->a & 0x00F8u) >> 2) & 1u) != 0);
    r->x = r->a;
    r->a = soe_adc16(r, (r->a & 0x00F8u) >> 3, DP16(r, 0x7Eu));
    r->a = soe_adc16(r, r->a, 0x000Fu);
    goto at_ED5F;
at_EE1C:
    SOE_AT(0xEE1C);
    DP16(r, 0x04u) = 0u;
    goto at_EE25;
at_EE20:
    SOE_AT(0xEE20);
    DP16(r, 0x04u) = 0xFFFFu;
at_EE25:
    SOE_AT(0xEE25);
    r->a = LONG16(SOE_DPPTR(r, 0x82u));
    DP16(r, 0x82u)++;
    DP16(r, 0x82u)++;
    r->x = r->a;
    SOE_LOAD(0xEE2B, r->x);
    r->a = ABSI16(r, TEMP_COMPILER_ARENA_ADDR, r->x);
    DP16(r, 0x02u) = r->a;
    goto at_EA49;
at_ED8B:
    SOE_AT(0xED8B);
    r->a = LONG16(SOE_DPPTR(r, 0x82u));
    DP16(r, 0x82u)++;
    DP16(r, 0x82u)++;
    r->x = r->a;
    SOE_LOAD(0xED91, r->x);
    r->a = ABSI16(r, TEMP_COMPILER_ARENA_ADDR, r->x);
    goto at_EDA1;
at_ED41:
    SOE_AT(0xED41);
    r->a = LONG16(SOE_DPPTR(r, 0x82u));
    DP16(r, 0x82u)++;
    DP16(r, 0x82u)++;
    soe_carry(r, false);
    r->x = r->a;
    r->a = soe_adc16(r, r->a >> 3, 0x2834u);
    goto at_ED5F;
at_EE34:
    SOE_AT(0xEE34);
    DP16(r, 0x04u) = 0u;
    goto at_EE3D;
at_EE38:
    SOE_AT(0xEE38);
    DP16(r, 0x04u) = 0xFFFFu;
at_EE3D:
    SOE_AT(0xEE3D);
    r->a = LONG16(SOE_DPPTR(r, 0x82u));
    DP16(r, 0x82u)++;
    DP16(r, 0x82u)++;
    r->x = r->a;
    SOE_LOAD(0xEE43, r->x);
    r->a = ABSI16(r, ALCHEMY_KNOWN_FLAGS_ADDR, r->x);
    DP16(r, 0x02u) = r->a;
    goto at_EA49;
at_EDEC:
    SOE_AT(0xEDEC);
    r->a = LONG16(SOE_DPPTR(r, 0x82u));
    DP16(r, 0x82u)++;
    DP16(r, 0x82u)++;
    r->x = r->a;
    SOE_LOAD(0xEDF2, r->x);
    r->a = ABSI16(r, ALCHEMY_KNOWN_FLAGS_ADDR, r->x) & 0x00FFu;
    DP16(r, 0x02u) = r->a;
    DP16(r, 0x04u) = 0u;
    goto at_EA49;
at_ED97:
    SOE_AT(0xED97);
    r->a = LONG16(SOE_DPPTR(r, 0x82u));
    DP16(r, 0x82u)++;
    DP16(r, 0x82u)++;
    r->x = r->a;
    SOE_LOAD(0xED9D, r->x);
    r->a = ABSI16(r, ALCHEMY_KNOWN_FLAGS_ADDR, r->x);
at_EDA1:
    SOE_AT(0xEDA1);
    if ((r->a & 0x0080u) != 0) {
        goto at_EDB3;
    }
    SOE_AT(0xEDA6);
    DP16(r, 0x02u) = r->a & 0x00FFu;
    DP16(r, 0x04u) = 0xFFFFu;
    r->a = 0xFFFFu;
    goto at_EA49;
at_EDB3:
    SOE_AT(0xEDB3);
    DP16(r, 0x02u) = r->a | 0xFF00u;
    DP16(r, 0x04u) = 0xFFFFu;
    r->a = 0xFFFFu;
    goto at_EA49;
at_ED51:
    SOE_AT(0xED51);
    r->a = LONG16(SOE_DPPTR(r, 0x82u));
    DP16(r, 0x82u)++;
    DP16(r, 0x82u)++;
    soe_carry(r, false);
    r->x = r->a;
    r->a = soe_adc16(r, r->a >> 3, 0x2258u);
at_ED5F:
    SOE_AT(0xED5F);
    r->x &= 7u;
    SOE_LOAD(0xED64, r->x);
    r->y = r->a;
    r->a = ROM16(0x80A87Fu + r->x) & 0x00FFu & ABSI16(r, DIRECT_PAGE_BLOCK_ADDR, r->a);
    if (r->a == 0) {
        goto at_ED74;
    }
    SOE_AT(0xED71);
    r->a = 1u;
at_ED74:
    SOE_AT(0xED74);
    DP16(r, 0x02u) = r->a;
    DP16(r, 0x04u) = 0u;
    goto at_EA49;
at_EABB:
    SOE_AT(0xEABB);
    r->a = LONG16(SOE_DPPTR(r, 0x82u));
    DP16(r, 0x82u)++;
    DP16(r, 0x82u)++;
    DP16(r, 0x02u) = r->a;
    DP16(r, 0x04u) = 0u;
    goto at_EA49;
at_EA9D:
    SOE_AT(0xEA9D);
    r->a = LONG16(SOE_DPPTR(r, 0x82u));
    DP16(r, 0x82u)++;
    r->a &= 0x00FFu;
    DP16(r, 0x02u) = r->a;
    DP16(r, 0x04u) = 0u;
    goto at_EA49;
at_EA8C:
    SOE_AT(0xEA8C);
    r->a = LONG16(SOE_DPPTR(r, 0x82u));
    DP16(r, 0x82u)++;
    DP16(r, 0x02u) = r->a | 0xFF00u;
    DP16(r, 0x04u) = 0xFFFFu;
    r->a = 0xFFFFu;
at_EA49:
    SOE_AT(0xEA49);
    r->p |= SOE_M | SOE_X;
    soe_set_a8(r, DP8(r, 0x8Au));
    r->x &= 0x00FFu;
    r->y &= 0x00FFu;
    soe_nz8(r, SOE_A8(r));
    if (SOE_A8(r) == 0) {
        goto at_EA4F;
    }
    SOE_AT(0xEA60);
    r->p &= (uint8_t)~(SOE_M | SOE_X);
at_EA62:
    SOE_AT(0xEA62);
    r->a = DP16(r, 0x02u);
    soe_nz16(r, r->a);
}
