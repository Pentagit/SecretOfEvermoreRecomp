/*
 * $8C:BC42 pause_menu_window_init, RTL, 16-bit A, 16-bit X and Y.
 * Pause menu window and layout buffer initializer.
 *
 * Initializes the pause screen graphical environment, uploading UI palettes to CGRAM, establishing the main menu window
 * frame, and preparing text buffers before transferring control to $8C:BE28.
 *
 * Drafted from the asm by tools/c-to-rom/draft.mts; the description is the knowledge entry's (likely).
 */
#include "soe.h"
#include "soe_ram.h"

void cgram_palette_dma_enqueue_or_immediate_bind(soe_regs r);   /* $80:85FA */

SOE_ENTRY_DB(pause_menu_window_init, 0x8085FA, 0x8CB647, 0x8CAFD0, 0x8CAC8A, 0x8C9E03, 0x8CA3AF)

SOE_BIND(pause_menu_window_init, 0x8CBC42, RTL)
{
    uint16_t saved_x;

    SOE_AT(0xBC42);
    ABS16(r, WINDOW_DESCRIPTOR_1_ADDR + 0x18u) = 0xA3C0u;
    ABS16(r, WINDOW_DESCRIPTOR_1_ADDR + 0x1Au) = 0x0DE0u;
    DP16(r, 0x26u) = 0x1EA4u;
    DP16(r, 0x28u) = 0x00C4u;
    DP16(r, 0x2Eu) = 0u;
    r->a = 0u;
    r->x = 8u;
    soe_nz16(r, r->x);
    cgram_palette_dma_enqueue_or_immediate_bind(soe_pass(r));
    ABS16(r, WINDOW_DESCRIPTOR_7_ADDR + 0x0Au) = 0u;
    ABS16(r, WINDOW_DESCRIPTOR_7_ADDR + 0x0Cu) = 7u;
    ABS16(r, WINDOW_DESCRIPTOR_7_ADDR + 4u) = 4u;
    ABS16(r, WINDOW_DESCRIPTOR_7_ADDR + 6u) = 1u;
    ABS16(r, WINDOW_DESCRIPTOR_7_ADDR + 8u) = 1u;
    ABS16(r, WINDOW_DESCRIPTOR_0_ADDR + 0x0Au) = 0u;
    ABS16(r, WINDOW_DESCRIPTOR_0_ADDR + 0x0Cu) = 3u;
    ABS16(r, WINDOW_DESCRIPTOR_0_ADDR + 4u) = 1u;
    ABS16(r, WINDOW_DESCRIPTOR_0_ADDR + 6u) = 1u;
    ABS16(r, WINDOW_DESCRIPTOR_0_ADDR + 8u) = 0u;
    ABS16(r, WINDOW_DESCRIPTOR_1_ADDR + 0x0Au) = 3u;
    ABS16(r, WINDOW_DESCRIPTOR_1_ADDR + 0x0Cu) = 3u;
    ABS16(r, WINDOW_DESCRIPTOR_1_ADDR + 4u) = 3u;
    ABS16(r, WINDOW_DESCRIPTOR_1_ADDR + 6u) = 1u;
    ABS16(r, WINDOW_DESCRIPTOR_1_ADDR + 8u) = 0u;
    ABS16(r, WINDOW_DESCRIPTOR_7_ADDR + 0x16u) = 2u;
    ABS16(r, WINDOW_DESCRIPTOR_7_ADDR + 0x14u) = 1u;
    ABS16(r, WINDOW_DESCRIPTOR_7_ADDR + 0x1Cu) = 0x000Fu;
    ABS16(r, WINDOW_DESCRIPTOR_7_ADDR + 0x1Eu) = 3u;
    ABS16(r, WINDOW_DESCRIPTOR_7_ADDR + 0x20u) = 0x0018u;
    ABS16(r, WINDOW_DESCRIPTOR_7_ADDR + 0x24u) = 0u;
    ABS16(r, WINDOW_DESCRIPTOR_7_ADDR + 0x28u) = 0u;
    ABS16(r, WINDOW_DESCRIPTOR_7_ADDR + 0x26u) = 0x1924u;
    ABS16(r, WINDOW_DESCRIPTOR_7_ADDR + 0x2Au) = 1u;
    ABS16(r, WINDOW_DESCRIPTOR_0_ADDR + 0x16u) = 2u;
    ABS16(r, WINDOW_DESCRIPTOR_0_ADDR + 0x14u) = 5u;
    ABS16(r, WINDOW_DESCRIPTOR_0_ADDR + 0x1Cu) = 3u;
    ABS16(r, WINDOW_DESCRIPTOR_0_ADDR + 0x1Eu) = 0x0014u;
    ABS16(r, WINDOW_DESCRIPTOR_0_ADDR + 0x20u) = 0x00A0u;
    ABS16(r, WINDOW_DESCRIPTOR_0_ADDR + 0x24u) = 0u;
    ABS16(r, WINDOW_DESCRIPTOR_0_ADDR + 0x28u) = 0u;
    ABS16(r, WINDOW_DESCRIPTOR_0_ADDR + 0x26u) = 0x1924u;
    ABS16(r, WINDOW_DESCRIPTOR_0_ADDR + 0x2Au) = 1u;
    ABS16(r, WINDOW_DESCRIPTOR_1_ADDR + 0x16u) = 7u;
    ABS16(r, WINDOW_DESCRIPTOR_1_ADDR + 0x14u) = 5u;
    ABS16(r, WINDOW_DESCRIPTOR_1_ADDR + 0x1Cu) = 0x0017u;
    ABS16(r, WINDOW_DESCRIPTOR_1_ADDR + 0x1Eu) = 0x0014u;
    ABS16(r, WINDOW_DESCRIPTOR_1_ADDR + 0x20u) = 0x00A0u;
    ABS16(r, WINDOW_DESCRIPTOR_1_ADDR + 0x24u) = 0u;
    ABS16(r, WINDOW_DESCRIPTOR_1_ADDR + 0x28u) = 0u;
    ABS16(r, WINDOW_DESCRIPTOR_1_ADDR + 0x26u) = 0x1924u;
    ABS16(r, WINDOW_DESCRIPTOR_1_ADDR + 0x2Au) = 1u;
    DP16(r, 0x02u) = 1u;
    DP16(r, 0x04u) = 4u;
    DP16(r, 0x06u) = 0x001Eu;
    DP16(r, 0x08u) = 0x0016u;
    r->a = 0x0016u;
    soe_nz16(r, r->a);
    soe_call_rtl(0x8CB647u, r);   /* window_box_frame_render */
    soe_call_rtl(0x8CAFD0u, r);   /* dialogue_window_vram_blit_fullscreen */
    r->y = 0x0499u;
    soe_nz16(r, r->y);
    soe_call_rtl(0x8CAC8Au, r);   /* window_open_setup */
    DP16(r, 0x22u) = 0xBE1Cu;
    DP16(r, 0x24u) = 0x008Cu;
    r->a = 0x008Cu;
    soe_nz16(r, r->a);
    soe_call_rtl(0x8C9E03u, r);   /* dialogue_format_and_append_line */
    r->y = 0x034Du;
    soe_nz16(r, r->y);
    soe_call_rtl(0x8CAC8Au, r);   /* window_open_setup */
    r->y = 0x0379u;
    soe_nz16(r, r->y);
    soe_call_rtl(0x8CAC8Au, r);   /* window_open_setup */
    ABS16(r, WINDOW_DESCRIPTOR_0_ADDR + 0x12u) |= 0x0020u;
    saved_x = 0u;
    r->a = 0x0020u;
    r->x = 0u;
    soe_nz16(r, r->x);
    for (;;) {
        SOE_AT_LOOP(0xBDA9, r);
        r->a = RAM16(SRAM_CHEST_FLAGS_0_ADDR + r->x);
        if (r->a == 0) {
            SOE_AT(0xBE0C);
            r->a = saved_x;
            soe_cmp16(r, saved_x, 0x0018u);
            if (saved_x == 0x0018u) {
                SOE_AT(0xBE1A);
                r->x = saved_x;
                soe_nz16(r, r->x);
                return;
            }
            SOE_AT(0xBE13);
            r->a += 2u;
            saved_x = r->a;
            SOE_PUSH(0xBE15, saved_x);
            r->x = r->a;
            SOE_LOAD(0xBE17, r->x);
            soe_nz16(r, r->x);
        } else {
            SOE_AT(0xBDAF);
            DP16(r, 0x02u) = r->a;
            DP16(r, 0x04u) = 0u;
            DP16(r, 0x22u) = 0x2FF4u;
            DP16(r, 0x24u) = 0x007Eu;
            r->a = 0x007Eu;
            soe_nz16(r, r->a);
            soe_call_rtl(0x80B21Fu, r);   /* format_32bit_integer_to_decimal_ascii */
            LONG16(SOE_DPPTR(r, 0x22u) + r->y) = 0x0020u;
            r->y++;
            LONG16(SOE_DPPTR(r, 0x22u) + r->y) = 0x002Au;
            r->a = 0x002Au;
            r->y = 0x034Du;
            soe_nz16(r, r->y);
            soe_call_rtl(0x8C9E03u, r);   /* dialogue_format_and_append_line */
            SOE_AT(0xBDD6);
            DP16(r, 0x24u) = 0x00C4u;
            r->x = saved_x;
            SOE_LOAD(0xBDDA, r->x);
            r->a = ROM16(0x8CBC00u + r->x);
            DP16(r, 0x22u) = r->a;
            r->y = 0x0379u;
            soe_nz16(r, r->y);
            soe_call_rtl(0x8C9E03u, r);   /* dialogue_format_and_append_line */
            r->a = saved_x;
            soe_cmp16(r, saved_x, 0x0018u);
            if (saved_x == 0x0018u) {
                SOE_AT(0xBE1A);
                r->x = saved_x;
                soe_nz16(r, r->x);
                return;
            }
            SOE_AT(0xBDEF);
            r->a = 0x000Au;
            r->y = 0x034Du;
            soe_nz16(r, r->a);
            soe_call_rtl(0x8CA3AFu, r);   /* dialogue_multiline_text_line_wrap_and_blit */
            r->a = 0x000Au;
            r->y = 0x0379u;
            soe_nz16(r, r->a);
            soe_call_rtl(0x8CA3AFu, r);   /* dialogue_multiline_text_line_wrap_and_blit */
            r->a = (uint16_t)(saved_x + 2u);
            saved_x = r->a;
            SOE_PUSH(0xBE07, saved_x);
            r->x = r->a;
            SOE_LOAD(0xBE09, r->x);
            soe_nz16(r, r->x);
        }
    }
}
