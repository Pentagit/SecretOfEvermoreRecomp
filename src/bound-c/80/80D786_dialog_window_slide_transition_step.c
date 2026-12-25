/*
 * $80:D786 dialog_window_slide_transition_step, RTS, 16-bit A, 16-bit X and Y.
 * Dialogue window opening/closing transition animator.
 *
 * Ticks the opening or closing slide transition animation for dialogue windows. Evaluates window state `$0E70` and
 * active flag `$0B1D`: when opening, increments transition step counter `$0E7A` up to a maximum of 28 frames (`$1C`);
 * when closing, decrements `$0E7A` to zero. Calls `hide_window_frame_sprites` (`$80:D763`) to adjust border sprite
 * positions each step.
 *
 * Drafted from the asm by tools/c-to-rom/draft.mts; the description is the knowledge entry's (confirmed).
 */
#include "soe.h"
#include "soe_ram.h"

void hide_window_frame_sprites_bind(soe_regs r);   /* $80:D763 */

SOE_ENTRY_DB(dialog_window_slide_transition_step, 0x80D7B0)

SOE_BIND(dialog_window_slide_transition_step, 0x80D786, RTS)
{
    SOE_AT(0xD786);
    r->a = ABS16(r, MODE7_FLIGHT_STATE_ADDR);
    soe_cmp16(r, r->a, 0x000Au);
    if ((int16_t)(r->a - 0x000Au) < 0) {
        SOE_AT(0xD78E);
        if (ABS16(r, MODE7_FLIGHT_HUD_VISIBLE_ADDR) != 0) {
            SOE_AT(0xD793);
            r->a = ABS16(r, WINDOW_SLIDE_TRANSITION_STEP_ADDR);
            soe_cmp16(r, r->a, 0x001Cu);
            if ((int16_t)(r->a - 0x001Cu) >= 0) {
                SOE_AT(0xD7B0);
                soe_call_rts(0x80D7B0u, r);   /* mode7_sky_color_gradient_and_fade_cgram_dma */
                return;
            }
            SOE_AT(0xD79B);
            ABS16(r, WINDOW_SLIDE_TRANSITION_STEP_ADDR)++;
            soe_nz16(r, ABS16(r, WINDOW_SLIDE_TRANSITION_STEP_ADDR));
            hide_window_frame_sprites_bind(soe_pass(r));
            return;
        }
    }
    SOE_AT(0xD7A2);
    r->a = (uint16_t)(ABS16(r, WINDOW_SLIDE_TRANSITION_STEP_ADDR) - 1u);
    soe_nz16(r, r->a);
    if ((int16_t)r->a >= 0) {
        SOE_AT(0xD7A9);
        ABS16(r, WINDOW_SLIDE_TRANSITION_STEP_ADDR) = r->a;
        hide_window_frame_sprites_bind(soe_pass(r));
        return;
    }
    SOE_AT(0xD7A8);
    r->a = r->d;
    soe_nz16(r, r->a);
    SOE_AT(0xD7A9);
    ABS16(r, WINDOW_SLIDE_TRANSITION_STEP_ADDR) = r->a;
    hide_window_frame_sprites_bind(soe_pass(r));
}
