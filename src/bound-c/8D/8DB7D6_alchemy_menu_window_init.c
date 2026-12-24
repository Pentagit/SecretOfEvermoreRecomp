/*
 * $8D:B7D6 alchemy_menu_window_init, RTL, 16-bit A, 16-bit X and Y.
 * Alchemy menu window and palette initialization.
 *
 * Initializes the window coordinates and CGRAM palette buffer (`$C4:1EE4`) for the opcode `0x63` alchemy spell selection
 * menu.
 *
 * Drafted from the asm by tools/c-to-rom/draft.mts; the description is the knowledge entry's (likely).
 */
#include "soe.h"
#include "soe_ram.h"

void cgram_palette_dma_enqueue_or_immediate_bind(soe_regs r);   /* $80:85FA */
void sprite_tile_vram_dma_enqueue_bind(soe_regs r);   /* $90:CFB8 */

SOE_ENTRY_DB(alchemy_menu_window_init, 0x8085FA, 0x8CAFEB, 0x8CB647, 0x8CAFD0, 0x8CAC8A, 0x8C9E03)

SOE_BIND(alchemy_menu_window_init, 0x8DB7D6, RTL)
{
    SOE_AT(0xB7D6);
    DP16(r, 0x26u) = 0x1EE4u;
    DP16(r, 0x28u) = 0x00C4u;
    DP16(r, 0x2Eu) = 0u;
    r->a = 0u;
    r->x = 8u;
    soe_nz16(r, r->x);
    cgram_palette_dma_enqueue_or_immediate_bind(soe_pass(r));
    r->a = 0xAA6Bu;
    r->x = 0u;
    soe_nz16(r, r->x);
    sprite_tile_vram_dma_enqueue_bind(soe_pass(r));
    ABS16(r, WINDOW_DESCRIPTOR_0_ADDR + 0x0Au) = 0u;
    ABS16(r, WINDOW_DESCRIPTOR_0_ADDR + 0x0Cu) = 7u;
    ABS16(r, WINDOW_DESCRIPTOR_0_ADDR + 4u) = 4u;
    ABS16(r, WINDOW_DESCRIPTOR_0_ADDR + 6u) = 1u;
    ABS16(r, WINDOW_DESCRIPTOR_0_ADDR + 8u) = 1u;
    ABS16(r, WINDOW_DESCRIPTOR_1_ADDR + 0x0Au) = 0u;
    ABS16(r, WINDOW_DESCRIPTOR_1_ADDR + 0x0Cu) = 0u;
    ABS16(r, WINDOW_DESCRIPTOR_1_ADDR + 4u) = 4u;
    ABS16(r, WINDOW_DESCRIPTOR_1_ADDR + 6u) = 1u;
    ABS16(r, WINDOW_DESCRIPTOR_1_ADDR + 8u) = 1u;
    ABS16(r, WINDOW_DESCRIPTOR_2_ADDR + 0x0Au) = 0u;
    ABS16(r, WINDOW_DESCRIPTOR_2_ADDR + 0x0Cu) = 2u;
    ABS16(r, WINDOW_DESCRIPTOR_2_ADDR + 4u) = 4u;
    ABS16(r, WINDOW_DESCRIPTOR_2_ADDR + 6u) = 1u;
    ABS16(r, WINDOW_DESCRIPTOR_2_ADDR + 8u) = 1u;
    ABS16(r, WINDOW_DESCRIPTOR_1_ADDR + 0x18u) = 0xA540u;
    ABS16(r, WINDOW_DESCRIPTOR_2_ADDR + 0x18u) = 0xBBC0u;
    ABS16(r, WINDOW_DESCRIPTOR_1_ADDR + 0x1Au) = 0x0EA0u;
    ABS16(r, WINDOW_DESCRIPTOR_2_ADDR + 0x1Au) = 0x19E0u;
    r->a = 0x19E0u;
    soe_nz16(r, r->a);
    soe_call_rtl(0x8CAFEBu, r);   /* dialogue_window_arrow_cursor_draw */
    DP16(r, 0x02u) = 1u;
    DP16(r, 0x04u) = 4u;
    DP16(r, 0x06u) = 0x0018u;
    DP16(r, 0x08u) = 0x0013u;
    r->a = 0x0013u;
    soe_nz16(r, r->a);
    soe_call_rtl(0x8CB647u, r);   /* window_box_frame_render */
    DP16(r, 0x02u) = 1u;
    DP16(r, 0x04u) = 0x0017u;
    DP16(r, 0x06u) = 0x001Eu;
    DP16(r, 0x08u) = 4u;
    r->a = 4u;
    soe_nz16(r, r->a);
    soe_call_rtl(0x8CB647u, r);   /* window_box_frame_render */
    DP16(r, 0x02u) = 0x0019u;
    DP16(r, 0x04u) = 4u;
    DP16(r, 0x06u) = 6u;
    DP16(r, 0x08u) = 0x0013u;
    r->a = 0x0013u;
    soe_nz16(r, r->a);
    soe_call_rtl(0x8CB647u, r);   /* window_box_frame_render */
    soe_call_rtl(0x8CAFD0u, r);   /* dialogue_window_vram_blit_fullscreen */
    ABS16(r, WINDOW_DESCRIPTOR_0_ADDR + 0x16u) = 3u;
    ABS16(r, WINDOW_DESCRIPTOR_0_ADDR + 0x14u) = 1u;
    ABS16(r, WINDOW_DESCRIPTOR_0_ADDR + 0x1Cu) = 0x000Eu;
    ABS16(r, WINDOW_DESCRIPTOR_0_ADDR + 0x1Eu) = 3u;
    ABS16(r, WINDOW_DESCRIPTOR_0_ADDR + 0x20u) = 0x0018u;
    ABS16(r, WINDOW_DESCRIPTOR_0_ADDR + 0x24u) = 0u;
    ABS16(r, WINDOW_DESCRIPTOR_0_ADDR + 0x28u) = 0u;
    ABS16(r, WINDOW_DESCRIPTOR_0_ADDR + 0x26u) = 0x1924u;
    ABS16(r, WINDOW_DESCRIPTOR_0_ADDR + 0x2Au) = 1u;
    r->a = 1u;
    r->y = 0x034Du;
    soe_nz16(r, r->y);
    soe_call_rtl(0x8CAC8Au, r);   /* window_open_setup */
    ABS16(r, WINDOW_DESCRIPTOR_1_ADDR + 0x16u) = 3u;
    ABS16(r, WINDOW_DESCRIPTOR_1_ADDR + 0x14u) = 5u;
    ABS16(r, WINDOW_DESCRIPTOR_1_ADDR + 0x1Cu) = 0x0014u;
    ABS16(r, WINDOW_DESCRIPTOR_1_ADDR + 0x1Eu) = 0x0011u;
    ABS16(r, WINDOW_DESCRIPTOR_1_ADDR + 0x20u) = 0x0088u;
    ABS16(r, WINDOW_DESCRIPTOR_1_ADDR + 0x24u) = 0u;
    ABS16(r, WINDOW_DESCRIPTOR_1_ADDR + 0x28u) = 0u;
    ABS16(r, WINDOW_DESCRIPTOR_1_ADDR + 0x26u) = 0x1924u;
    ABS16(r, WINDOW_DESCRIPTOR_1_ADDR + 0x2Au) = 1u;
    r->a = 1u;
    r->y = 0x0379u;
    soe_nz16(r, r->y);
    soe_call_rtl(0x8CAC8Au, r);   /* window_open_setup */
    ABS16(r, WINDOW_DESCRIPTOR_2_ADDR + 0x16u) = 2u;
    ABS16(r, WINDOW_DESCRIPTOR_2_ADDR + 0x14u) = 0x0018u;
    ABS16(r, WINDOW_DESCRIPTOR_2_ADDR + 0x1Cu) = 0x001Cu;
    ABS16(r, WINDOW_DESCRIPTOR_2_ADDR + 0x1Eu) = 2u;
    ABS16(r, WINDOW_DESCRIPTOR_2_ADDR + 0x20u) = 0x0010u;
    ABS16(r, WINDOW_DESCRIPTOR_2_ADDR + 0x24u) = 0u;
    ABS16(r, WINDOW_DESCRIPTOR_2_ADDR + 0x28u) = 0u;
    ABS16(r, WINDOW_DESCRIPTOR_2_ADDR + 0x26u) = 0x1924u;
    ABS16(r, WINDOW_DESCRIPTOR_2_ADDR + 0x2Au) = 1u;
    r->a = 1u;
    r->y = 0x03A5u;
    soe_nz16(r, r->y);
    soe_call_rtl(0x8CAC8Au, r);   /* window_open_setup */
    DP16(r, 0x22u) = 0xB981u;
    DP16(r, 0x24u) = 0x008Du;
    r->a = 0x008Du;
    r->y = 0x034Du;
    soe_nz16(r, r->a);
    soe_call_rtl(0x8C9E03u, r);   /* dialogue_format_and_append_line */
}
