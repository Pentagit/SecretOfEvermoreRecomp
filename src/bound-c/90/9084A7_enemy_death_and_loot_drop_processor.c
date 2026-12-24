/*
 * $90:84A7 enemy_death_and_loot_drop_processor, RTS, 8-bit A, 16-bit X and Y.
 * Enemy death command, exp/gold reward and loot roll dispatcher.
 *
 * Processes enemy defeat in combat: evaluates boss/cutscene death script triggers, awards experience and era currency to
 * the party, and rolls random number generation against the enemy loot drop table to spawn reward items.
 *
 * Drafted from the asm by tools/c-to-rom/draft.mts; the description is the knowledge entry's (likely).
 */
#include "soe.h"
#include "soe_ram.h"

void alloc_anim_alchemy_slot_bind(soe_regs r);   /* $91:9759 */
void alchemy_effect_slot_set_timer_bind(soe_regs r);   /* $91:973E */
void cutscene_script_enqueue_bind(soe_regs r);   /* $8C:C521 */
void random_number_generator_bind(soe_regs r);   /* $80:859B */
void anim_record_check_script_ref_matches_bind(soe_regs r);   /* $90:8139 */

SOE_ENTRY_DB(enemy_death_and_loot_drop_processor, 0x8CCE4D, 0x8FC09A, 0x91BB27, 0x8F827A, 0x8F8689, 0x908139)

SOE_BIND(enemy_death_and_loot_drop_processor, 0x9084A7, RTS)
{
    uint16_t saved_y;
    uint16_t saved_y_2;

    SOE_AT(0x84A7);
    r->x = ABSI16(r, 0x002Au, r->y);
    if (r->x == 0) {
        SOE_AT(0x84BF);
        r->p &= (uint8_t)~SOE_M;
        r->a = ABSI16(r, 0x0068u, r->y);
        if ((r->a & 0x0200u) == 0) {
            SOE_AT(0x84DF);
            soe_cmp16(r, r->y, 0x4E89u);
            if (r->y >= 0x4E89u) {
                SOE_AT(0x84E4);
                r->a = ABSI16(r, 0x00ACu, r->y);
                soe_nz16(r, r->a);
                if (r->a == 0) {
                    SOE_AT(0x8546);
                    soe_call_rtl(0x91BB27u, r);   /* entity_clear_all_particle_effect_slots */
                    r->p |= SOE_M;
                    soe_cmp16(r, r->y, 0x4F37u);
                    if (r->y != 0x4F37u) {
                        SOE_AT(0x8554);
                        ABS16(r, PLAYER_DAMAGE_REACTION_ACTOR_ADDR) = r->y;
                        goto at_84AC;
                    }
                    SOE_AT(0x8551);
                    goto at_84AC;
                }
                SOE_AT(0x84EB);
                ABSI16(r, 0x00ACu, r->y) = r->d;
                ABSI16(r, 0x0014u, r->y) |= 8u;
                ABSI16(r, 0x002Au, r->y) = 1u;
                ABSI16(r, 0x0076u, r->y) = r->d;
                saved_y = r->y;
                SOE_PUSH(0x8502, saved_y);
                saved_y_2 = r->y;
                SOE_PUSH(0x8503, saved_y_2);
                r->a = r->d;
                soe_nz16(r, r->a);
                alloc_anim_alchemy_slot_bind(soe_pass(r));
                if (r->y != 0) {
                    SOE_AT(0x8516);
                    ABSI16(r, 0x0028u, r->y) = saved_y_2;
                    ABSI16(r, 0x002Eu, r->y) = saved_y_2;
                    ABSI16(r, 0x0030u, r->y) = r->d;
                    ABSI16(r, 0x002Au, r->y) = 0x003Cu;
                    r->a = 0x003Cu;
                    r->x = 8u;
                    soe_nz16(r, r->x);
                    alchemy_effect_slot_set_timer_bind(soe_pass(r));
                    r->y = saved_y;
                    soe_nz16(r, r->y);
                } else {
                    SOE_AT(0x850B);
                    r->a = 0x003Cu;
                    r->y = saved_y;
                    soe_nz16(r, r->a);
                    soe_call_rtl(0x8FC09Au, r);   /* entity_hp_heal_commit */
                }
                SOE_AT(0x852F);
                soe_call_rtl(0x91BB27u, r);   /* entity_clear_all_particle_effect_slots */
                DP16(r, 0x22u) = 0x7713u;
                DP16(r, 0x24u) = 0x00C4u;
                r->a = 0x00C4u;
                soe_nz16(r, r->a);
                cutscene_script_enqueue_bind(soe_pass(r));
                r->p |= SOE_M;
                goto at_84AC;
            }
        } else {
            SOE_AT(0x84C9);
            ABSI16(r, 0x0068u, r->y) = r->a & 0xFDFFu;
            r->a = 0x0200u;
            soe_nz16(r, r->a);
            soe_call_rtl(0x8CCE4Du, r);   /* script_start_entity_event_script */
            soe_cmp16(r, r->y, 0x4E89u);
            if (r->y >= 0x4E89u) {
                SOE_AT(0x84DB);
                r->p |= SOE_M;
                goto at_84AC;
            }
        }
        SOE_AT(0x855A);
        soe_call_rtl(0x8F827Au, r);   /* combat_party_exp_award_and_level_up_check */
        soe_call_rtl(0x8F8689u, r);   /* award_kill_money */
        r->y = DP16(r, 0x4Cu);
        r->x = ABSI16(r, 0x0060u, r->y);
        SOE_LOAD(0x8564, r->x);
        r->a = LONG16(0x8E0029u + r->x) & 0x00FFu;
        DP16(r, 0x12u) = r->a;
        soe_nz16(r, r->a);
        random_number_generator_bind(soe_pass(r));
        soe_cmp16(r, r->a & 0x007Fu, DP16(r, 0x12u));
        if ((r->a & 0x007Fu) >= DP16(r, 0x12u)) {
            SOE_AT(0x858D);
            r->a = LONG16(0x8E0042u + r->x);
        } else {
            SOE_AT(0x857B);
            ABSI16(r, 0x0068u, r->y) = ABS16(r, ROOM_HOOK_0_MASK_ADDR);
            ABSI16(r, 0x0066u, r->y) = ABS16(r, ROOM_HOOK_0_SCRIPT_ID_ADDR);
            r->a = LONG16(0x8E0044u + r->x);
        }
        SOE_AT(0x8591);
        r->x = r->a;
        soe_nz16(r, r->x);
        if (r->x == 0) {
            SOE_AT(0x85A5);
            r->p |= SOE_M;
            return;
        }
        SOE_AT(0x8594);
        anim_record_check_script_ref_matches_bind(soe_pass(r));
        r->a = ABSI16(r, DIRECT_PAGE_BLOCK_ADDR, r->y);
        DP16(r, 0x5Du) = r->a;
        r->p |= SOE_M;
        soe_set_a8(r, ABSI8(r, 0x0002u, r->y));
        DP8(r, 0x5Fu) = SOE_A8(r);
        soe_nz8(r, SOE_A8(r));
        return;
    }
at_84AC:
    SOE_AT(0x84AC);
    r->x = ABSI16(r, 0x0076u, r->y);
    soe_nz16(r, r->x);
    if (r->x != 0) {
        SOE_AT(0x84BE);
        return;
    }
    SOE_AT(0x84B1);
    r->p &= (uint8_t)~SOE_M;
    r->a = ABSI16(r, 0x0012u, r->y) & 0xFB87u;
    ABSI16(r, 0x0012u, r->y) = r->a;
    r->p |= SOE_M;
    soe_nz16(r, r->a);
    SOE_AT(0x84BE);
}
