/*
 * $8E:8A91 alchemy_cast_formula_heal_target_loop, RTS, 16-bit A, 16-bit X and Y.
 * Alchemy Heal formula target loop and cast dispatcher.
 *
 * Dedicated cast dispatcher for the Heal alchemy formula (index 0x26). Checks available casts, allows player to select
 * target character, and applies healing formula math.
 *
 * Drafted from the asm by tools/c-to-rom/draft.mts; the description is the knowledge entry's (likely).
 */
#include "soe.h"
#include "soe_ram.h"

void joypad_acknowledge_or_clear_buttons_bind(soe_regs r);   /* $80:8597 */
void alloc_anim_alchemy_slot_bind(soe_regs r);   /* $91:9759 */
void alchemy_effect_slot_set_timer_bind(soe_regs r);   /* $91:973E */

SOE_OWN_DB(alchemy_cast_formula_heal_target_loop, 0x91CE38, 0x8C88CC)

SOE_BIND(alchemy_cast_formula_heal_target_loop, 0x8E8A91, RTS)
{
    uint16_t saved_y;
    uint16_t saved_y_2;
    uint8_t caller_db;
    uint16_t saved_x;

    SOE_AT(0x8A91);
    joypad_acknowledge_or_clear_buttons_bind(soe_pass(r));
    r->a = 0x0026u;
    soe_nz16(r, r->a);
    soe_call_rtl(0x91CE38u, r);   /* alchemy_formula_calc_available_casts */
    soe_nz16(r, r->a);
    soe_carry(r, true);
    if (r->a == 0) {
        SOE_AT(0x8AA1);
        soe_carry(r, false);
        return;
    }
    SOE_AT(0x8AA3);
    ABS16(r, TARGET_REQUEST_MASK_ADDR) = 0x2010u;
    r->a = 0x2010u;
    soe_nz16(r, r->a);
    alloc_anim_alchemy_slot_bind(soe_pass(r));
    if (r->y == 0) {
        SOE_AT(0x8AC5);
        r->a = 4u;
        soe_nz16(r, r->a);
        soe_carry(r, true);
        return;
    }
    SOE_AT(0x8AB2);
    saved_y = r->y;
    SOE_PUSH(0x8AB2, saved_y);
    soe_carry(r, false);
    r->a = soe_adc16(r, r->y, 0x002Eu);
    ABS16(r, TARGET_SELECTION_ACTOR_LIST_PTR_ADDR) = r->a;
    r->y = ABS16(r, SELECTED_TARGET_ACTOR_ADDR);
    soe_nz16(r, r->y);
    soe_call_rtl(0x8C88CCu, r);   /* combat_target_selection_cursor_loop */
    r->y = saved_y;
    if (r->p & SOE_C) {
        SOE_AT(0x8AC5);
        r->a = 4u;
        soe_nz16(r, r->a);
        soe_carry(r, true);
        return;
    }
    SOE_AT(0x8ACA);
    r->a = ABS16(r, RING_MENU_CALLER_ACTOR_ADDR);
    DP16(r, 0x4Cu) = r->a;
    r->x = 0x0026u;
    soe_nz16(r, r->x);
    soe_call_rtl(0x91CCD8u, r);   /* calc_spell_power_and_cast */
    saved_y_2 = r->y;
    r->x = DP16(r, 0x4Cu);
    soe_nz16(r, r->x);
    soe_call_rtl(0x91CEFEu, r);   /* entity_reset_field78_and_raise_flag_0040 */
    r->x = 0x0026u;
    soe_nz16(r, r->x);
    alchemy_effect_slot_set_timer_bind(soe_pass(r));
    caller_db = r->db;
    r->db = 0x7Eu;
    DP16(r, 0x0Eu) = RAM16(0x002Au + r->y);
    DP16(r, 0x10u) = saved_y_2;
    DP16(r, 0x74u) = 0x000Au;
    r->a = 0x000Au;
    r->x = saved_y_2;
    soe_nz16(r, r->a);
    for (;;) {
        SOE_AT_LOOP(0x8AF7, r);
        r->a = RAM16(0x0030u + r->x);
        soe_nz16(r, r->a);
        if (r->a == 0) {
            SOE_AT(0x8B33);
            r->db = caller_db;
            soe_nz8(r, caller_db);
            soe_call_rtl(0x8EAD67u, r);   /* ring_close */
            return;
        }
        SOE_AT(0x8AFC);
        alloc_anim_alchemy_slot_bind(soe_pass(r));
        r->a = r->y;
        if (r->a == 0) {
            SOE_AT(0x8B33);
            r->db = caller_db;
            soe_nz8(r, caller_db);
            soe_call_rtl(0x8EAD67u, r);   /* ring_close */
            return;
        }
        SOE_AT(0x8B03);
        RAM16(0x002Eu + r->y) = RAM16(0x0030u + r->x);
        RAM16(0x0030u + r->y) = r->d;
        RAM16(0x0028u + r->y) = DP16(r, 0x4Cu);
        RAM16(0x002Au + r->y) = DP16(r, 0x0Eu);
        RAM16(0x0030u + r->x) = r->d;
        soe_carry(r, false);
        r->a = soe_adc16(r, DP16(r, 0x74u), 4u);
        DP16(r, 0x74u) = r->a;
        RAM16(0x0016u + r->y) = r->a;
        saved_x = r->x;
        SOE_PUSH(0x8B26, saved_x);
        r->x = 0x0026u;
        soe_nz16(r, r->x);
        alchemy_effect_slot_set_timer_bind(soe_pass(r));
        r->x = (uint16_t)(saved_x + 2u);
        soe_nz16(r, r->x);
    }
}
