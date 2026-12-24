/*
 * $8E:8654 item_use_action_target_loop, RTS, 16-bit A, 16-bit X and Y.
 * Consumable item target selection and usage handler.
 *
 * Interactive targeting handler when using a consumable item from the ring menu (Petals, Nectar, Biscuit). Launches
 * target cursor loop and applies item effects to the chosen party member.
 *
 * Drafted from the asm by tools/c-to-rom/draft.mts; the description is the knowledge entry's (likely).
 */
#include "soe.h"
#include "soe_ram.h"

void joypad_acknowledge_or_clear_buttons_bind(soe_regs r);   /* $80:8597 */
void alchemy_effect_slot_set_timer_bind(soe_regs r);   /* $91:973E */

SOE_OWN_DB(item_use_action_target_loop, 0x8C88CC)

SOE_BIND(item_use_action_target_loop, 0x8E8654, RTS)
{
    uint16_t saved_y;
    uint16_t saved_y_2;
    uint8_t caller_db;
    uint16_t saved_x;

    SOE_AT(0x8654);
    joypad_acknowledge_or_clear_buttons_bind(soe_pass(r));
    ABS16(r, TARGET_REQUEST_MASK_ADDR) = 0x2010u;
    r->a = 0x2010u;
    soe_nz16(r, r->a);
    soe_call_rtl(0x919777u, r);   /* alloc_proj_alchemy_slot */
    if (r->y == 0) {
        SOE_AT(0x867A);
        r->a = 4u;
        soe_nz16(r, r->a);
        soe_carry(r, true);
        return;
    }
    SOE_AT(0x8667);
    saved_y = r->y;
    SOE_PUSH(0x8667, saved_y);
    soe_carry(r, false);
    r->a = soe_adc16(r, r->y, 0x002Eu);
    ABS16(r, TARGET_SELECTION_ACTOR_LIST_PTR_ADDR) = r->a;
    r->y = ABS16(r, SELECTED_TARGET_ACTOR_ADDR);
    soe_nz16(r, r->y);
    soe_call_rtl(0x8C88CCu, r);   /* combat_target_selection_cursor_loop */
    r->y = saved_y;
    if (r->p & SOE_C) {
        SOE_AT(0x867A);
        r->a = 4u;
        soe_nz16(r, r->a);
        soe_carry(r, true);
        return;
    }
    SOE_AT(0x867F);
    r->a = ABS16(r, RING_MENU_CALLER_ACTOR_ADDR);
    DP16(r, 0x4Cu) = r->a;
    r->x = 6u;
    soe_nz16(r, r->x);
    soe_call_rtl(0x91AD6Fu, r);   /* item_effect_apply_to_party_member */
    saved_y_2 = r->y;
    r->x = 0x004Au;
    soe_nz16(r, r->x);
    alchemy_effect_slot_set_timer_bind(soe_pass(r));
    caller_db = r->db;
    r->db = 0x7Eu;
    r->a = RAM16(0x002Au + r->y);
    DP16(r, 0x0Eu) = r->a;
    DP16(r, 0x10u) = saved_y_2;
    r->x = saved_y_2;
    soe_nz16(r, r->a);
    for (;;) {
        SOE_AT_LOOP(0x86A1, r);
        r->a = RAM16(0x0030u + r->x);
        soe_nz16(r, r->a);
        if (r->a == 0) {
            SOE_AT(0x86D4);
            r->db = caller_db;
            soe_nz8(r, caller_db);
            soe_call_rtl(0x8EAD67u, r);   /* ring_close */
            return;
        }
        SOE_AT(0x86A6);
        soe_call_rtl(0x919777u, r);   /* alloc_proj_alchemy_slot */
        soe_carry(r, true);
        if (r->y == 0) {
            SOE_AT(0x86D4);
            r->db = caller_db;
            soe_nz8(r, caller_db);
            soe_call_rtl(0x8EAD67u, r);   /* ring_close */
            return;
        }
        SOE_AT(0x86AF);
        RAM16(0x002Eu + r->y) = RAM16(0x0030u + r->x);
        RAM16(0x0030u + r->y) = r->d;
        RAM16(0x0028u + r->y) = DP16(r, 0x4Cu);
        RAM16(0x002Au + r->y) = DP16(r, 0x0Eu);
        RAM16(0x0030u + r->x) = r->d;
        saved_x = r->x;
        SOE_PUSH(0x86C7, saved_x);
        r->a = r->d;
        r->x = 0x004Au;
        soe_nz16(r, r->x);
        alchemy_effect_slot_set_timer_bind(soe_pass(r));
        r->x = (uint16_t)(saved_x + 2u);
        soe_nz16(r, r->x);
    }
}
