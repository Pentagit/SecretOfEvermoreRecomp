/*
 * $90:D506 particle_emitter_bind_flags_and_launch, RTL, 16-bit A, 16-bit X and Y.
 * Bind particle attribute flags $10 and launch emitter.
 *
 * Saves registers, sets particle attribute flags `<$02> = <$02> | $10`, and branches to particle emitter launch entry
 * point `$90:D513`.
 *
 * Drafted from the asm by tools/c-to-rom/draft.mts; the description is the knowledge entry's (confirmed).
 */
#include "soe.h"
#include "soe_ram.h"

SOE_BIND(particle_emitter_bind_flags_and_launch, 0x90D506, RTL)
{
    uint16_t saved_x;
    uint16_t saved_y;

    SOE_AT(0xD506);
    saved_x = r->x;
    saved_y = r->y;
    r->a = DP16(r, 0x02u) | 0x0010u;
    SOE_AT(0xD513);
    soe_carry(r, ((SOE_A8(r) << 2) & 0x80u) != 0);
    r->x = r->a;
    soe_set_a8(r, soe_adc8(r, (uint8_t)(SOE_A8(r) << 3), DP8(r, 0x04u)));
    r->y = r->a;
    if (ABSI8(r, PALETTE_ANIM_RATE_ADDR, r->x) != 0) {
        SOE_AT(0xD521);
        soe_set_a8(r, (uint8_t)r->y);
        soe_cmp8(r, SOE_A8(r), ABSI8(r, PALETTE_ANIM_COLOR_INDEX_ADDR, r->x));
        if (SOE_A8(r) != ABSI8(r, PALETTE_ANIM_COLOR_INDEX_ADDR, r->x)) {
            SOE_AT(0xD527);
            r->x++;
            soe_cmp8(r, SOE_A8(r), ABSI8(r, PALETTE_ANIM_COLOR_INDEX_ADDR, r->x));
            if (SOE_A8(r) != ABSI8(r, PALETTE_ANIM_COLOR_INDEX_ADDR, r->x)) {
                SOE_AT(0xD52D);
                if (ABSI8(r, PALETTE_ANIM_RATE_ADDR, r->x) != 0) {
                    SOE_AT(0xD532);
                    r->x -= 2u;
                }
            }
        }
    }
    SOE_AT(0xD534);
    ABSI8(r, PALETTE_ANIM_COLOR_INDEX_ADDR, r->x) = (uint8_t)r->y;
    soe_set_a8(r, DP8(r, 0x08u));
    ABSI8(r, PALETTE_ANIM_RATE_ADDR, r->x) = SOE_A8(r);
    if ((int8_t)SOE_A8(r) < 0) {
        SOE_AT(0xD54C);
        ABSI8(r, PALETTE_ANIM_FRAME_TIMER_ADDR, r->x) = (uint8_t)((SOE_A8(r) - 1u) ^ 0xFFu);
        soe_set_a8(r, DP8(r, 0x06u));
        ABSI8(r, PALETTE_ANIM_INTERP_A_ADDR, r->x) = SOE_A8(r);
        ABSI8(r, PALETTE_ANIM_INTERP_B_ADDR, r->x) = 0u;
        SOE_AT(0xD55A);
        r->x = saved_x;
        r->y = saved_y;
        soe_nz16(r, r->x);
        return;
    }
    SOE_AT(0xD53F);
    ABSI8(r, PALETTE_ANIM_FRAME_TIMER_ADDR, r->x) = SOE_A8(r);
    soe_set_a8(r, DP8(r, 0x06u));
    ABSI8(r, PALETTE_ANIM_INTERP_B_ADDR, r->x) = SOE_A8(r);
    ABSI8(r, PALETTE_ANIM_INTERP_A_ADDR, r->x) = 0u;
    SOE_AT(0xD55A);
    r->x = saved_x;
    r->y = saved_y;
    soe_nz16(r, r->x);
}
