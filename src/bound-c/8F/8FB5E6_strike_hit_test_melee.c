/*
 * $8F:B5E6 strike_hit_test_melee, RTL, 16-bit A, 16-bit X and Y.
 * Melee weapon strike hit test entry point.
 *
 * Melee weapon strike hit test entry point called by animation bytecode command `0x47`. Resolves the attacker's weapon
 * action ID from master table `$8E:0030,x` into `$7E:0E9A`, then enters the general candidate hit test loop at
 * `$8F:B5F2`. Sweeps active entities list `$7E:3DDF`, filtering allies, invulnerable entities, and repeat hits before
 * applying the $2r \times 2r$ torso hurtbox equation against the strike box.
 *
 * Drafted from the asm by tools/c-to-rom/draft.mts; the description is the knowledge entry's (confirmed).
 */
#include "soe.h"
#include "soe_ram.h"

SOE_ENTRY_DB(strike_hit_test_melee, 0x8FB5F2)

SOE_BIND(strike_hit_test_melee, 0x8FB5E6, RTL)
{
    SOE_AT(0xB5E6);
    r->y = DP16(r, 0x4Cu);
    r->x = ABSI16(r, 0x0060u, r->y);
    SOE_LOAD(0xB5E8, r->x);
    r->a = LONG16(0x8E0030u + r->x);
    ABS16(r, ATTACK_SOURCE_ENTITY_ADDR) = r->a;
    soe_nz16(r, r->a);
    soe_call_rtl(0x8FB5F2u, r);   /* strike_projectile_hit_test_melee_enters_at */
}
