/*
 * $8C:AB10 window_system_reset_and_buffers_clear, RTL, 16-bit A, 16-bit X and Y.
 * Window system buffer reset and base palette initializer.
 *
 * Master reset routine for the game window and dialogue system, clearing active window descriptor slots, restoring
 * default window bounds, and resetting UI CGRAM palettes.
 *
 * Drafted from the asm by tools/c-to-rom/draft.mts; the description is the knowledge entry's (confirmed).
 */
#include "soe.h"
#include "soe_ram.h"

#define MDMAEN      0x420Bu
#define VMADDL      0x2116u
#define VMAIN       0x2115u

void cgram_palette_dma_enqueue_or_immediate_bind(soe_regs r);   /* $80:85FA */

SOE_ENTRY_DB(window_system_reset_and_buffers_clear, 0x8085FA, 0x8CAC16, 0x8CAFEB, 0x8CAFD0)

SOE_BIND(window_system_reset_and_buffers_clear, 0x8CAB10, RTL)
{
    SOE_AT(0xAB10);
    ABS16(r, ACTIVE_PLAYER_CHAR_INDEX_ADDR) = 0u;
    ABS16(r, DIALOGUE_LINE_IDX_ADDR) = 0u;
    ABS16(r, CHOICE_PROMPT_STATE_ADDR) = 0u;
    ABS16(r, WINDOW_DESCRIPTOR_0_ADDR + 0x18u) = 0xA000u;
    ABS16(r, WINDOW_DESCRIPTOR_1_ADDR + 0x18u) = 0xA500u;
    ABS16(r, WINDOW_DESCRIPTOR_2_ADDR + 0x18u) = 0xAA00u;
    ABS16(r, WINDOW_DESCRIPTOR_3_ADDR + 0x18u) = 0xAF00u;
    ABS16(r, WINDOW_DESCRIPTOR_4_ADDR + 0x18u) = 0xB400u;
    ABS16(r, WINDOW_DESCRIPTOR_5_ADDR + 0x18u) = 0xB900u;
    ABS16(r, WINDOW_DESCRIPTOR_6_ADDR + 0x18u) = 0xBE00u;
    ABS16(r, WINDOW_DESCRIPTOR_7_ADDR + 0x18u) = 0xC300u;
    ABS16(r, WINDOW_DESCRIPTOR_0_ADDR + 0x1Au) = 0x0C00u;
    ABS16(r, WINDOW_DESCRIPTOR_1_ADDR + 0x1Au) = 0x0E80u;
    ABS16(r, WINDOW_DESCRIPTOR_2_ADDR + 0x1Au) = 0x1100u;
    ABS16(r, WINDOW_DESCRIPTOR_3_ADDR + 0x1Au) = 0x1380u;
    ABS16(r, WINDOW_DESCRIPTOR_4_ADDR + 0x1Au) = 0x1600u;
    ABS16(r, WINDOW_DESCRIPTOR_5_ADDR + 0x1Au) = 0x1880u;
    ABS16(r, WINDOW_DESCRIPTOR_6_ADDR + 0x1Au) = 0x1B00u;
    ABS16(r, WINDOW_DESCRIPTOR_7_ADDR + 0x1Au) = 0x1D80u;
    ABS16(r, WINDOW_DESCRIPTOR_0_ADDR + 0x2Au) = 0u;
    ABS16(r, WINDOW_DESCRIPTOR_1_ADDR + 0x2Au) = 0u;
    ABS16(r, WINDOW_DESCRIPTOR_2_ADDR + 0x2Au) = 0u;
    ABS16(r, WINDOW_DESCRIPTOR_3_ADDR + 0x2Au) = 0u;
    ABS16(r, WINDOW_DESCRIPTOR_4_ADDR + 0x2Au) = 0u;
    ABS16(r, WINDOW_DESCRIPTOR_5_ADDR + 0x2Au) = 0u;
    ABS16(r, WINDOW_DESCRIPTOR_6_ADDR + 0x2Au) = 0u;
    ABS16(r, WINDOW_DESCRIPTOR_7_ADDR + 0x2Au) = 0u;
    soe_db_write16(r, VMADDL, 0x1FF8u);
    soe_db_write8(r, VMAIN, 0x80u);
    soe_db_write8(r, 0x4311u, 0x18u);
    soe_db_write8(r, 0x4310u, 9u);
    soe_db_write16(r, 0x4315u, 0x0010u);
    soe_db_write16(r, 0x4312u, 0xAC12u);
    soe_db_write8(r, 0x4314u, 0x8Cu);
    soe_db_write8(r, MDMAEN, 2u);
    soe_set_a8(r, 2u);
    soe_db_write16(r, VMADDL, 0x1FF0u);
    soe_db_write8(r, VMAIN, 0x80u);
    soe_db_write8(r, 0x4311u, 0x18u);
    soe_db_write8(r, 0x4310u, 9u);
    soe_db_write16(r, 0x4315u, 0x0010u);
    soe_db_write16(r, 0x4312u, 0xAC14u);
    soe_db_write8(r, 0x4314u, 0x8Cu);
    soe_db_write8(r, MDMAEN, 2u);
    soe_set_a8(r, 2u);
    DP16(r, 0x26u) = 0x1EA4u;
    DP16(r, 0x28u) = 0x00C4u;
    DP16(r, 0x2Eu) = 0u;
    r->a = 0u;
    r->x = 8u;
    soe_nz16(r, r->x);
    cgram_palette_dma_enqueue_or_immediate_bind(soe_pass(r));
    soe_call_rtl(0x8CAC16u, r);   /* dialogue_window_border_and_cursor_vram_init */
    soe_call_rtl(0x8CAFEBu, r);   /* dialogue_window_arrow_cursor_draw */
    soe_call_rtl(0x8CAFD0u, r);   /* dialogue_window_vram_blit_fullscreen */
}
