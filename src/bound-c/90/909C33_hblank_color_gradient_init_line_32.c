/*
 * $90:9C33 hblank_color_gradient_init_line_32, RTS, 16-bit A, 16-bit X and Y.
 * Configure HDMA color gradient scanline parameters starting from line 32.
 *
 * Configures HDMA color gradient scanline parameters starting from line 32 (`$0FAC = $0020`), then branches to setup
 * handler at `$90:9C05`.
 *
 * Drafted from the asm by tools/c-to-rom/draft.mts; the description is the knowledge entry's (confirmed).
 */
#include "soe.h"
#include "soe_ram.h"

SOE_ENTRY_DB(hblank_color_gradient_init_line_32, 0x909C9E, 0x808552)

SOE_BIND(hblank_color_gradient_init_line_32, 0x909C33, RTS)
{
    SOE_AT(0x9C33);
    ABS16(r, ROOM_PALETTE_GROUP_ID_ADDR) = 0x0020u;
    SOE_AT(0x9C05);
    ABS16(r, HDMA_DOUBLE_BUFFER_ALIGN_PAD_ADDR) = 0u;
    ABS16(r, HDMA_ACTIVE_BANK_PTR_ADDR) = 0x151Au;
    r->a = 0x151Au;
    soe_nz16(r, r->a);
    soe_call_rts(0x909C9Eu, r);   /* room_lighting_ambient_tint_and_sine_pulsation_tick */
    ABS16(r, HDMA_ACTIVE_BANK_PTR_ADDR) = 0x153Eu;
    r->a = 0x153Eu;
    soe_nz16(r, r->a);
    soe_call_rts(0x909C9Eu, r);   /* room_lighting_ambient_tint_and_sine_pulsation_tick */
    ABS16(r, HDMA_BUFFER_A_ADDR) = 0x7001u;
    r->a = 0x0090u;
    r->x = 0x9C3Bu;
    r->y = 0x7001u;
    soe_nz16(r, r->x);
    soe_call_rtl(0x808552u, r);   /* snes_set_timer_irq_scanline_and_vector */
    r->p &= (uint8_t)~SOE_I;
}
