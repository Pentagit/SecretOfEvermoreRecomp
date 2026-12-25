/*
 * $90:DE88 projectile_linear_flight_position_and_collision_tick, RTS, 16-bit A, 16-bit X and Y.
 * Updates linear horizontal and vertical flight coordinates for non-ballistic projectiles and tests hitboxes.
 *
 * Low confidence — Updates linear horizontal and vertical flight coordinates for non-ballistic projectiles and tests
 * hitboxes.
 *
 * Drafted from the asm by tools/c-to-rom/draft.mts; the description is the knowledge entry's (guess).
 */
#include "soe.h"
#include "soe_ram.h"

void sub_90DE7B_bind(soe_regs r);   /* $90:DE7B */

SOE_ENTRY_DB(projectile_linear_flight_position_and_collision_tick, 0x9080D2, 0x8FB5F2, 0x90DE7B)

SOE_BIND(projectile_linear_flight_position_and_collision_tick, 0x90DE88, RTS)
{
    bool kept;

    SOE_AT(0xDE88);
    ABSI16(r, 0x001Eu, r->y)--;
    r->x = r->y;
    soe_nz16(r, ABSI16(r, 0x001Eu, r->y));
    if ((int16_t)ABSI16(r, 0x001Eu, r->y) < 0) {
        SOE_AT(0xDEF3);
        r->a = 0x0040u;
        soe_nz16(r, r->a);
        sub_90DE7B_bind(soe_pass(r));
        return;
    }
    SOE_AT(0xDE91);
    soe_call_rtl(0x9080D2u, r);   /* entity_anim_frame_advance_step */
    DP16(r, 0x4Au) = ABSI16(r, 0x0018u, r->y);
    SOE_AT(0xDEB5);
    r->a = (uint16_t)(ABSI16(r, 0x0020u, r->y) + ABSI16(r, 0x0014u, r->y));
    ABSI16(r, 0x0014u, r->y) = r->a;
    DP16(r, 0x46u) = r->a >> 4;
    soe_carry(r, false);
    r->a = soe_adc16(r, ABSI16(r, 0x0022u, r->y), ABSI16(r, 0x0016u, r->y));
    ABSI16(r, 0x0016u, r->y) = r->a;
    DP16(r, 0x48u) = r->a >> 4;
    DP16(r, 0x3Eu) = 0x0010u;
    DP16(r, 0x40u) = 0x0010u;
    DP16(r, 0x44u) = 0x0040u;
    ABS16(r, RAW_STRIKE_POWER_ADDR) = ABSI16(r, 0x0028u, r->y);
    kept = ((r->a >> 3) & 1u) != 0;
    r->a = ABSI16(r, 0x002Au, r->y);
    ABS16(r, ATTACK_SOURCE_ENTITY_ADDR) = r->a;
    ABS16(r, ATTACK_TARGET_ENTITY_ADDR) = r->y;
    soe_nz16(r, r->a);
    soe_carry(r, kept);
    soe_call_rtl(0x8FB5F2u, r);   /* strike_projectile_hit_test_melee_enters_at */
}
