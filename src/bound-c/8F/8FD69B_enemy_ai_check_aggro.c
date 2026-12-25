/*
 * $8F:D69B enemy_ai_check_aggro, RTS, 16-bit A, 16-bit X and Y.
 * Enemy aggro filter pipeline (stamina check, RNG roll, bounding box proximity).
 *
 * Multi-stage aggro detection pipeline: 1. Stamina Gate: aborts immediately if entity stamina `+0x2E` is below `0x0400`
 * (100%). 2. RNG Roll: requires `rand(0..255) < aggro_chance` (`character +0x15`). 3. Proximity Check (`$8F:D6CE`):
 * tests Boy (`$0F3E`) and Dog (`$0F40`) for HP > 0 and distance within `aggro_range` (`character +0x13`). 4. On match:
 * writes target pointer into `entity +0x24`, faces target (`$80:ADF0`), and sets alert state `+0x78`.
 *
 * Drafted from the asm by tools/c-to-rom/draft.mts; the description is the knowledge entry's (confirmed).
 */
#include "soe.h"
#include "soe_ram.h"

void random_number_generator_bind(soe_regs r);   /* $80:859B */

SOE_ENTRY_DB(enemy_ai_check_aggro, 0x8FD6CE, 0x90828E)

SOE_BIND(enemy_ai_check_aggro, 0x8FD69B, RTS)
{
    uint16_t pulled;

    SOE_AT(0xD69B);
    r->a = ABSI16(r, 0x002Eu, r->y);
    soe_cmp16(r, r->a, 0x0400u);
    if ((int16_t)(r->a - 0x0400u) < 0) {
        SOE_AT(0xD6C9);
        pulled = soe_pull16(0x8FD6C9u);
        r->a = pulled;
        soe_nz16(r, r->a);
        soe_call_rtl(0x90828Eu, r);   /* entity_start_default_action_anim */
        return;
    }
    SOE_AT(0xD6A3);
    r->x = ABSI16(r, 0x0060u, r->y);
    soe_nz16(r, r->x);
    random_number_generator_bind(soe_pass(r));
    r->a &= 0x00FFu;
    soe_cmp16(r, r->a, LONG16(0x8E0015u + r->x));
    if ((int16_t)(r->a - LONG16(0x8E0015u + r->x)) >= 0) {
        SOE_AT(0xD6C9);
        pulled = soe_pull16(0x8FD6C9u);
        r->a = pulled;
        soe_nz16(r, r->a);
        soe_call_rtl(0x90828Eu, r);   /* entity_start_default_action_anim */
        return;
    }
    SOE_AT(0xD6B3);
    r->a = LONG16(0x8E0013u + r->x);
    DP16(r, 0x06u) = r->a;
    r->x = ABS16(r, ENTITY_PTR_BOY_ADDR);
    soe_nz16(r, r->x);
    if (r->x != 0) {
        SOE_AT(0xD6BE);
        soe_call_rts(0x8FD6CEu, r);   /* enemy_ai_check_player_within_box */
    }
    SOE_AT(0xD6C1);
    r->x = ABS16(r, ENTITY_PTR_DOG_ADDR);
    soe_nz16(r, r->x);
    if (r->x == 0) {
        SOE_AT(0xD6C9);
        pulled = soe_pull16(0x8FD6C9u);
        r->a = pulled;
        soe_nz16(r, r->a);
        soe_call_rtl(0x90828Eu, r);   /* entity_start_default_action_anim */
        return;
    }
    SOE_AT(0xD6C6);
    soe_call_rts(0x8FD6CEu, r);   /* enemy_ai_check_player_within_box */
    SOE_AT(0xD6C9);
    pulled = soe_pull16(0x8FD6C9u);
    r->a = pulled;
    soe_nz16(r, r->a);
    soe_call_rtl(0x90828Eu, r);   /* entity_start_default_action_anim */
}
