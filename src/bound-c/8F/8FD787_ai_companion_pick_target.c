/*
 * $8F:D787 ai_companion_pick_target (knowledge/routines/ai_companion_pick_target.md), RTS, 16-bit A and X.
 *
 * Selects an enemy target for the companion entity Y based on AI aggression setting in A (0..5).
 * Priority:
 * 1. Forced target in $7E:144F
 * 2. Last attacker in +$80,Y
 * 3. Current target in +$24,Y (if still valid and in range)
 * 4. Nearest valid enemy in active list $7E:3DDF within radius of leader $7E:0F42
 * Returns chosen target in A and X, stored to +$24,Y; Y restored from DP $4C.
 */

#include "soe.h"
#include "soe_ram.h"

void ai_companion_evaluate_target_candidate_bind(soe_regs r);   /* $8F:D82F */

SOE_WRAM_DB(ai_companion_pick_target)

SOE_ENTRY_DB(ai_companion_pick_target, 0x8FD82F)

/* The body is a draft (tools/c-to-rom/draft.mts --replace): the hand-written one was off where the recordings do not go
 * (the recomp's bind check: registers, flags or clocks). */
SOE_BIND(ai_companion_pick_target, 0x8FD787, RTS)
{
    bool kept;

    SOE_AT(0xD787);
    kept = (r->a & 0x8000u) != 0;
    r->a = (uint16_t)(r->a << 1);
    soe_carry(r, kept);
    if (r->a != 0) {
        SOE_AT(0xD78F);
        r->x = r->a;
        SOE_LOAD(0xD78F, r->x);
        r->a = ROM16(0x8FD821u + r->x);
        DP16(r, 0x12u) = r->a;
        r->x = ABS16(r, COMPANION_TARGET_ENTITY_PTR_ADDR);
        SOE_LOAD(0xD796, r->x);
        if (r->x != 0) {
            SOE_AT(0xD79B);
            r->a = ABSI16(r, 0x002Au, r->x);
            if (r->a != 0) {
                SOE_AT(0xD7A0);
                r->a = ABSI16(r, 0x0010u, r->x);
                if ((r->a & 0x0300u) != 0) {
                    SOE_AT(0xD7A8);
                    if ((r->a & 0x0100u) == 0) {
                        goto at_D7D2;
                    }
                    SOE_AT(0xD7AD);
                    DP16(r, 0x02u) = (uint16_t)(ABSI16(r, 0x001Au, r->x) + ABSI16(r, 0x0042u, r->x) - ABSI16(r, 0x001Au, r->y));
                    soe_carry(r, false);
                    r->a = soe_adc16(r, ABSI16(r, 0x001Cu, r->x), 0x0010u);
                    r->a = (uint16_t)(r->a + ABSI16(r, 0x0044u, r->x) + (r->p & SOE_C));
                    soe_carry(r, true);
                    r->a = soe_sbc16(r, r->a, ABSI16(r, 0x001Cu, r->y));
                    DP16(r, 0x04u) = r->a;
                    ABSI16(r, 0x0024u, r->y) = r->x;
                    r->a = r->x;
                    soe_nz16(r, r->a);
                    return;
                }
            }
            SOE_AT(0xD7CF);
            ABS16(r, COMPANION_TARGET_ENTITY_PTR_ADDR) = 0u;
        }
    at_D7D2:
        SOE_AT(0xD7D2);
        r->x = ABSI16(r, 0x0080u, r->y);
        soe_nz16(r, r->x);
        if (r->x != 0) {
            SOE_AT(0xD7D7);
            ai_companion_evaluate_target_candidate_bind(soe_pass(r));
            if (!(r->p & SOE_C)) {
                SOE_AT(0xD7DC);
                ABSI16(r, 0x0024u, r->y) = r->x;
                r->a = r->x;
                soe_nz16(r, r->a);
                return;
            }
        }
        SOE_AT(0xD7E1);
        r->x = ABSI16(r, 0x0024u, r->y);
        soe_nz16(r, r->x);
        if (r->x != 0) {
            SOE_AT(0xD7E6);
            ai_companion_evaluate_target_candidate_bind(soe_pass(r));
            if (!(r->p & SOE_C)) {
                SOE_AT(0xD7EB);
                r->a = r->x;
                soe_nz16(r, r->a);
                return;
            }
        }
        SOE_AT(0xD7ED);
        DP16(r, 0x14u) = 0u;
        r->x = ABS16(r, ACTIVE_ENTITY_HEAD_ADDR);
        r->y = ABS16(r, CAMERA_TARGET_ACTOR_PTR_ADDR);
        soe_nz16(r, r->x);
        do {
            SOE_AT_LOOP(0xD7F5, r);
            ai_companion_evaluate_target_candidate_bind(soe_pass(r));
            if (!(r->p & SOE_C)) {
                SOE_AT(0xD7FA);
                DP16(r, 0x12u) = r->a;
                DP16(r, 0x14u) = r->x;
            }
            SOE_AT(0xD7FE);
            r->a = ABSI16(r, 0x005Eu, r->x);
            r->x = r->a;
            soe_nz16(r, r->x);
        } while (r->x != 0);
        SOE_AT(0xD804);
        r->x = DP16(r, 0x14u);
        SOE_LOAD(0xD806, r->x);
        r->y = DP16(r, 0x4Cu);
        if (r->x == 0) {
            SOE_AT(0xD81C);
            ABSI16(r, 0x0024u, r->y) = r->x;
            r->a = r->x;
            soe_nz16(r, r->a);
            return;
        }
        SOE_AT(0xD80A);
        DP16(r, 0x02u) = (uint16_t)(ABSI16(r, 0x001Au, r->x) - ABSI16(r, 0x001Au, r->y));
        soe_carry(r, true);
        r->a = soe_sbc16(r, ABSI16(r, 0x001Cu, r->x), ABSI16(r, 0x001Cu, r->y));
        DP16(r, 0x04u) = r->a;
        SOE_AT(0xD81C);
        ABSI16(r, 0x0024u, r->y) = r->x;
        r->a = r->x;
        soe_nz16(r, r->a);
        return;
    }
    SOE_AT(0xD78A);
    ABSI16(r, 0x0024u, r->y) = r->a;
    r->x = r->a;
    soe_nz16(r, r->x);
}
