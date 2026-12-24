/*
 * $8E:917A ring_option_targeting, RTS, 16-bit A, 16-bit X and Y.
 * Options ring: Targeting.
 *
 * What pressing the options ring's Targeting item does. Runs the target cursor $8C:88CC and keeps the chosen entity in
 * $144F (its +$60 in $1451).
 *
 * Drafted from the asm by tools/c-to-rom/draft.mts; the description is the knowledge entry's (confirmed).
 */
#include "soe.h"
#include "soe_ram.h"

void joypad_acknowledge_or_clear_buttons_bind(soe_regs r);   /* $80:8597 */

SOE_ENTRY_DB(ring_option_targeting, 0x8C88CC)

SOE_BIND(ring_option_targeting, 0x8E917A, RTS)
{
    uint16_t saved_y;

    SOE_AT(0x917A);
    joypad_acknowledge_or_clear_buttons_bind(soe_pass(r));
    ABS16(r, TARGET_REQUEST_MASK_ADDR) = 0x0012u;
    ABS16(r, TARGET_SELECTION_ACTOR_LIST_PTR_ADDR) = 0x3916u;
    saved_y = r->y;
    r->a = 0x3916u;
    r->y = ABS16(r, SELECTED_TARGET_ACTOR_ADDR);
    soe_nz16(r, r->y);
    soe_call_rtl(0x8C88CCu, r);   /* combat_target_selection_cursor_loop */
    r->y = saved_y;
    if (!(r->p & SOE_C)) {
        SOE_AT(0x919A);
        r->x = RAM16(TARGET_SELECTION_ACTOR_0_ADDR);
        SOE_LOAD(0x919E, r->x);
        ABS16(r, COMPANION_TARGET_ENTITY_PTR_ADDR) = r->x;
        r->a = RAM16(0x0060u + r->x);
        ABS16(r, ALCHEMY_TARGET_MONSTER_TYPE_ADDR) = r->a;
        soe_nz16(r, r->a);
        soe_call_rtl(0x8EAD67u, r);   /* ring_close */
        return;
    }
    SOE_AT(0x9195);
    r->a = 4u;
    soe_nz16(r, r->a);
    soe_carry(r, true);
}
