/*
 * $90:DE9C projectile_ballistic_arc_gravity_and_ground_strike, RTS, 16-bit A, 16-bit X and Y.
 * Applies downward gravitational acceleration to ballistic projectiles and tests ground strike contact.
 *
 * Low confidence — Applies downward gravitational acceleration to ballistic projectiles and tests ground strike contact.
 *
 * Drafted from the asm by tools/c-to-rom/draft.mts; the description is the knowledge entry's (guess).
 */
#include "soe.h"
#include "soe_ram.h"

void sub_90DE7B_bind(soe_regs r);   /* $90:DE7B */

SOE_ENTRY_DB(projectile_ballistic_arc_gravity_and_ground_strike, 0x9080D2, 0x8FB5F2, 0x90DE7B)

SOE_BIND(projectile_ballistic_arc_gravity_and_ground_strike, 0x90DE9C, RTS)
{
    bool kept;

    SOE_AT(0xDE9C);
    soe_call_rtl(0x9080D2u, r);   /* entity_anim_frame_advance_step */
    r->a = (uint16_t)(ABSI16(r, 0x0024u, r->y) - 1u);
    ABSI16(r, 0x0024u, r->y) = r->a;
    soe_carry(r, false);
    r->a = soe_adc16(r, r->a, ABSI16(r, 0x0018u, r->y));
    if (r->p & SOE_N) {
        SOE_AT(0xDEF3);
        r->a = 0x0040u;
        soe_nz16(r, r->a);
        sub_90DE7B_bind(soe_pass(r));
        return;
    }
    SOE_AT(0xDEB0);
    ABSI16(r, 0x0018u, r->y) = r->a;
    DP16(r, 0x4Au) = r->a;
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
