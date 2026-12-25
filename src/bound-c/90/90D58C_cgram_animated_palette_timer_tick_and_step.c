/*
 * $90:D58C cgram_animated_palette_timer_tick_and_step (knowledge/routines/cgram_animated_palette_timer_tick_and_step.md), RTS.
 *
 * Ticks one palette-color cycle in slot X and rotates its colors in CGRAM:
 * - Decrements 8-bit timer at $13F2,X. If non-zero, returns immediately.
 * - At zero: reloads timer with |rate| ($13D2,X, signed 8-bit).
 * - Rotates color span partition between $1392,X and $13B2,X.
 * - Enqueues up to two palette transfers from CGRAM mirror $7E:6187 via $80:85FA.
 */

#include "soe.h"
#include "soe_ram.h"

void cgram_palette_dma_enqueue_or_immediate_bind(soe_regs r);

SOE_ENTRY_DB(cgram_animated_palette_timer_tick_and_step, 0x8085FA)

/* The body is a draft (tools/c-to-rom/draft.mts --replace): the hand-written one was off where the recordings do not go
 * (the recomp's bind check: registers, flags or clocks). */
SOE_BIND(cgram_animated_palette_timer_tick_and_step, 0x90D58C, RTS)
{
    uint16_t before;
    uint16_t saved_x;
    uint16_t before_2;
    uint16_t saved_x_2;
    bool kept;
    bool kept_2;

    SOE_AT(0xD58C);
    ABSI8(r, PALETTE_ANIM_FRAME_TIMER_ADDR, r->x)--;
    soe_nz8(r, ABSI8(r, PALETTE_ANIM_FRAME_TIMER_ADDR, r->x));
    if (ABSI8(r, PALETTE_ANIM_FRAME_TIMER_ADDR, r->x) == 0) {
        SOE_AT(0xD596);
        soe_set_a8(r, ABSI8(r, PALETTE_ANIM_RATE_ADDR, r->x));
        if ((int8_t)SOE_A8(r) < 0) {
            SOE_AT(0xD5B1);
            ABSI8(r, PALETTE_ANIM_FRAME_TIMER_ADDR, r->x) = (uint8_t)((SOE_A8(r) - 1u) ^ 0xFFu);
            ABSI8(r, PALETTE_ANIM_INTERP_B_ADDR, r->x)++;
            ABSI8(r, PALETTE_ANIM_INTERP_A_ADDR, r->x)--;
            if (ABSI8(r, PALETTE_ANIM_INTERP_A_ADDR, r->x) == 0) {
                SOE_AT(0xD5BF);
                ABSI8(r, PALETTE_ANIM_INTERP_A_ADDR, r->x) = ABSI8(r, PALETTE_ANIM_INTERP_B_ADDR, r->x);
                ABSI8(r, PALETTE_ANIM_INTERP_B_ADDR, r->x) = 0u;
            }
        } else {
            SOE_AT(0xD59B);
            ABSI8(r, PALETTE_ANIM_FRAME_TIMER_ADDR, r->x) = SOE_A8(r);
            ABSI8(r, PALETTE_ANIM_INTERP_A_ADDR, r->x)++;
            ABSI8(r, PALETTE_ANIM_INTERP_B_ADDR, r->x)--;
            if (ABSI8(r, PALETTE_ANIM_INTERP_B_ADDR, r->x) == 0) {
                SOE_AT(0xD5A6);
                ABSI8(r, PALETTE_ANIM_INTERP_B_ADDR, r->x) = ABSI8(r, PALETTE_ANIM_INTERP_A_ADDR, r->x);
                ABSI8(r, PALETTE_ANIM_INTERP_A_ADDR, r->x) = 0u;
            }
        }
        SOE_AT(0xD5C8);
        DP16(r, 0x28u) = 0x007Eu;
        r->a = ABSI16(r, PALETTE_ANIM_COLOR_INDEX_ADDR, r->x) & 0x00FFu;
        DP16(r, 0x2Eu) = r->a;
        r->a = (r->a + ABSI16(r, PALETTE_ANIM_INTERP_B_ADDR, r->x)) & 0x00FFu;
        before = r->a;
        soe_carry(r, (before & 0x8000u) != 0);
        r->a = soe_adc16(r, (uint16_t)(before << 1), 0x6187u);
        DP16(r, 0x26u) = r->a;
        r->a = ABSI16(r, PALETTE_ANIM_INTERP_A_ADDR, r->x) & 0x00FFu;
        if (r->a != 0) {
            SOE_AT(0xD5EC);
            saved_x = r->x;
            SOE_PUSH(0xD5EC, saved_x);
            kept = (r->a & 0x8000u) != 0;
            r->a = (uint16_t)(r->a << 1);
            r->x = r->a;
            soe_nz16(r, r->x);
            soe_carry(r, kept);
            cgram_palette_dma_enqueue_or_immediate_bind(soe_pass(r));
            r->x = saved_x;
        }
        SOE_AT(0xD5F4);
        r->a = (uint16_t)(ABSI16(r, PALETTE_ANIM_COLOR_INDEX_ADDR, r->x) + ABSI16(r, PALETTE_ANIM_INTERP_A_ADDR, r->x));
        DP16(r, 0x2Eu) = r->a & 0x00FFu;
        r->a = ABSI16(r, PALETTE_ANIM_COLOR_INDEX_ADDR, r->x) & 0x00FFu;
        before_2 = r->a;
        soe_carry(r, (before_2 & 0x8000u) != 0);
        r->a = soe_adc16(r, (uint16_t)(before_2 << 1), 0x6187u);
        DP16(r, 0x26u) = r->a;
        r->a = ABSI16(r, PALETTE_ANIM_INTERP_B_ADDR, r->x) & 0x00FFu;
        soe_nz16(r, r->a);
        if (r->a == 0) {
            SOE_AT(0xD61C);
            return;
        }
        SOE_AT(0xD614);
        saved_x_2 = r->x;
        SOE_PUSH(0xD614, saved_x_2);
        kept_2 = (r->a & 0x8000u) != 0;
        r->a = (uint16_t)(r->a << 1);
        r->x = r->a;
        soe_nz16(r, r->x);
        soe_carry(r, kept_2);
        cgram_palette_dma_enqueue_or_immediate_bind(soe_pass(r));
        r->x = saved_x_2;
        soe_nz16(r, r->x);
        SOE_AT(0xD61C);
        return;
    }
    SOE_AT(0xD593);
}
