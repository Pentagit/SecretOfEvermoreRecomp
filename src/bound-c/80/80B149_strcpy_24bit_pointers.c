/*
 * $80:B149 strcpy_24bit_pointers (knowledge/routines/strcpy_24bit_pointers.md), RTL.
 *
 * Copies a null-terminated byte string from [$26] to [$22], advancing Y until the 0x00 terminator.
 */

#include "soe.h"

void sub_80B151_bind(soe_regs r);   /* $80:B151 */

/* The body is a draft (tools/c-to-rom/draft.mts --replace): the hand-written one was off where the recordings do not go
 * (the recomp's bind check: registers, flags or clocks). */
SOE_BIND(strcpy_24bit_pointers, 0x80B149, RTL)
{
    SOE_AT(0xB149);
    r->y = 0u;
    soe_nz16(r, r->y);
    r->p |= SOE_M;
    sub_80B151_bind(soe_pass(r));
}

SOE_BIND(sub_80B151, 0x80B151, RTL)
{
    /* Entered at the copy's LDA (the ROM's BNE goes to the INY before it): copy until a zero byte. */
    const uint32_t src = SOE_DPPTR(r, 0x26);
    const uint32_t dst = SOE_DPPTR(r, 0x22);

    SOE_AT(0xB151);
    for (;;) {
        const uint8_t ch = LONG8(src + r->y);                    /* LDA [$26],y */
        soe_set_a8(r, ch);
        soe_nz8(r, ch);
        LONG8(dst + r->y) = ch;                                  /* STA [$22],y */
        if (ch == 0) break;                                      /* BNE $B150 */
        SOE_AT_LOOP(0xB150, r);                                  /* a long string: the ROM may take the rest */
        r->y = (uint16_t)(r->y + 1u);                            /* INY */
        soe_nz16(r, r->y);
    }
    SOE_AT(0xB157);                                              /* priced here: the caller moves [$26] on before its next mark */
    r->p &= (uint8_t)~SOE_M;                                     /* REP #$20 */
}
