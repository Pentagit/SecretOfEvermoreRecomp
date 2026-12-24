/*
 * $8C:EF50 expression_sub_ops_54_5b, RTL, 16-bit A, 16-bit X and Y.
 * Expression sub-ops $54-$5B — slot word, deref, camera, frame counter, shops.
 *
 * The handlers of sub-ops `$54` (the slot's word at `+$09`, `$EF50`), `$57` (camera on the Dog, `$EF5C`), `$55` / `$56`
 * (the word / byte at the current value, `$EF6D` / `$EF7C`), `$58` / `$59` (the frame counter's low / high word, `$EF8E`
 * / `$EF98`), `$5A` / `$5B` (the shop routines, `$EFA2` / `$EFE6`), in that order in the bank.
 *
 * Drafted from the asm by tools/c-to-rom/draft.mts; the description is the knowledge entry's (confirmed).
 */
#include "soe.h"
#include "soe_ram.h"

SOE_BIND(expression_sub_ops_54_5b, 0x8CEF50, RTL)
{
    SOE_AT(0xEF50);
    r->x = DP16(r, 0x7Eu);
    SOE_LOAD(0xEF50, r->x);
    r->a = ABSI16(r, 0x0009u, r->x);
    DP16(r, 0x02u) = r->a;
    DP16(r, 0x04u) = 0u;
    SOE_AT(0xEA49);
    r->x &= 0x00FFu;
    r->y &= 0x00FFu;
    if (DP8(r, 0x8Au) != 0) {
        SOE_AT(0xEA60);
        r->a = DP16(r, 0x02u);
        soe_nz16(r, r->a);
        return;
    }
    SOE_AT(0xEA4F);
    soe_set_a8(r, LONG8(SOE_DPPTR(r, 0x82u)));
    DP8(r, 0x82u)++;
    if (DP8(r, 0x82u) == 0) {
        SOE_AT(0xEA55);
        DP8(r, 0x83u)++;
    }
    SOE_AT(0xEA57);
    soe_carry(r, (SOE_A8(r) & 0x80u) != 0);
    DP8(r, 0x8Au) = soe_rol8(r, DP8(r, 0x8Au));
    soe_set_a8(r, (uint8_t)(SOE_A8(r) << 1));
    r->x = SOE_A8(r);
    SOE_LOAD(0xEA5A, r->x);
    soe_nz8(r, r->x);
    soe_call_rtl(0x8C0000u | LONG16(0x8C0000u | (0xF041u + r->x)), r);   /* a jump: the handler returns for this routine */
}
