/*
 * $8E:DF85 entity_pool_check_any_active_entities, RTL, 16-bit A, 16-bit X and Y.
 * Scan 8 active entity slots to check for running entity instances.
 *
 * Scans 8 active entity slots starting at `$3294` in steps of 26 bytes (`#$1A`) up to `$3364`. Inspects active flag bit
 * 0 in `+$18,X`. Returns `SEC` if all slots processed without finding an inactive slot, else `CLC`.
 *
 * Drafted from the asm by tools/c-to-rom/draft.mts; the description is the knowledge entry's (confirmed).
 */
#include "soe.h"
#include "soe_ram.h"

SOE_BIND(entity_pool_check_any_active_entities, 0x8EDF85, RTL)
{
    SOE_AT(0xDF85);
    r->x = 0x3294u;
    soe_nz16(r, r->x);
    for (;;) {
        SOE_AT_LOOP(0xDF88, r);
        r->a = ABSI16(r, 0x0018u, r->x);
        r->p = (uint8_t)((r->p & ~SOE_N) | ((int16_t)r->a < 0 ? SOE_N : 0));
        soe_bit_imm(r, r->a, 1u);
        if ((r->a & 1u) == 0) {
            SOE_AT(0xDF9D);
            soe_carry(r, false);
            return;
        }
        SOE_AT(0xDF90);
        soe_carry(r, false);
        r->a = soe_adc16(r, r->x, 0x001Au);
        r->x = r->a;
        soe_cmp16(r, r->a, 0x3364u);
        if ((int16_t)(r->a - 0x3364u) >= 0) {
            break;
        }
    }
    SOE_AT(0xDF9B);
    soe_carry(r, true);
}
