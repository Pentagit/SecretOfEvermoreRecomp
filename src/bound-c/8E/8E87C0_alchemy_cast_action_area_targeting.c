/*
 * $8E:87C0 alchemy_cast_action_area_targeting, RTS, 16-bit A, 16-bit X and Y.
 * Alchemy formula cast action handler (all targets).
 *
 * Executes multi-target / area-of-effect alchemy spell casting, verifying ingredients and applying spell damage or
 * status effects across all target entities.
 *
 * Drafted from the asm by tools/c-to-rom/draft.mts; the description is the knowledge entry's (likely).
 */
#include "soe.h"
#include "soe_ram.h"

void joypad_acknowledge_or_clear_buttons_bind(soe_regs r);   /* $80:8597 */
void alloc_anim_alchemy_slot_bind(soe_regs r);   /* $91:9759 */
void alchemy_effect_slot_set_timer_bind(soe_regs r);   /* $91:973E */

SOE_ENTRY_DB(alchemy_cast_action_area_targeting, 0x91CE38, 0x8C88CC)

SOE_BIND(alchemy_cast_action_area_targeting, 0x8E87C0, RTS)
{
    uint16_t saved_x;
    uint16_t saved_y;

    SOE_AT(0x87C0);
    joypad_acknowledge_or_clear_buttons_bind(soe_pass(r));
    ABS16(r, TARGET_REQUEST_MASK_ADDR) = ROM16(0xC45BF5u + r->x);
    saved_x = r->x;
    r->a = r->x;
    soe_nz16(r, r->a);
    soe_call_rtl(0x91CE38u, r);   /* alchemy_formula_calc_available_casts */
    soe_nz16(r, r->a);
    soe_carry(r, true);
    if (r->a != 0) {
        SOE_AT(0x87D9);
        alloc_anim_alchemy_slot_bind(soe_pass(r));
        if (r->y == 0) {
            SOE_AT(0x87F5);
            r->a = 4u;
            r->x = saved_x;
            soe_nz16(r, r->a);
            soe_carry(r, true);
            return;
        }
        SOE_AT(0x87E2);
        saved_y = r->y;
        SOE_PUSH(0x87E2, saved_y);
        soe_carry(r, false);
        r->a = soe_adc16(r, r->y, 0x002Eu);
        ABS16(r, TARGET_SELECTION_ACTOR_LIST_PTR_ADDR) = r->a;
        r->y = 0x4E89u;
        soe_nz16(r, r->y);
        soe_call_rtl(0x8C88CCu, r);   /* combat_target_selection_cursor_loop */
        r->y = saved_y;
        if (!(r->p & SOE_C)) {
            SOE_AT(0x87FB);
            DP16(r, 0x4Cu) = ABS16(r, RING_MENU_CALLER_ACTOR_ADDR);
            r->a = saved_x;
            r->x = saved_x;
            soe_nz16(r, r->x);
            soe_call_rtl(0x91CCD8u, r);   /* calc_spell_power_and_cast */
            r->x = DP16(r, 0x4Cu);
            soe_nz16(r, r->x);
            soe_call_rtl(0x91CEE9u, r);   /* entity_clear_field78_and_flag_414e */
            r->a = ROM16(0xC45DDFu + saved_x);
            r->x = r->a;
            soe_nz16(r, r->x);
            alchemy_effect_slot_set_timer_bind(soe_pass(r));
            soe_call_rtl(0x8EAD67u, r);   /* ring_close */
            return;
        }
        SOE_AT(0x87F5);
        r->a = 4u;
        r->x = saved_x;
        soe_nz16(r, r->a);
        soe_carry(r, true);
        return;
    }
    SOE_AT(0x87D6);
    r->x = saved_x;
    soe_nz16(r, r->x);
    soe_carry(r, false);
}
