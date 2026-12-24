/*
 * $8F:D1BF ai_companion_tether, RTS, 16-bit A, 16-bit X and Y.
 * Companion tether: limits in breadcrumb steps, drop the target and follow.
 *
 * How `$8F:AB0B` measures is not decoded.
 *
 * Drafted from the asm by tools/c-to-rom/draft.mts; the description is the knowledge entry's (likely).
 */
#include "soe.h"
#include "soe_ram.h"

void entity_set_flag_0800_target_lock_bind(soe_regs r);   /* $8F:9C15 */
void multipart_child_free_primary_bind(soe_regs r);   /* $8F:98FE */

SOE_WRAM_DB(ai_companion_tether)

SOE_ENTRY_DB(ai_companion_tether, 0x8FAB0B, 0x8F9C15, 0x90824B, 0x8F9C24, 0x8F98FE, 0x908279)

SOE_BIND(ai_companion_tether, 0x8FD1BF, RTS)
{
    uint16_t pulled;
    uint16_t pulled_2;
    uint16_t pulled_3;
    uint16_t pulled_4;
    uint16_t pulled_5;
    bool kept;

    SOE_AT(0xD1BF);
    if (ABS16(r, COMPANION_TIGHT_TETHER_ADDR) == 0) {
        SOE_AT(0xD1DE);
        ABS16(r, COMPANION_TETHER_MAX_STEPS_ADDR) = 0x000Au;
        ABS16(r, COMPANION_TETHER_FOLLOW_STEPS_ADDR) = 6u;
        ABS16(r, COMPANION_TETHER_WARN_STEPS_ADDR) = 8u;
        ABS16(r, COMPANION_TETHER_MIN_STEPS_ADDR) = 3u;
    } else {
        SOE_AT(0xD1C4);
        ABS16(r, COMPANION_TETHER_MAX_STEPS_ADDR) = 4u;
        ABS16(r, COMPANION_TETHER_FOLLOW_STEPS_ADDR) = 3u;
        ABS16(r, COMPANION_TETHER_WARN_STEPS_ADDR) = 3u;
        ABS16(r, COMPANION_TETHER_MIN_STEPS_ADDR) = 1u;
    }
    SOE_AT(0xD1F6);
    r->a = ABSI16(r, 0x0078u, r->y);
    soe_cmp16(r, r->a, 1u);
    if (r->a == 1u) {
        SOE_AT(0xD214);
        r->a = ABS16(r, COMPANION_TETHER_MIN_STEPS_ADDR);
        soe_nz16(r, r->a);
        soe_call_rtl(0x8FAB0Bu, r);   /* sub_8FAB0B */
        r->y = DP16(r, 0x4Cu);
        kept = r->p & SOE_C;
        soe_nz16(r, r->y);
        if (!kept) {
            SOE_AT(0xD223);
            pulled_5 = soe_pull16(0x8FD223u);
            r->a = pulled_5;
            soe_nz16(r, r->a);
            entity_set_flag_0800_target_lock_bind(soe_pass(r));
            soe_call_rtl(0x908279u, r);   /* sub_908279 */
            return;
        }
        SOE_AT(0xD21F);
        return;
    }
    SOE_AT(0xD1FE);
    soe_cmp16(r, r->a, 2u);
    if (r->a == 2u) {
        SOE_AT(0xD22C);
        r->a = ABS16(r, COMPANION_TETHER_MAX_STEPS_ADDR);
        soe_nz16(r, r->a);
        soe_call_rtl(0x8FAB0Bu, r);   /* sub_8FAB0B */
        r->y = DP16(r, 0x4Cu);
        if (r->p & SOE_C) {
            SOE_AT(0xD237);
            soe_cmp16(r, r->a, ABS16(r, COMPANION_TETHER_FOLLOW_STEPS_ADDR));
            if (r->a >= ABS16(r, COMPANION_TETHER_FOLLOW_STEPS_ADDR)) {
                SOE_AT(0xD242);
                pulled_3 = soe_pull16(0x8FD242u);
                r->a = pulled_3;
                soe_nz16(r, r->a);
                entity_set_flag_0800_target_lock_bind(soe_pass(r));
                soe_call_rtl(0x90824Bu, r);   /* entity_anim_set_walk */
                return;
            }
            SOE_AT(0xD23C);
            soe_cmp16(r, r->a, ABS16(r, COMPANION_TETHER_MIN_STEPS_ADDR));
            if (r->a >= ABS16(r, COMPANION_TETHER_MIN_STEPS_ADDR)) {
                SOE_AT(0xD24E);
                r->a = ABS16(r, ENTITY_TICK_FLAGS_12_ADDR);
                r->p = (uint8_t)((r->p & ~SOE_N) | ((int16_t)r->a < 0 ? SOE_N : 0));
                soe_bit_imm(r, r->a, 1u);
                if ((r->a & 1u) != 0) {
                    SOE_AT(0xD25F);
                    return;
                }
                SOE_AT(0xD256);
                pulled_2 = soe_pull16(0x8FD256u);
                r->a = pulled_2;
                soe_nz16(r, r->a);
                soe_call_rtl(0x8F9C24u, r);   /* companion_waypoint_prune_and_steer */
                soe_call_rtl(0x90824Bu, r);   /* entity_anim_set_walk */
                return;
            }
            SOE_AT(0xD241);
            return;
        }
    } else {
        SOE_AT(0xD203);
        r->a = ABS16(r, COMPANION_TETHER_MAX_STEPS_ADDR);
        soe_nz16(r, r->a);
        soe_call_rtl(0x8FAB0Bu, r);   /* sub_8FAB0B */
        r->y = DP16(r, 0x4Cu);
        if (r->p & SOE_C) {
            SOE_AT(0xD20E);
            soe_cmp16(r, r->a, ABS16(r, COMPANION_TETHER_WARN_STEPS_ADDR));
            if (r->a >= ABS16(r, COMPANION_TETHER_WARN_STEPS_ADDR)) {
                SOE_AT(0xD24B);
                pulled = soe_pull16(0x8FD24Bu);
                SOE_AT(0xD278);
                ABSI16(r, 0x0078u, r->y) = 2u;
                ABSI16(r, 0x0024u, r->y) = r->d;
                DP16(r, 0x4Eu) = 0u;
                r->a = r->d;
                soe_nz16(r, r->a);
                entity_set_flag_0800_target_lock_bind(soe_pass(r));
                soe_call_rtl(0x90824Bu, r);   /* entity_anim_set_walk */
                return;
            }
            SOE_AT(0xD213);
            return;
        }
    }
    SOE_AT(0xD220);
    pulled_4 = soe_pull16(0x8FD220u);
    r->a = pulled_4;
    soe_nz16(r, r->a);
    SOE_AT(0xD260);
    multipart_child_free_primary_bind(soe_pass(r));
    ABSI16(r, 0x0078u, r->y) = 1u;
    ABSI16(r, 0x0024u, r->y) = r->d;
    DP16(r, 0x4Eu) = 0u;
    r->a = r->d;
    soe_nz16(r, r->a);
    entity_set_flag_0800_target_lock_bind(soe_pass(r));
    soe_call_rtl(0x908279u, r);   /* sub_908279 */
}
