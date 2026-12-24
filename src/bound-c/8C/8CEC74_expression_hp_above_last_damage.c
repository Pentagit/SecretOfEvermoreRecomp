/*
 * $8C:EC74 expression_hp_above_last_damage, RTL, 16-bit A, 16-bit X and Y.
 * Expression sub-op $5C — 1 when the entity's HP exceed its last damage.
 *
 * On the entity in the current value: 1 when its HP (`+$2A`) are more than its last damage (`+$76`), else 0
 * (`hp_above_last_damage` in the script viewers).
 *
 * Drafted from the asm by tools/c-to-rom/draft.mts; the description is the knowledge entry's (confirmed).
 */
#include "soe.h"
#include "soe_ram.h"

SOE_BIND(expression_hp_above_last_damage, 0x8CEC74, RTL)
{
    SOE_AT(0xEC74);
    DP16(r, 0x04u) = 0u;
    r->y = DP16(r, 0x02u);
    soe_carry(r, false);
    r->a = soe_sbc16(r, ABSI16(r, 0x002Au, r->y), ABSI16(r, 0x0076u, r->y));
    if (!(r->p & SOE_N)) {
        SOE_AT(0xEC86);
        DP16(r, 0x02u) = 1u;
        r->a = 1u;
    } else {
        SOE_AT(0xEC81);
        DP16(r, 0x02u) = 0u;
    }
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
