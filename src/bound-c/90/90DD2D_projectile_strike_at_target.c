/*
 * $90:DD2D projectile_strike_at_target, RTL, 16-bit A, 16-bit X and Y.
 * Projectile routine $08 — strike at the target point at once.
 *
 * No flight: the projectile runs the hit test at the target point at once (DP `$44` = `$40`, likely the reach), with its
 * own attack proc and power, then frees its slot.
 *
 * Drafted from the asm by tools/c-to-rom/draft.mts; the description is the knowledge entry's (confirmed).
 */
#include "soe.h"
#include "soe_ram.h"

SOE_ENTRY_DB(projectile_strike_at_target, 0x8FB5F2)

SOE_BIND(projectile_strike_at_target, 0x90DD2D, RTL)
{
    SOE_AT(0xDD2D);
    ABS16(r, RAW_STRIKE_POWER_ADDR) = ABSI16(r, 0x0028u, r->y);
    ABS16(r, ATTACK_SOURCE_ENTITY_ADDR) = ABSI16(r, 0x002Au, r->y);
    ABS16(r, ATTACK_TARGET_ENTITY_ADDR) = r->y;
    DP16(r, 0x3Eu) = DP16(r, 0x02u);
    DP16(r, 0x40u) = DP16(r, 0x04u);
    DP16(r, 0x44u) = 0x0040u;
    r->a = 0x0040u;
    soe_nz16(r, r->a);
    soe_call_rtl(0x8FB5F2u, r);   /* strike_projectile_hit_test_melee_enters_at */
    r->y = ABS16(r, ATTACK_TARGET_ENTITY_ADDR);
    ABSI16(r, 0x0010u, r->y) = r->d;
    ABS16(r, PROJECTILE_SLOT_CURSOR_ADDR) = r->y;
    r->a = r->d;
    soe_nz16(r, r->a);
}
