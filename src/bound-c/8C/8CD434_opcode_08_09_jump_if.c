/*
 * $8C:D434 — script_jump_rel16
 * $8C:D465 — script_op_08_jump_if_true (RTS)
 * $8C:D474 — script_op_09_jump_if_false (RTS)
 */

#include "soe.h"

void script_jump_relative_bind(soe_regs r);   /* $8C:D434 */

static void script_jump_rel16(soe_regs r)
{
    SOE_AT(0xD434);
    uint8_t b0 = LONG8(((uint32_t)DP8(r, 0x84) << 16) | DP16(r, 0x82));
    uint8_t lo = (uint8_t)(DP8(r, 0x82) + 1u);
    DP8(r, 0x82) = lo;
    if (lo == 0) {
        DP8(r, 0x83) = (uint8_t)(DP8(r, 0x83) + 1u);
    } else {
        SOE_AT(0xD43F);
    }
    uint8_t b1 = LONG8(((uint32_t)DP8(r, 0x84) << 16) | DP16(r, 0x82));
    uint16_t off = (uint16_t)(((uint16_t)b1 << 8) | b0);

    r->p |= SOE_C;
    uint16_t sum = soe_adc16(r, off, DP16(r, 0x82));
    if ((off & 0x8000u) != 0) {
        if ((sum & 0x8000u) == 0) {
            sum |= 0x8000u;
            DP16(r, 0x84) = (uint16_t)(DP16(r, 0x84) - 1u);
            soe_nz16(r, sum);
        } else {
            SOE_AT(0xD453);
        }
    } else {
        SOE_AT(0xD457);
        if ((sum & 0x8000u) == 0) {
            sum |= 0x8000u;
            DP16(r, 0x84) = (uint16_t)(DP16(r, 0x84) + 1u);
            soe_nz16(r, sum);
        } else {
            SOE_AT(0xD461);
        }
    }
    r->a = sum;
    DP16(r, 0x82) = sum;
    r->p |= SOE_C;
}

SOE_ENTRY_DB(script_op_08_jump_if_true, 0x8CEA43)

/* The body is a draft (tools/c-to-rom/draft.mts --replace): the hand-written one was off where the recordings do not go
 * (the recomp's bind check: registers, flags or clocks). */
SOE_BIND(script_op_08_jump_if_true, 0x8CD465, RTS)
{
    SOE_AT(0xD465);
    soe_call_rtl(0x8CEA43u, r);   /* script_eval_expression */
    if (r->p & SOE_Z) {
        SOE_AT(0xD46E);
        DP16(r, 0x82u)++;
        DP16(r, 0x82u)++;
        soe_nz16(r, DP16(r, 0x82u));
        soe_carry(r, true);
        return;
    }
    SOE_AT(0xD46B);
    script_jump_relative_bind(soe_pass(r));
}

SOE_BIND(script_op_09_jump_if_false, 0x8CD474, RTS);
void script_op_09_jump_if_false_bind(soe_regs r)
{
    SOE_AT(0xD474);
    soe_call_rtl(0x8CEA43u, r);
    if (r->a != 0) {
        SOE_AT(0xD47D);

        uint16_t pc = (uint16_t)(DP16(r, 0x82) + 2u);
        DP16(r, 0x82) = pc;
        soe_nz16(r, pc);
        r->p |= SOE_C;
        return;
    }
    script_jump_rel16(r);
}
