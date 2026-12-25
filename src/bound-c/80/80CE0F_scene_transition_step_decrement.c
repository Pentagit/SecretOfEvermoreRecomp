/*
 * $80:CE0F scene_transition_step_decrement, RTS, 16-bit A, 16-bit X and Y.
 * Decrement scene transition step counter towards zero.
 *
 * Decrements scene transition countdown counter `$14BA` until it reaches 0.
 *
 * Drafted from the asm by tools/c-to-rom/draft.mts; the description is the knowledge entry's (confirmed).
 */
#include "soe.h"
#include "soe_ram.h"

SOE_BIND(scene_transition_step_decrement, 0x80CE0F, RTS)
{
    SOE_AT(0xCE0F);
    r->a = ABS16(r, MODE7_SCENE_TRANSITION_STEP_ADDR);
    soe_nz16(r, r->a);
    if (r->a == 0) {
        SOE_AT(0xCE17);
        return;
    }
    SOE_AT(0xCE14);
    ABS16(r, MODE7_SCENE_TRANSITION_STEP_ADDR)--;
    soe_nz16(r, ABS16(r, MODE7_SCENE_TRANSITION_STEP_ADDR));
    SOE_AT(0xCE17);
}
