/*
 * $8E:871F alchemy_spell_cast_init_type_b, RTS, 16-bit A, 16-bit X and Y.
 * Companion/targeted alchemy spell cast initializer Type B.
 *
 * Initializes and validates a companion or targeted alchemy spell cast (Type B). Acknowledges player joypad input,
 * allocates an Animation Alchemy slot via `$91:9759`, verifies target viability via `$8C:88CC`, sets up projectile
 * sprites via `$91:AD6F`, configures duration via `$91:973E`, and triggers spell execution via `$8E:AD67`.
 *
 * Drafted from the asm by tools/c-to-rom/draft.mts; the description is the knowledge entry's (confirmed).
 */
#include "soe.h"
#include "soe_ram.h"

void joypad_acknowledge_or_clear_buttons_bind(soe_regs r);   /* $80:8597 */
void alloc_anim_alchemy_slot_bind(soe_regs r);   /* $91:9759 */
void alchemy_effect_slot_set_timer_bind(soe_regs r);   /* $91:973E */

SOE_ENTRY_DB(alchemy_spell_cast_init_type_b, 0x8C88CC)

SOE_BIND(alchemy_spell_cast_init_type_b, 0x8E871F, RTS)
{
    uint16_t saved_x;
    uint16_t saved_y;

    SOE_AT(0x871F);
    joypad_acknowledge_or_clear_buttons_bind(soe_pass(r));
    r->a = ROM16(0xC45EF7u + r->x);
    ABS16(r, TARGET_REQUEST_MASK_ADDR) = r->a;
    saved_x = r->x;
    soe_nz16(r, r->a);
    alloc_anim_alchemy_slot_bind(soe_pass(r));
    if (r->y == 0) {
        SOE_AT(0x8747);
        r->a = 4u;
        r->x = saved_x;
        soe_nz16(r, r->a);
        soe_carry(r, true);
        return;
    }
    SOE_AT(0x8734);
    saved_y = r->y;
    SOE_PUSH(0x8734, saved_y);
    soe_carry(r, false);
    r->a = soe_adc16(r, r->y, 0x002Eu);
    ABS16(r, TARGET_SELECTION_ACTOR_LIST_PTR_ADDR) = r->a;
    r->y = ABS16(r, SELECTED_TARGET_ACTOR_ADDR);
    soe_nz16(r, r->y);
    soe_call_rtl(0x8C88CCu, r);   /* combat_target_selection_cursor_loop */
    r->y = saved_y;
    if (!(r->p & SOE_C)) {
        SOE_AT(0x874D);
        DP16(r, 0x4Cu) = ABS16(r, RING_MENU_CALLER_ACTOR_ADDR);
        r->a = saved_x;
        r->x = saved_x;
        soe_nz16(r, r->x);
        soe_call_rtl(0x91AD6Fu, r);   /* item_effect_apply_to_party_member */
        r->a = ROM16(0xC45F57u + saved_x);
        r->x = r->a;
        soe_nz16(r, r->x);
        alchemy_effect_slot_set_timer_bind(soe_pass(r));
        soe_call_rtl(0x8EAD67u, r);   /* ring_close */
        return;
    }
    SOE_AT(0x8747);
    r->a = 4u;
    r->x = saved_x;
    soe_nz16(r, r->a);
    soe_carry(r, true);
}
