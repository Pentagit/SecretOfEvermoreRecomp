/*
 * $8F:B9F8 projectile_to_hit, RTL, 16-bit A, 16-bit X and Y.
 * Projectile to-hit — record +$07 bit 4 makes the target immune.
 *
 * A projectile's hit test. A character whose record has `+$07` bit 4 cannot be hit by projectiles at all. In vanilla
 * only record 135 has the bit.
 *
 * Drafted from the asm by tools/c-to-rom/draft.mts; the description is the knowledge entry's (confirmed).
 */
#include "soe.h"
#include "soe_ram.h"

SOE_ENTRY_DB(projectile_to_hit, 0x8FBA06)

SOE_BIND(projectile_to_hit, 0x8FB9F8, RTL)
{
    SOE_AT(0xB9F8);
    r->x = ABSI16(r, 0x0060u, r->y);
    SOE_LOAD(0xB9F8, r->x);
    r->a = LONG16(0x8E0007u + r->x);
    r->p = (uint8_t)((r->p & ~SOE_N) | ((int16_t)r->a < 0 ? SOE_N : 0));
    soe_bit_imm(r, r->a, 0x0010u);
    if ((r->a & 0x0010u) == 0) {
        SOE_AT(0xBA06);
        soe_call_rtl(0x8FBA06u, r);   /* melee_to_hit_roll */
        return;
    }
    SOE_AT(0xBA04);
    soe_carry(r, false);
}
