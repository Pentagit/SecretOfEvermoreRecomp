/*
 * $8C:D5AA script_op_7e_currency_convert, RTS, 16-bit A, 16-bit X and Y.
 * Script opcode 0x7E: exchange money between currencies.
 *
 * Handler of script opcode 0x7E. What it does, why it exists and how scripts use it: the opcode entry
 * `knowledge/opcodes/7e.md`, served at `soe://rom/assets/scripts/opcodes/7e.md`.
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

SOE_OWN_DB(script_op_7e_currency_convert, 0x8CEA43)

SOE_BIND(script_op_7e_currency_convert, 0x8CD5AA, RTS)
{
    uint16_t saved_a;
    uint16_t saved_a_2;
    uint16_t saved_x;
    uint8_t caller_db;
    uint8_t saved_a_3;
    uint16_t saved_a_4;

    SOE_AT(0xD5AA);
    soe_call_rtl(0x8CEA43u, r);   /* script_eval_expression */
    saved_a = r->a;
    soe_call_rtl(0x8CEA43u, r);   /* script_eval_expression */
    saved_a_2 = r->a;
    soe_call_rtl(0x8CEA43u, r);   /* script_eval_expression */
    r->a = (uint16_t)(r->a << 8 | r->a >> 8);
    r->y = r->a;
    soe_set_a8(r, LONG8(0x000AC6u + saved_a_2));
    soe_io_write16(WRMPYA, r->a);
    r->x = saved_a_2;
    SOE_AT(0xD5C9);
    r->a = soe_io_read16(RDMPYL);
    DP16(r, 0x02u) = r->a;
    DP16(r, 0x04u) = 0u;
    r->a = r->y;
    soe_set_a8(r, LONG8(0x000AC7u + r->x));
    soe_io_write16(WRMPYA, r->a);
    SOE_AT(0xD5E1);
    r->a = soe_io_read16(RDMPYL);
    DP16(r, 0x03u) = (uint16_t)(r->a + DP16(r, 0x03u));
    r->a = r->y;
    soe_set_a8(r, LONG8(0x000AC8u + r->x));
    soe_io_write16(WRMPYA, r->a);
    SOE_AT(0xD5FA);
    r->a = soe_io_read16(RDMPYL);
    DP16(r, 0x04u) = (uint16_t)(r->a + DP16(r, 0x04u));
    saved_x = r->x;
    SOE_PUSH(0xD605, saved_x);
    caller_db = r->db;
    r->db = 0x80u;
    DP16(r, 0x0Au) = saved_a;
    DP16(r, 0x0Eu) = 0u;
    soe_io_write16(WRDIVL, DP16(r, 0x04u));
    r->x = saved_a & 0x00FFu;
    soe_io_write8(WRDIVB, (uint8_t)r->x);
    r->y &= 0x00FFu;
    SOE_AT(0xD61D);
    SOE_AT(0xD620);
    SOE_AT(0xD623);
    r->a = soe_io_read16(RDMPYL);
    DP16(r, 0x04u) = r->a;
    r->a = soe_io_read16(RDDIVL);
    DP16(r, 0x10u) = r->a;
    soe_io_write16(WRDIVL, DP16(r, 0x03u));
    soe_io_write8(WRDIVB, (uint8_t)r->x);
    SOE_AT(0xD637);
    SOE_AT(0xD63A);
    SOE_AT(0xD63D);
    r->a = soe_io_read16(RDMPYL);
    DP16(r, 0x03u) = r->a;
    r->a = soe_io_read16(RDDIVL);
    soe_carry(r, false);
    r->a = soe_adc16(r, r->a, DP16(r, 0x0Fu));
    DP16(r, 0x0Fu) = r->a;
    if (r->p & SOE_C) {
        SOE_AT(0xD64C);
        DP16(r, 0x10u)++;
    }
    SOE_AT(0xD64E);
    soe_io_write16(WRDIVL, DP16(r, 0x02u));
    soe_io_write8(WRDIVB, (uint8_t)r->x);
    SOE_AT(0xD658);
    SOE_AT(0xD65B);
    SOE_AT(0xD65E);
    r->a = soe_io_read16(RDMPYL);
    DP16(r, 0x02u) = r->a;
    r->a = soe_io_read16(RDDIVL);
    soe_carry(r, false);
    r->a = soe_adc16(r, r->a, DP16(r, 0x0Eu));
    DP16(r, 0x0Eu) = r->a;
    if (r->p & SOE_C) {
        SOE_AT(0xD66D);
        DP16(r, 0x0Fu)++;
    }
    SOE_AT(0xD66F);
    r->db = caller_db;
    LONG8(0x000AC8u + saved_x) = DP8(r, 0x04u);
    saved_a_3 = DP8(r, 0x10u);
    SOE_PUSH(0xD67D, saved_a_3);
    soe_set_a8(r, DP8(r, 0x10u));
    LONG16(0x000AC6u + saved_x) = DP16(r, 0x02u);
    r->a = DP16(r, 0x0Eu);
    saved_a_4 = r->a;
    SOE_PUSH(0xD688, saved_a_4);
    r->x = saved_x;
    soe_nz16(r, r->a);
    soe_call_rtl(0x8CEA43u, r);   /* script_eval_expression */
    r->x = r->a;
    SOE_LOAD(0xD68D, r->x);
    soe_carry(r, false);
    r->a = soe_adc16(r, saved_a_4, LONG16(0x000AC6u + r->x));
    LONG16(0x000AC6u + r->x) = r->a;
    soe_set_a8(r, soe_adc8(r, saved_a_3, LONG8(0x000AC8u + r->x)));
    LONG8(0x000AC8u + r->x) = SOE_A8(r);
    soe_carry(r, true);
}
