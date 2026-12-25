/*
 * $8C:EF14 expression_script_owner, RTL, 16-bit A, 16-bit X and Y.
 * Expression sub-op $2E — the script's own entity.
 *
 * The entity the running script belongs to (its slot's `+$0D`), as the current value. Scripts write it `script_owner`.
 *
 * Drafted from the asm by tools/c-to-rom/draft.mts; the description is the knowledge entry's (confirmed).
 */
#include "soe.h"
#include "soe_ram.h"

SOE_BIND(expression_script_owner, 0x8CEF14, RTL)
{
    SOE_AT(0xEF14);
    r->x = DP16(r, 0x7Eu);
    SOE_LOAD(0xEF14, r->x);
    r->a = ABSI16(r, 0x000Du, r->x);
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
