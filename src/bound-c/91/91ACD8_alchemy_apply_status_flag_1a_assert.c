/*
 * $91:ACD8 alchemy_apply_status_flag_1a_assert, RTS, 16-bit A, 16-bit X and Y.
 * Assert extended status flag <$1A and enter status application loop.
 *
 * Asserts extended status flag `<$1A = 1` and branches to status application loop entry `$91:ACE3`.
 *
 * Drafted from the asm by tools/c-to-rom/draft.mts; the description is the knowledge entry's (confirmed).
 */
#include "soe.h"
#include "soe_ram.h"

SOE_BIND(alchemy_apply_status_flag_1a_assert, 0x91ACD8, RTS)
{
    uint16_t saved_y;

    SOE_AT(0xACD8);
    DP16(r, 0x1Au) = 1u;
    SOE_AT(0xACE3);
    r->a = ABSI16(r, 0x0014u, r->y);
    r->x = r->a;
    SOE_LOAD(0xACE6, r->x);
    soe_carry(r, false);
    r->a = soe_adc16(r, r->a, 4u);
    ABSI16(r, 0x0014u, r->y) = r->a;
    r->a = LONG16(0x910002u + r->x);
    DP16(r, 0x1Eu) = r->a;
    DP16(r, 0x20u) = r->y;
    soe_nz16(r, r->a);
    for (;;) {
        SOE_AT_LOOP(0xACF6, r);
        r->x = ABSI16(r, 0x002Eu, r->y);
        if (r->x == 0) {
            SOE_AT(0xAD13);
            r->y = DP16(r, 0x20u);
            soe_nz16(r, r->y);
            soe_carry(r, true);
            return;
        }
        SOE_AT(0xACFB);
        saved_y = r->y;
        SOE_PUSH(0xACFB, saved_y);
        r->a = DP16(r, 0x1Au);
        r->y = r->x;
        r->x = DP16(r, 0x1Eu);
        soe_nz16(r, r->a);
        if (r->a == 0) {
            SOE_AT(0xAD0A);
            soe_call_rtl(0x91B632u, r);   /* status_effect_apply */
        } else {
            SOE_AT(0xAD03);
            soe_carry(r, true);
            soe_call_rtl(0x91B9A7u, r);   /* status_effect_cure_and_remove */
        }
        SOE_AT(0xAD0E);
        r->y = (uint16_t)(saved_y + 2u);
        soe_nz16(r, r->y);
    }
}
