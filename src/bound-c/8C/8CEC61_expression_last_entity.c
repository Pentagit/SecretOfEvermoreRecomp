/*
 * $8C:EC61 expression_last_entity, RTL, 16-bit A, 16-bit X and Y.
 * Expression sub-op $2D — the last entity.
 *
 * The entity at `$0341`, the one a command last made or named, as the current value. On the way it sets that entity's
 * `+$3E` to 1 when it was 0. Scripts write it `last_entity` (Open Evermore: `scripts/entities/`).
 *
 * Drafted from the asm by tools/c-to-rom/draft.mts; the description is the knowledge entry's (confirmed).
 */
#include "soe.h"
#include "soe_ram.h"

SOE_BIND(expression_last_entity, 0x8CEC61, RTL)
{
    SOE_AT(0xEC61);
    r->x = ABS16(r, LAST_SPAWNED_ENTITY_ADDR);
    SOE_LOAD(0xEC61, r->x);
    DP16(r, 0x02u) = r->x;
    DP16(r, 0x04u) = 0u;
    r->a = ABSI16(r, 0x003Eu, r->x);
    if (r->a == 0) {
        SOE_AT(0xEC6D);
        r->a++;
        ABSI16(r, 0x003Eu, r->x) = r->a;
    }
    SOE_AT(0xEC71);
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
