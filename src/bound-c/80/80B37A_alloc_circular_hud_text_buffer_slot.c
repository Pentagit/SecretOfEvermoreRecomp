/*
 * $80:B37A alloc_circular_hud_text_buffer_slot, RTL, 16-bit A, 16-bit X and Y.
 * Circular HUD/damage popup text buffer slot allocator.
 *
 * Allocates a 64-byte text formatting slot from the circular HUD / combat popup buffer at `$7E:3074..$7E:3274` (8
 * slots). Stores current buffer pointer in direct page `$22..$23`, advances allocation pointer `$0B57` by 64 bytes, and
 * wraps around at ceiling `$3274`.
 *
 * Drafted from the asm by tools/c-to-rom/draft.mts; the description is the knowledge entry's (confirmed).
 */
#include "soe.h"
#include "soe_ram.h"

SOE_BIND(alloc_circular_hud_text_buffer_slot, 0x80B37A, RTL)
{
    SOE_AT(0xB37A);
    DP16(r, 0x23u) = 0x7E00u;
    r->a = ABS16(r, HUD_POPUP_QUEUE_HEAD_PTR_ADDR);
    DP16(r, 0x22u) = r->a;
    soe_carry(r, false);
    r->a = soe_adc16(r, r->a, 0x0040u);
    soe_cmp16(r, r->a, 0x3274u);
    if ((int16_t)(r->a - 0x3274u) < 0) {
        SOE_AT(0xB390);
        ABS16(r, HUD_POPUP_QUEUE_HEAD_PTR_ADDR) = r->a;
        return;
    }
    SOE_AT(0xB38D);
    r->a = 0x3074u;
    soe_nz16(r, r->a);
    SOE_AT(0xB390);
    ABS16(r, HUD_POPUP_QUEUE_HEAD_PTR_ADDR) = r->a;
}
