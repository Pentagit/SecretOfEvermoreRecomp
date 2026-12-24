/*
 * $8F:D988 ai_keep_going, RTS, 16-bit A, 16-bit X and Y.
 * Keep going: follow a set path, or return to re-plan after hitting something.
 *
 * Keep going: follow a set path, or return to re-plan after hitting something.
 *
 * Drafted from the asm by tools/c-to-rom/draft.mts; the description is the knowledge entry's (likely).
 */
#include "soe.h"
#include "soe_ram.h"

void entity_set_flag_0800_target_lock_bind(soe_regs r);   /* $8F:9C15 */

SOE_ENTRY_DB(ai_keep_going, 0x8F9C24, 0x90824B, 0x8F9C15)

SOE_BIND(ai_keep_going, 0x8FD988, RTS)
{
    uint16_t pulled;
    uint16_t pulled_2;

    SOE_AT(0xD988);
    r->a = ABSI16(r, 0x006Au, r->y);
    if ((int16_t)r->a < 0) {
        SOE_AT(0xD9A8);
        r->a = ABS16(r, ENTITY_TICK_FLAGS_12_ADDR);
        if ((r->a & 1u) == 0) {
            SOE_AT(0xD9B8);
            pulled_2 = soe_pull16(0x8FD9B8u);
            r->a = pulled_2;
            soe_nz16(r, r->a);
            soe_own_return(r);
            return;
        }
        SOE_AT(0xD9B0);
        r->a = ABSI16(r, 0x000Eu, r->y);
        soe_cmp16(r, r->a, 0x0014u);
        if (r->a >= 0x0014u) {
            SOE_AT(0xD9BA);
            return;
        }
        SOE_AT(0xD9B8);
        pulled_2 = soe_pull16(0x8FD9B8u);
        r->a = pulled_2;
        soe_nz16(r, r->a);
        soe_own_return(r);
        return;
    }
    SOE_AT(0xD98D);
    DP16(r, 0x4Eu) = r->a;
    pulled = soe_pull16(0x8FD98Fu);
    r->a = ABS16(r, ENTITY_TICK_FLAGS_10_ADDR);
    r->p = (uint8_t)((r->p & ~SOE_N) | ((int16_t)r->a < 0 ? SOE_N : 0));
    soe_bit_imm(r, r->a, 0x0800u);
    if ((r->a & 0x0800u) != 0) {
        SOE_AT(0xD9A0);
        entity_set_flag_0800_target_lock_bind(soe_pass(r));
        soe_call_rtl(0x90824Bu, r);   /* entity_anim_set_walk */
        return;
    }
    SOE_AT(0xD998);
    soe_call_rtl(0x8F9C24u, r);   /* companion_waypoint_prune_and_steer */
    soe_call_rtl(0x90824Bu, r);   /* entity_anim_set_walk */
}
