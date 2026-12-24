/**
 * Routine: $90:D732 (projectile_particle_frame_tick_or_expire)
 * Bank: $90 (ROM Offset: $10D732)
 * Calling convention: RTS
 */

#include "soe.h"
#include "soe_ram.h"

void effect_sprite_draw_bind(soe_regs r);   /* $90:D749 */


SOE_ENTRY_DB(projectile_particle_frame_tick_or_expire, 0x90D749)

/* The body is a draft (tools/c-to-rom/draft.mts --replace): the hand-written one was off where the recordings do not go
 * (the recomp's bind check: registers, flags or clocks). */
SOE_BIND(projectile_particle_frame_tick_or_expire, 0x90D732, RTS)
{
    uint16_t before;

    SOE_AT(0xD732);
    r->a = ABS16(r, PPU_FRAME_COUNTER_LOW_ADDR);
    before = r->a;
    r->x = r->y;
    r->a = before >> 1;
    soe_nz16(r, r->a);
    soe_carry(r, (before & 1u) != 0);
    if ((before & 1u) != 0) {
        SOE_AT(0xD72C);
        effect_sprite_draw_bind(soe_pass(r));
        soe_carry(r, false);
        return;
    }
    SOE_AT(0xD739);
    ABSI16(r, PROJECTILE_ACTIVE_SLOT_0_ADDR + 7u, r->x)--;
    soe_nz16(r, ABSI16(r, PROJECTILE_ACTIVE_SLOT_0_ADDR + 7u, r->x));
    if ((int16_t)ABSI16(r, PROJECTILE_ACTIVE_SLOT_0_ADDR + 7u, r->x) >= 0) {
        SOE_AT(0xD72C);
        effect_sprite_draw_bind(soe_pass(r));
        soe_carry(r, false);
        return;
    }
    SOE_AT(0xD73E);
    ABSI16(r, PROJECTILE_ACTIVE_SLOT_0_ADDR + 2u, r->x) = 0u;
    soe_carry(r, false);
}

SOE_ENTRY_DB(sub_90D6FB, 0x90D749)

/* The body is a draft (tools/c-to-rom/draft.mts --replace): the hand-written one was off where the recordings do not go
 * (the recomp's bind check: registers, flags or clocks). */
SOE_BIND(sub_90D6FB, 0x90D6FB, RTS)
{
    uint8_t saved_y;

    SOE_AT(0xD6FB);
    saved_y = (uint8_t)r->y;
    r->x = r->y;
    r->y = ABSI8(r, PROJECTILE_ACTIVE_SLOT_0_ADDR + 6u, r->y);
    soe_nz8(r, r->y);
    do {
        SOE_AT_LOOP(0xD700, r);
        soe_set_a8(r, (uint8_t)(ABSI8(r, PROJECTILE_ACTIVE_SLOT_0_ADDR + 0x0Du, r->x) - 1u));
        ABSI8(r, PROJECTILE_ACTIVE_SLOT_0_ADDR + 0x0Du, r->x) = SOE_A8(r);
        soe_carry(r, false);
        soe_set_a8(r, soe_adc8(r, SOE_A8(r), ABSI8(r, PROJECTILE_ACTIVE_SLOT_0_ADDR + 8u, r->x)));
        ABSI8(r, PROJECTILE_ACTIVE_SLOT_0_ADDR + 8u, r->x) = SOE_A8(r);
        if (r->p & SOE_Z) {
            SOE_AT(0xD710);
            soe_carry(r, true);
            soe_set_a8(r, soe_sbc8(r, 0xF9u, ABSI8(r, PROJECTILE_ACTIVE_SLOT_0_ADDR + 0x0Du, r->x)));
            if (!(r->p & SOE_N)) {
                SOE_AT(0xD718);
                if (!(r->p & SOE_Z)) {
                    goto at_D71C;
                }
            }
            SOE_AT(0xD71A);
            soe_set_a8(r, 1u);
        at_D71C:
            SOE_AT(0xD71C);
            ABSI8(r, PROJECTILE_ACTIVE_SLOT_0_ADDR + 0x0Du, r->x) = SOE_A8(r);
        }
        SOE_AT(0xD71F);
        r->x = (uint8_t)(r->x + 1u);
        r->y = (uint8_t)(r->y - 1u);
        soe_nz8(r, r->y);
    } while (r->y != 0);
    SOE_AT(0xD723);
    r->p &= (uint8_t)~(SOE_M | SOE_X);
    r->y = saved_y;
    soe_nz8(r, r->y);
    effect_sprite_draw_bind(soe_pass(r));
    soe_carry(r, false);
}
