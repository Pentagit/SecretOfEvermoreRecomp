/*
 * $91:AED1 status_speed_tick, RTS, 16-bit A, 16-bit X and Y.
 * Speed status tick — charges the meter up to the record's charge limit.
 *
 * While the Speed status runs (3600 ticks, a minute), the charge meter fills by `$3C` a tick, up to the character
 * record's charge limit `+$2C`. For an enemy that limit is `$400`, `$800` or `$C00`. For the Boy it follows his weapon
 * level, and for the Dog its attack level.
 *
 * Drafted from the asm by tools/c-to-rom/draft.mts; the description is the knowledge entry's (confirmed).
 */
#include "soe.h"
#include "soe_ram.h"

void cutscene_script_enqueue_bind(soe_regs r);   /* $8C:C521 */

SOE_BIND(status_speed_tick, 0x91AED1, RTS)
{
    uint16_t saved_y;

    SOE_AT(0xAED1);
    r->a = ABS16(r, DP16(r, 0x60u));
    soe_cmp16(r, r->a, 0x0E10u);
    if (r->a >= 0x0E10u) {
        SOE_AT(0xAEF5);
        ABS16(r, DP16(r, 0x60u)) = r->d;
        r->a = ABS16(r, AUDIO_MUTING_FLAG_ADDR);
        if (r->a != 0) {
            SOE_AT(0xAF0D);
            r->x = 0x0020u;
            soe_nz16(r, r->x);
            soe_carry(r, false);
            soe_call_rtl(0x91B9A7u, r);   /* status_effect_cure_and_remove */
            return;
        }
        SOE_AT(0xAEFD);
        saved_y = r->y;
        SOE_PUSH(0xAEFD, saved_y);
        DP16(r, 0x22u) = 0xAF16u;
        DP16(r, 0x24u) = 0x0091u;
        r->a = 0x0091u;
        soe_nz16(r, r->a);
        cutscene_script_enqueue_bind(soe_pass(r));
        r->y = saved_y;
        SOE_AT(0xAF0D);
        r->x = 0x0020u;
        soe_nz16(r, r->x);
        soe_carry(r, false);
        soe_call_rtl(0x91B9A7u, r);   /* status_effect_cure_and_remove */
        return;
    }
    SOE_AT(0xAED8);
    ABS16(r, DP16(r, 0x60u)) = (uint16_t)(r->a + 1u);
    r->x = ABSI16(r, 0x0060u, r->y);
    SOE_LOAD(0xAEDB, r->x);
    DP16(r, 0x16u) = LONG16(0x8E002Cu + r->x);
    soe_carry(r, false);
    r->a = soe_adc16(r, ABSI16(r, 0x002Eu, r->y), 0x003Cu);
    soe_cmp16(r, r->a, DP16(r, 0x16u));
    if (r->a < DP16(r, 0x16u)) {
        SOE_AT(0xAEF1);
        ABSI16(r, 0x002Eu, r->y) = r->a;
        return;
    }
    SOE_AT(0xAEEF);
    r->a = DP16(r, 0x16u);
    soe_nz16(r, r->a);
    SOE_AT(0xAEF1);
    ABSI16(r, 0x002Eu, r->y) = r->a;
}
