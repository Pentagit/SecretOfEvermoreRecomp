/*
 * $91:AD17 status_effect_cleanse_single_ailment, RTL, 16-bit A, 16-bit X and Y.
 * Cleanses a specific status condition (Poison, Confound, Plague) and recalculates combat attributes.
 *
 * Low confidence — Cleanses a specific status condition (Poison, Confound, Plague) and recalculates combat attributes.
 *
 * Drafted from the asm by tools/c-to-rom/draft.mts; the description is the knowledge entry's (guess).
 */
#include "soe.h"
#include "soe_ram.h"

#define RDDIVL      0x4214u
#define WRDIVB      0x4206u
#define WRDIVL      0x4204u

SOE_OWN_DB(status_effect_cleanse_single_ailment)

SOE_BIND(status_effect_cleanse_single_ailment, 0x91AD17, RTL)
{
    uint8_t caller_db;
    uint16_t saved_y;
    uint16_t saved_x;
    uint16_t saved_y_2;

    SOE_AT(0xAD17);
    caller_db = r->db;
    r->db = 0x7Eu;
    saved_y = r->y;
    r->a = DP16(r, 0x4Cu);
    RAM16(0x0028u + r->y) = r->a;
    DP16(r, 0x42u) = 0u;
    soe_nz16(r, r->a);
    for (;;) {
        SOE_AT_LOOP(0xAD25, r);
        r->a = RAM16(0x002Eu + r->y);
        if (r->a == 0) {
            break;
        }
        SOE_AT(0xAD2A);
        DP16(r, 0x42u)++;
        r->y += 2u;
        soe_nz16(r, r->y);
    }
    SOE_AT(0xAD30);
    soe_io_write16(WRDIVL, (uint16_t)(((DP16(r, 0x02u) >> 2) + DP16(r, 0x02u)) << 1));
    r->p |= SOE_M;
    soe_io_write8(WRDIVB, (uint8_t)(DP8(r, 0x42u) + 1u));
    soe_set_a8(r, (uint8_t)(DP8(r, 0x42u) + 1u));
    r->p &= (uint8_t)~SOE_M;
    r->y = saved_y;
    SOE_AT(0xAD4A);
    SOE_AT(0xAD4D);
    r->a = soe_io_read16(RDDIVL);
    DP16(r, 0x12u) = r->a;
    DP16(r, 0x02u) = r->a >> 2;
    soe_carry(r, true);
    r->a = soe_sbc16(r, DP16(r, 0x12u), DP16(r, 0x02u));
    DP16(r, 0x12u) = r->a;
    saved_x = r->x;
    SOE_PUSH(0xAD5F, saved_x);
    saved_y_2 = r->y;
    SOE_PUSH(0xAD60, saved_y_2);
    soe_call_rtl(0x80AD62u, r);   /* random_below */
    soe_carry(r, false);
    r->a = soe_adc16(r, r->a, DP16(r, 0x12u));
    RAM16(0x002Au + saved_y_2) = r->a;
    r->db = caller_db;
    r->x = saved_x;
    r->y = saved_y_2;
    soe_nz8(r, caller_db);
}
