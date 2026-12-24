/*
 * $8F:9E77 companion_breadcrumb_fifo_insert_node (knowledge/routines/companion_breadcrumb_fifo_insert_node.md), RTL, 16-bit A and X.
 *
 * In: DP $4E = a follower record (X), Y = the byte offset where a 3-byte breadcrumb is to go.
 * rec[$3BFF] (the list end) grows by 3; n = old end - Y - 1. n >= 0: the n + 1 bytes from Y on move
 * up by 3 (MVP $7E,$7E from $3BC9+old end-1 down). Leaves A = the old end, N Z from it, DB = $7E
 * after a move.
 */

#include "soe.h"
#include "soe_ram.h"

#ifndef SOE_OPTIMIZE

/* The body is a draft (tools/c-to-rom/draft.mts --replace): the hand-written one was off where the recordings do not go
 * (the recomp's bind check: registers, flags or clocks). */
SOE_BIND(companion_breadcrumb_fifo_insert_node, 0x8F9E77, RTL)
{
    uint16_t saved_a;
    uint16_t saved_y;

    SOE_AT(0x9E77);
    r->x = DP16(r, 0x4Eu);
    r->a = ABSI16(r, BREADCRUMB_QUEUE_TAIL_ADDR, r->x);
    saved_a = r->a;
    SOE_PUSH(0x9E7C, saved_a);
    ABSI16(r, BREADCRUMB_QUEUE_TAIL_ADDR, r->x) = (uint16_t)(r->a + 3u);
    saved_y = r->y;
    soe_carry(r, false);
    r->a = soe_sbc16(r, saved_a, saved_y);
    if (r->p & SOE_N) {
        SOE_AT(0x9EA0);
        r->a = saved_a;
        soe_nz16(r, r->a);
        return;
    }
    SOE_AT(0x9E8C);
    saved_y = r->a;
    SOE_PUSH(0x9E8C, saved_y);
    soe_carry(r, false);
    r->a = soe_adc16(r, saved_a, 0x3BC9u);
    r->a--;
    r->x = r->a;
    r->a = soe_adc16(r, r->a, 3u);
    r->y = r->a;
    r->a = saved_y;
    soe_mvp(r, 0x7Eu, 0x7Eu);
    r->a = saved_a;
    soe_nz16(r, r->a);
}

#else /* SOE_OPTIMIZE: a faster variant of the same behaviour (G1-checked); the code above is the documentation */

SOE_BIND(companion_breadcrumb_fifo_insert_node, 0x8F9E77, RTL)
{
    uint8_t SOE_FAR *bank = SOE_BANK(r);
    uint16_t x = DPB16(SOE_DIRECT(r), 0x4E);
    uint16_t old = BANKI16(bank, 0x3BFF, x), grown, n;
    uint8_t p = r->p;

    r->x = x;
    grown = (uint16_t)(old + 3);                             /* PHA / CLC / ADC #3 */
    BANKI16(bank, 0x3BFF, x) = grown;
    n = (uint16_t)(old - r->y - 1);                          /* PHY / CLC / SBC $01,s */
    p = soe_flags_sub16(p, old, r->y, n, 0, false);
    if (!(n & 0x8000)) {
        uint16_t sum = (uint16_t)(old + 0x3BC9), src, dst;   /* CLC / ADC #$3BC9 / DEC A / TAX */
        uint16_t c = sum < old;
        src = (uint16_t)(sum - 1);
        dst = (uint16_t)(src + 3 + c);                       /* ADC #3: the carry of the first ADC */
        p = soe_flags_add16(p, src, 3, dst, c ? dst <= src : dst < src);
        r->x = src;
        r->y = dst;
        r->a = n;
        r->p = p;
        soe_mvp_7e(r);
        p = r->p;
    }
    r->a = old;                                              /* PLA */
    r->p = soe_p_nz16(p, old);
}

#endif /* SOE_OPTIMIZE */
