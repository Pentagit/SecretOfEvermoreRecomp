/*
 * $8E:8CA7 item_use_on_target, RTS, 16-bit A, 16-bit X and Y.
 * Use a consumable — pick a target, count one down, start its effect.
 *
 * What using Petals, Nectar, Honey, a Dog Biscuit, Wings, Essence or Pixie Dust does (consumables 0-6, X = 2·id): the
 * target cursor with the flags of `$C4:5A84`, then the count at `$2315 + id` goes down by one, and an alchemy effect
 * slot starts the block `$C4:5A92` names (2·k into `$91:80A6`) with the power of `$C4:5AA0` at its `+$2A`. Call Bead (7)
 * and the Pouch (8) have handlers of their own.
 *
 * Drafted from the asm by tools/c-to-rom/draft.mts; the description is the knowledge entry's (confirmed).
 */
#include "soe.h"
#include "soe_ram.h"

void joypad_acknowledge_or_clear_buttons_bind(soe_regs r);   /* $80:8597 */
void alloc_anim_alchemy_slot_bind(soe_regs r);   /* $91:9759 */
void alchemy_effect_slot_set_timer_bind(soe_regs r);   /* $91:973E */

SOE_ENTRY_DB(item_use_on_target, 0x8C88CC)

SOE_BIND(item_use_on_target, 0x8E8CA7, RTS)
{
    uint16_t saved_x;
    uint16_t saved_y;

    SOE_AT(0x8CA7);
    saved_x = r->x;
    joypad_acknowledge_or_clear_buttons_bind(soe_pass(r));
    alloc_anim_alchemy_slot_bind(soe_pass(r));
    if (r->y == 0) {
        SOE_AT(0x8CD2);
        r->a = 4u;
        r->x = saved_x;
        soe_nz16(r, r->a);
        soe_carry(r, true);
        return;
    }
    SOE_AT(0x8CB5);
    soe_carry(r, false);
    r->a = soe_adc16(r, r->y, 0x002Eu);
    ABS16(r, TARGET_SELECTION_ACTOR_LIST_PTR_ADDR) = r->a;
    r->x = saved_x;
    SOE_LOAD(0x8CBF, r->x);
    r->a = ROM16(0xC45A84u + r->x);
    ABS16(r, TARGET_REQUEST_MASK_ADDR) = r->a;
    saved_y = r->y;
    SOE_PUSH(0x8CC7, saved_y);
    r->y = ABS16(r, RING_MENU_CALLER_ACTOR_ADDR);
    soe_nz16(r, r->y);
    soe_call_rtl(0x8C88CCu, r);   /* combat_target_selection_cursor_loop */
    r->y = saved_y;
    if (!(r->p & SOE_C)) {
        SOE_AT(0x8CD8);
        r->x = saved_x >> 1;
        SOE_LOAD(0x8CDB, r->x);
        RAM16(ITEM_QTY_PETALS_ADDR + r->x)--;
        r->x = saved_x;
        SOE_LOAD(0x8CE7, r->x);
        RAM16(0x002Au + r->y) = ROM16(0xC45AA0u + r->x);
        RAM16(0x0028u + r->y) = ABS16(r, RING_MENU_CALLER_ACTOR_ADDR);
        r->a = ROM16(0xC45A92u + saved_x);
        r->x = r->a;
        soe_nz16(r, r->x);
        soe_carry(r, (saved_x & 1u) != 0);
        alchemy_effect_slot_set_timer_bind(soe_pass(r));
        soe_call_rtl(0x8EAD67u, r);   /* ring_close */
        return;
    }
    SOE_AT(0x8CD2);
    r->a = 4u;
    r->x = saved_x;
    soe_nz16(r, r->a);
    soe_carry(r, true);
}
