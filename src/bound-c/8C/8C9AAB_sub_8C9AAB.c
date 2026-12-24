/*
 * $8C:9AAB sub_8C9AAB, RTS, 16-bit A, 16-bit X and Y.
 * CDL subroutine.
 *
 * CDL-identified subroutine entry point in ROM at $8C:9AAB.
 *
 * Drafted from the asm by tools/c-to-rom/draft.mts; the description is the knowledge entry's (confirmed).
 */
#include "soe.h"
#include "soe_ram.h"

SOE_BIND(sub_8C9AAB, 0x8C9AAB, RTS)
{
    bool kept;

    SOE_AT(0x9AAB);
    r->a = (uint16_t)((((uint16_t)(LONG16(SOE_DPPTR(r, 0x2Au) + r->y) << 8 | LONG16(SOE_DPPTR(r, 0x2Au) + r->y) >> 8) >> 1) |
        ((r->p & SOE_C) ? 0x8000 : 0)) << 8 | (((uint16_t)(LONG16(SOE_DPPTR(r, 0x2Au) + r->y) << 8 | LONG16(SOE_DPPTR(r, 0x2Au)
            + r->y) >> 8) >> 1) | ((r->p & SOE_C) ? 0x8000 : 0)) >> 8);
    SOE_AT(0x9954);
    DP16(r, 0x12u) = r->a & 0xFF00u;
    DP16(r, 0x0Au)++;
    r->a = DP16(r, 0x0Au);
    r->y++;
    if (r->a >= 9u) {
        SOE_AT(0x9963);
        r->a &= 7u;
        DP16(r, 0x0Au) = r->a;
        r->y++;
    }
    SOE_AT(0x9969);
    kept = (r->a & 0x8000u) != 0;
    r->a = (uint16_t)(r->a << 1);
    r->x = r->a;
    SOE_LOAD(0x996A, r->x);
    soe_nz16(r, r->x);
    soe_carry(r, kept);
    soe_call_rts(0x8C0000u | LONG16(0x8C0000u | (0x9AB8u + r->x)), r);   /* a jump: the handler returns for this routine */
}
