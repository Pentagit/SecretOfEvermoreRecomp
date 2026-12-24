/*
 * $8E:8A3C alchemy_cast_formula_flash_target_loop, RTS, 16-bit A, 16-bit X and Y.
 * Alchemy Flash formula target loop and cast dispatcher.
 *
 * Dedicated cast dispatcher for the Flash alchemy formula (index 0x0C). Verifies ingredients and dispatches offensive
 * fire damage.
 *
 * Drafted from the asm by tools/c-to-rom/draft.mts; the description is the knowledge entry's (likely).
 */
#include "soe.h"
#include "soe_ram.h"

void joypad_acknowledge_or_clear_buttons_bind(soe_regs r);   /* $80:8597 */
void alloc_anim_alchemy_slot_bind(soe_regs r);   /* $91:9759 */
void alchemy_effect_slot_set_timer_bind(soe_regs r);   /* $91:973E */

SOE_ENTRY_DB(alchemy_cast_formula_flash_target_loop, 0x91CE38, 0x8C88CC)

SOE_BIND(alchemy_cast_formula_flash_target_loop, 0x8E8A3C, RTS)
{
    uint16_t saved_y;

    SOE_AT(0x8A3C);
    joypad_acknowledge_or_clear_buttons_bind(soe_pass(r));
    r->a = 0x000Cu;
    soe_nz16(r, r->a);
    soe_call_rtl(0x91CE38u, r);   /* alchemy_formula_calc_available_casts */
    soe_nz16(r, r->a);
    soe_carry(r, true);
    if (r->a != 0) {
        SOE_AT(0x8A4E);
        alloc_anim_alchemy_slot_bind(soe_pass(r));
        if (r->y == 0) {
            SOE_AT(0x8A70);
            r->a = 4u;
            soe_nz16(r, r->a);
            soe_carry(r, true);
            return;
        }
        SOE_AT(0x8A57);
        soe_carry(r, false);
        r->a = soe_adc16(r, r->y, 0x002Eu);
        ABS16(r, TARGET_SELECTION_ACTOR_LIST_PTR_ADDR) = r->a;
        ABS16(r, TARGET_REQUEST_MASK_ADDR) = 8u;
        saved_y = r->y;
        SOE_PUSH(0x8A65, saved_y);
        r->a = 8u;
        r->y = ABS16(r, RING_MENU_CALLER_ACTOR_ADDR);
        soe_nz16(r, r->y);
        soe_call_rtl(0x8C88CCu, r);   /* combat_target_selection_cursor_loop */
        r->y = saved_y;
        if (!(r->p & SOE_C)) {
            SOE_AT(0x8A75);
            r->a = ABS16(r, RING_MENU_CALLER_ACTOR_ADDR);
            DP16(r, 0x4Cu) = r->a;
            r->x = 0x000Cu;
            soe_nz16(r, r->x);
            soe_call_rtl(0x91CCD8u, r);   /* calc_spell_power_and_cast */
            r->x = DP16(r, 0x4Cu);
            soe_nz16(r, r->x);
            soe_call_rtl(0x91CEE9u, r);   /* entity_clear_field78_and_flag_414e */
            r->x = 0u;
            soe_nz16(r, r->x);
            alchemy_effect_slot_set_timer_bind(soe_pass(r));
            soe_call_rtl(0x8EAD67u, r);   /* ring_close */
            return;
        }
        SOE_AT(0x8A70);
        r->a = 4u;
        soe_nz16(r, r->a);
        soe_carry(r, true);
        return;
    }
    SOE_AT(0x8A4C);
    soe_carry(r, false);
}
