/*
 * $91:9C86 combat_damage_reaction_knockback_and_flinch_apply, RTS, 16-bit A, 16-bit X and Y.
 * Applies hit reaction animation states, flinch timers, and directional knockback velocity to damaged entities.
 *
 * Low confidence — Applies hit reaction animation states, flinch timers, and directional knockback velocity to damaged
 * entities.
 *
 * Drafted from the asm by tools/c-to-rom/draft.mts; the description is the knowledge entry's (guess).
 */
#include "soe.h"
#include "soe_ram.h"

#define M7A         0x211Bu
#define M7B         0x211Cu
#define MPYM        0x2135u

void dispatch_hit_reaction_and_knockback_bind(soe_regs r);   /* $8F:C0D3 */

SOE_ENTRY_DB(combat_damage_reaction_knockback_and_flinch_apply, 0x8FC0D3)

SOE_BIND(combat_damage_reaction_knockback_and_flinch_apply, 0x919C86, RTS)
{
    uint16_t saved_y;
    uint16_t saved_x;
    uint16_t saved_x_2;
    uint16_t saved_y_2;
    uint16_t saved_a;

    SOE_AT(0x9C86);
    r->a = ABSI16(r, 0x0014u, r->y);
    r->x = r->a;
    r->a += 2u;
    ABSI16(r, 0x0014u, r->y) = r->a;
    saved_y = r->y;
    DP16(r, 0x6Cu) = r->y;
    soe_nz16(r, r->a);
    for (;;) {
        SOE_AT_LOOP(0x9C92, r);
        r->x = ABSI16(r, 0x002Eu, r->y);
        if (r->x == 0) {
            break;
        }
        SOE_AT(0x9C97);
        r->y += 2u;
        soe_nz16(r, r->y);
    }
    SOE_AT(0x9C9B);
    r->y = DP16(r, 0x6Cu);
    r->a = ABSI16(r, 0x002Au, r->y);
    DP16(r, 0x02u) = r->a;
    DP16(r, 0x04u) = 0u;
    soe_nz16(r, r->a);
    for (;;) {
        SOE_AT_LOOP(0x9CFF, r);
        r->x = ABSI16(r, 0x002Eu, r->y);
        SOE_LOAD(0x9CFF, r->x);
        if (r->x == 0) {
            break;
        }
        SOE_AT(0x9CA6);
        if (r->x < 0x4E89u) {
            SOE_AT(0x9CBA);
            saved_x_2 = r->x;
            SOE_PUSH(0x9CBA, saved_x_2);
            r->x = ABSI16(r, 0x0060u, r->x);
            SOE_LOAD(0x9CBE, r->x);
            r->a = (uint16_t)(DP16(r, 0x02u) << 2);
            r->p |= SOE_M;
            soe_io_write8(M7A, SOE_A8(r));
            soe_io_write8(M7A, (uint8_t)(r->a << 8 | r->a >> 8));
            soe_carry(r, true);
            soe_set_a8(r, soe_sbc8(r, 0x40u, LONG8(0x8E001Du + r->x)));
            soe_io_write8(M7B, SOE_A8(r));
            r->p &= (uint8_t)~SOE_M;
            r->a = soe_io_read16(MPYM);
            r->x = saved_x_2;
        } else {
            SOE_AT(0x9CAB);
            saved_x = r->x;
            SOE_PUSH(0x9CAB, saved_x);
            r->x = ABSI16(r, 0x0060u, r->x);
            SOE_LOAD(0x9CAF, r->x);
            soe_carry(r, true);
            r->a = soe_sbc16(r, DP16(r, 0x02u), LONG16(0x8E001Du + r->x));
            r->x = saved_x;
        }
        SOE_AT(0x9CDF);
        if ((int16_t)(r->a - 1u) < 0) {
            SOE_AT(0x9CE4);
            r->a = 1u;
        }
        SOE_AT(0x9CE7);
        soe_cmp16(r, r->a, 0x03E7u);
        if ((int16_t)(r->a - 0x03E7u) >= 0) {
            SOE_AT(0x9CEC);
            r->a = 0x03E7u;
        }
        SOE_AT(0x9CEF);
        saved_y_2 = r->y;
        SOE_PUSH(0x9CEF, saved_y_2);
        saved_a = r->a;
        SOE_PUSH(0x9CF1, saved_a);
        r->y = r->x;
        soe_nz16(r, r->y);
        dispatch_hit_reaction_and_knockback_bind(soe_pass(r));
        soe_carry(r, false);
        r->a = soe_adc16(r, saved_a, DP16(r, 0x04u));
        DP16(r, 0x04u) = r->a;
        r->y = (uint16_t)(saved_y_2 + 2u);
        soe_nz16(r, r->y);
    }
    SOE_AT(0x9D04);
    r->a = DP16(r, 0x04u);
    ABSI16(r, 0x002Au, saved_y) = r->a;
    r->y = saved_y;
    soe_nz16(r, r->a);
    soe_carry(r, false);
}
