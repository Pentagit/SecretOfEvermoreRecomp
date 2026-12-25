/*
 * $8F:BA06 melee_to_hit_roll, RTL, 16-bit A, 16-bit X and Y.
 * Melee to-hit roll — marks the target as struck by this attacker, then rolls.
 *
 * `$8F:B75A` calls this routine for a candidate melee target. The callable entry is `$8F:BA06`; `$8F:BA27` is the
 * evade-row lookup within it, and control returns at `$8F:BAAE`. Before the roll, the routine updates attacker/target
 * fields `+$14`, `+$16`, `+$36`, and `+$38` as shown by the instructions. The strike test `$8F:B61E` skips a target
 * whose `+$36` is the attacker.
 *
 * Drafted from the asm by tools/c-to-rom/draft.mts; the description is the knowledge entry's (confirmed).
 */
#include "soe.h"
#include "soe_ram.h"

void random_number_generator_bind(soe_regs r);   /* $80:859B */

SOE_WRAM_DB(melee_to_hit_roll)

SOE_BIND(melee_to_hit_roll, 0x8FBA06, RTL)
{
    uint16_t saved_a;

    SOE_AT(0xBA06);
    r->x = DP16(r, 0x4Cu);
    SOE_LOAD(0xBA06, r->x);
    ABSI16(r, 0x0016u, r->x) |= 0x0010u;
    ABSI16(r, 0x0014u, r->x) &= 0xFDFFu;
    ABSI16(r, 0x0036u, r->y) = r->x;
    ABSI16(r, 0x0038u, r->y) = 0x0014u;
    r->x = ABSI16(r, 0x0060u, r->y);
    SOE_LOAD(0xBA24, r->x);
    r->x = ((uint16_t)(LONG16(0x8E001Fu + r->x) + 1u) >> 1) & 0xFFFEu;
    SOE_LOAD(0xBA30, r->x);
    DP16(r, 0x12u) = ROM16(0x8FBAAFu + r->x);
    r->x = DP16(r, 0x4Cu);
    SOE_LOAD(0xBA37, r->x);
    r->x = ABSI16(r, 0x0060u, r->x);
    SOE_AT(0xBA3C);
    SOE_LOAD(0xBA3C, r->x);
    r->a = r->y ^ 0x01BEu;
    if (r->a == ABS16(r, CAMERA_TARGET_ACTOR_PTR_ADDR)) {
        SOE_AT(0xBA46);
        r->a = LONG16(0x8E0007u + r->x);
        if ((r->a & 2u) != 0) {
            SOE_AT(0xBA4F);
            r->a = (uint16_t)(0xFFE2u + LONG16(0x8E0021u + r->x) + 1u);
            goto at_BA5E;
        }
    }
    SOE_AT(0xBA59);
    r->a = (uint16_t)(LONG16(0x8E0021u + r->x) + 1u);
at_BA5E:
    SOE_AT(0xBA5E);
    saved_a = r->a;
    SOE_PUSH(0xBA5E, saved_a);
    if (r->x != 0x0A26u) {
        SOE_AT(0xBA64);
        if (r->x != 0x0A70u) {
            SOE_AT(0xBA69);
            r->a = ABS16(r, CHARM_FLAGS_ADDR + 1u);
            if ((r->a & 0x0020u) != 0) {
                SOE_AT(0xBA71);
                r->a = (uint16_t)(saved_a - 0x000Au);
                if ((int16_t)r->a < 0) {
                    SOE_AT(0xBA79);
                    r->a = r->d;
                }
                SOE_AT(0xBA7A);
                saved_a = r->a;
                SOE_PUSH(0xBA7A, saved_a);
            }
        }
    }
    SOE_AT(0xBA7C);
    r->a = saved_a;
    if ((int16_t)r->a < 0) {
        SOE_AT(0xBA7F);
        r->a = r->d;
    }
    SOE_AT(0xBA80);
    if ((int16_t)(r->a - 0x0064u) >= 0) {
        SOE_AT(0xBA85);
        r->a = 0x0064u;
    }
    SOE_AT(0xBA88);
    soe_carry(r, false);
    r->a = soe_adc16(r, (r->a & 0xFFFCu) >> 1, DP16(r, 0x12u));
    r->x = r->a;
    SOE_LOAD(0xBA8E, r->x);
    r->a = LONG16(0x8F0000u + r->x);
    soe_nz16(r, r->a);
    if (r->a == 0) {
        SOE_AT(0xBAA4);
        r->a = ABSI16(r, 0x0012u, r->y) | 0x0040u;
        ABSI16(r, 0x0012u, r->y) = r->a;
        soe_nz16(r, r->a);
        soe_carry(r, false);
        return;
    }
    SOE_AT(0xBA95);
    DP16(r, 0x12u) = r->a;
    random_number_generator_bind(soe_pass(r));
    r->a &= 0x7FFFu;
    soe_cmp16(r, r->a, DP16(r, 0x12u));
    if (r->a >= DP16(r, 0x12u)) {
        SOE_AT(0xBAA4);
        r->a = ABSI16(r, 0x0012u, r->y) | 0x0040u;
        ABSI16(r, 0x0012u, r->y) = r->a;
        soe_nz16(r, r->a);
        soe_carry(r, false);
        return;
    }
    SOE_AT(0xBAA2);
    soe_carry(r, true);
}
