/*
 * $8C:D340 — script_op_a6_call_back_far (RTS)
 * $8C:D35C — script_op_a5_call_back (RTS)
 */

#include "soe.h"

void sub_8CD3DA_bind(soe_regs r);   /* $8C:D3DA */

static void call_back_tail(soe_regs r, uint16_t off)
{
    DP16(r, 0x02) = off;
    uint16_t base_pc = r->a;
    /* caller pushed A before reading operand; here base_pc is passed via DP $2E */
    (void)base_pc;
}

static void call_back_finish(soe_regs r, uint16_t off, uint16_t base_pc)
{
    DP16(r, 0x02) = off;
    DP16(r, 0x2E) = base_pc;

    uint16_t bank_diff = (uint16_t)(DP16(r, 0x84) - 0x0092u);
    uint16_t bank_bit = (uint16_t)(bank_diff & 1u);
    DP16(r, 0x28) = (uint16_t)(bank_diff >> 1);

    if (bank_bit != 0) {
        SOE_AT(0xD38B);
    }
    uint16_t addr = (bank_bit != 0) ? (uint16_t)(base_pc | 0x8000u) : (uint16_t)(base_pc & 0x7FFFu);
    uint32_t sum32 = (uint32_t)addr + (uint32_t)off;
    uint16_t lo = (uint16_t)sum32;
    uint16_t c = (sum32 >> 16) ? 1u : 0u;
    DP16(r, 0x26) = lo;
    DP16(r, 0x28) = (uint16_t)(DP16(r, 0x28) + 0xFFFFu + c);

    soe_call_rtl(0x8CCF18u, r);

    r->y = DP16(r, 0x7E);
    RAM16((uint16_t)(r->x + 0x000Bu)) = r->y;
    uint16_t next = RAM16((uint16_t)(r->y + 0x000Du));
    RAM16((uint16_t)(r->x + 0x000Du)) = next;
    uint16_t slot = r->x;
    if (next != 0) {
        RAM16((uint16_t)(next + 0x003Eu)) = (uint16_t)(RAM16((uint16_t)(next + 0x003Eu)) + 1u);
    } else {
        SOE_AT(0xD3F1);   /* only when the BEQ skips the INC: a mark at $D3F1 on both paths would charge the skip */
    }
    r->y = DP16(r, 0x80);
    RAM16((uint16_t)(0x2F28u + r->y)) = slot;
    r->y = (uint16_t)(r->y - 2u);
    DP16(r, 0x80) = r->y;
    r->a = slot;
    r->x = next;
    soe_nz16(r, r->y);
    r->p &= (uint8_t)~SOE_C;
}

SOE_ENTRY_DB(script_op_a6_call_back_far, 0x8CD3DA)

/* The body is a draft (tools/c-to-rom/draft.mts --replace): the hand-written one was off where the recordings do not go
 * (the recomp's bind check: registers, flags or clocks). */
SOE_BIND(script_op_a6_call_back_far, 0x8CD340, RTS)
{
    uint16_t saved_a;
    uint16_t before;

    SOE_AT(0xD340);
    saved_a = (uint16_t)(DP16(r, 0x82u) - 1u);
    SOE_PUSH(0xD343, saved_a);
    r->a = LONG16(SOE_DPPTR(r, 0x82u));
    DP16(r, 0x82u)++;
    DP16(r, 0x82u)++;
    SOE_AT(0xD367);
    DP16(r, 0x02u) = r->a;
    DP16(r, 0x2Eu) = saved_a;
    r->a = (uint16_t)(DP16(r, 0x84u) - 0x0092u);
    before = r->a;
    DP16(r, 0x28u) = before >> 1;
    if ((before & 1u) != 0) {
        SOE_AT(0xD38B);
        r->a = DP16(r, 0x2Eu) | 0x8000u;
    } else {
        SOE_AT(0xD377);
        r->a = DP16(r, 0x2Eu) & 0x7FFFu;
    }
    SOE_AT(0xD37C);
    soe_carry(r, false);
    r->a = soe_adc16(r, r->a, DP16(r, 0x02u));
    DP16(r, 0x26u) = r->a;
    r->a = soe_adc16(r, DP16(r, 0x28u), 0xFFFFu);
    DP16(r, 0x28u) = r->a;
    sub_8CD3DA_bind(soe_pass(r));
}

SOE_ENTRY_DB(script_op_a5_call_back, 0x8CD3DA)

/* The body is a draft (tools/c-to-rom/draft.mts --replace): the hand-written one was off where the recordings do not go
 * (the recomp's bind check: registers, flags or clocks). */
SOE_BIND(script_op_a5_call_back, 0x8CD35C, RTS)
{
    uint16_t saved_a;
    uint16_t before;

    SOE_AT(0xD35C);
    saved_a = (uint16_t)(DP16(r, 0x82u) - 1u);
    SOE_PUSH(0xD35F, saved_a);
    r->a = LONG16(SOE_DPPTR(r, 0x82u));
    DP16(r, 0x82u)++;
    DP16(r, 0x02u) = r->a | 0xFF00u;
    DP16(r, 0x2Eu) = saved_a;
    r->a = (uint16_t)(DP16(r, 0x84u) - 0x0092u);
    before = r->a;
    DP16(r, 0x28u) = before >> 1;
    if ((before & 1u) != 0) {
        SOE_AT(0xD38B);
        r->a = DP16(r, 0x2Eu) | 0x8000u;
    } else {
        SOE_AT(0xD377);
        r->a = DP16(r, 0x2Eu) & 0x7FFFu;
    }
    SOE_AT(0xD37C);
    soe_carry(r, false);
    r->a = soe_adc16(r, r->a, DP16(r, 0x02u));
    DP16(r, 0x26u) = r->a;
    r->a = soe_adc16(r, DP16(r, 0x28u), 0xFFFFu);
    DP16(r, 0x28u) = r->a;
    sub_8CD3DA_bind(soe_pass(r));
}
