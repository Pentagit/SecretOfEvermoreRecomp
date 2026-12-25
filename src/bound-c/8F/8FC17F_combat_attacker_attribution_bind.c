/*
 * $8F:C17F combat_attacker_attribution_bind (knowledge/routines/combat_attacker_attribution_bind.md), RTL, 16-bit A and X.
 *
 * Binds attacker entity in DP $4C to victim entity Y:
 * 1. Sets victim target +$24,Y and last attacker +$80,Y to attacker.
 * 2. If victim is player (Y >= $4E89), updates $7E:4EAD (Boy) and $7E:4F5B (Dog) with attacker pointer.
 * 3. If victim is enemy (Y < $4E89), updates $7E:4EAD and $7E:4F5B with victim pointer, then traverses
 *    the active entity list ($7E:3DDF) and assigns all entities of the same species to target the attacker
 *    (pack retaliation mechanic).
 */

#include "soe.h"
#include "soe_ram.h"

SOE_WRAM_DB(combat_attacker_attribution_bind)

/* The body is a draft (tools/c-to-rom/draft.mts --replace): the hand-written one was off where the recordings do not go
 * (the recomp's bind check: registers, flags or clocks). */
SOE_BIND(combat_attacker_attribution_bind, 0x8FC17F, RTL)
{
    uint16_t saved_y;
    uint16_t saved_a;

    SOE_AT(0xC17F);
    r->x = DP16(r, 0x4Cu);
    ABSI16(r, 0x0024u, r->y) = r->x;
    ABSI16(r, 0x0080u, r->y) = r->x;
    r->a = r->x;
    soe_cmp16(r, r->y, 0x4E89u);
    if (r->y >= 0x4E89u) {
        SOE_AT(0xC1B4);
        ABS16(r, ENTITY_PLAYER_BOY_ADDR + 0x24u) = r->x;
        ABS16(r, ENTITY_COMPANION_DOG_ADDR + 0x24u) = r->x;
        return;
    }
    SOE_AT(0xC18D);
    ABS16(r, ENTITY_PLAYER_BOY_ADDR + 0x24u) = r->y;
    ABS16(r, ENTITY_COMPANION_DOG_ADDR + 0x24u) = r->y;
    saved_y = r->y;
    SOE_PUSH(0xC193, saved_y);
    r->a = ABSI16(r, 0x0060u, r->y);
    saved_a = r->a;
    SOE_PUSH(0xC197, saved_a);
    r->y = ABS16(r, ACTIVE_ENTITY_HEAD_ADDR);
    soe_nz16(r, r->y);
    do {
        SOE_AT_LOOP(0xC19B, r);
        r->a = ABSI16(r, 0x0060u, r->y);
        soe_cmp16(r, r->a, saved_a);
        if (r->a == saved_a) {
            SOE_AT(0xC1A2);
            soe_cmp16(r, r->a, ABSI16(r, 0x0060u, r->x));
            if (r->a != ABSI16(r, 0x0060u, r->x)) {
                SOE_AT(0xC1A7);
                ABSI16(r, 0x0024u, r->y) = r->x;
            }
        }
        SOE_AT(0xC1AB);
        r->a = ABSI16(r, 0x005Eu, r->y);
        r->y = r->a;
        soe_nz16(r, r->y);
    } while (r->y != 0);
    SOE_AT(0xC1B1);
    r->a = saved_a;
    r->y = saved_y;
    soe_nz16(r, r->y);
}
