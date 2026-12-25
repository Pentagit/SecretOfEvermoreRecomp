/*
 * $8C:BF01 pause_menu_sound_and_options_window_formatter, RTL, 16-bit A, 16-bit X and Y.
 * Pause menu audio and controller options window formatter.
 *
 * Constructs the audio options and controller configuration submenus accessible from the pause screen, formatting
 * stereo/mono toggle options and controller button assignments.
 *
 * Drafted from the asm by tools/c-to-rom/draft.mts; the description is the knowledge entry's (likely).
 */
#include "soe.h"
#include "soe_ram.h"

void cgram_palette_dma_enqueue_or_immediate_bind(soe_regs r);   /* $80:85FA */

SOE_ENTRY_DB(pause_menu_sound_and_options_window_formatter, 0x8085FA, 0x8CB647, 0x8CAFD0, 0x8CAC8A, 0x8C9E03, 0x8CA3AF)

SOE_BIND(pause_menu_sound_and_options_window_formatter, 0x8CBF01, RTL)
{
    uint16_t saved_x;

    SOE_AT(0xBF01);
    ABS16(r, WINDOW_DESCRIPTOR_1_ADDR + 0x18u) = 0xAB40u;
    ABS16(r, WINDOW_DESCRIPTOR_2_ADDR + 0x18u) = 0xB680u;
    ABS16(r, WINDOW_DESCRIPTOR_1_ADDR + 0x1Au) = 0x11A0u;
    ABS16(r, WINDOW_DESCRIPTOR_2_ADDR + 0x1Au) = 0x1740u;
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
    ABS16(r, WINDOW_DESCRIPTOR_0_ADDR + 4u) = 3u;
    ABS16(r, WINDOW_DESCRIPTOR_0_ADDR + 6u) = 1u;
    ABS16(r, WINDOW_DESCRIPTOR_0_ADDR + 8u) = 1u;
    ABS16(r, WINDOW_DESCRIPTOR_1_ADDR + 0x0Au) = 0u;
    ABS16(r, WINDOW_DESCRIPTOR_1_ADDR + 0x0Cu) = 3u;
    ABS16(r, WINDOW_DESCRIPTOR_1_ADDR + 4u) = 3u;
    ABS16(r, WINDOW_DESCRIPTOR_1_ADDR + 6u) = 1u;
    ABS16(r, WINDOW_DESCRIPTOR_1_ADDR + 8u) = 1u;
    ABS16(r, WINDOW_DESCRIPTOR_2_ADDR + 0x0Au) = 0u;
    ABS16(r, WINDOW_DESCRIPTOR_2_ADDR + 0x0Cu) = 0u;
    ABS16(r, WINDOW_DESCRIPTOR_2_ADDR + 4u) = 3u;
    ABS16(r, WINDOW_DESCRIPTOR_2_ADDR + 6u) = 1u;
    ABS16(r, WINDOW_DESCRIPTOR_2_ADDR + 8u) = 0u;
    ABS16(r, WINDOW_DESCRIPTOR_7_ADDR + 0x16u) = 2u;
    ABS16(r, WINDOW_DESCRIPTOR_7_ADDR + 0x14u) = 1u;
    ABS16(r, WINDOW_DESCRIPTOR_7_ADDR + 0x1Cu) = 0x000Fu;
    ABS16(r, WINDOW_DESCRIPTOR_7_ADDR + 0x1Eu) = 3u;
    ABS16(r, WINDOW_DESCRIPTOR_7_ADDR + 0x20u) = 0x0018u;
    ABS16(r, WINDOW_DESCRIPTOR_7_ADDR + 0x24u) = 0u;
    ABS16(r, WINDOW_DESCRIPTOR_7_ADDR + 0x28u) = 0u;
    ABS16(r, WINDOW_DESCRIPTOR_7_ADDR + 0x26u) = 0x1924u;
    ABS16(r, WINDOW_DESCRIPTOR_7_ADDR + 0x2Au) = 1u;
    ABS16(r, WINDOW_DESCRIPTOR_0_ADDR + 0x16u) = 4u;
    ABS16(r, WINDOW_DESCRIPTOR_0_ADDR + 0x14u) = 5u;
    ABS16(r, WINDOW_DESCRIPTOR_0_ADDR + 0x1Cu) = 0x000Cu;
    ABS16(r, WINDOW_DESCRIPTOR_0_ADDR + 0x1Eu) = 0x000Fu;
    ABS16(r, WINDOW_DESCRIPTOR_0_ADDR + 0x20u) = 0x0078u;
    ABS16(r, WINDOW_DESCRIPTOR_0_ADDR + 0x24u) = 0u;
    ABS16(r, WINDOW_DESCRIPTOR_0_ADDR + 0x28u) = 0u;
    ABS16(r, WINDOW_DESCRIPTOR_0_ADDR + 0x26u) = 0x1924u;
    ABS16(r, WINDOW_DESCRIPTOR_0_ADDR + 0x2Au) = 1u;
    ABS16(r, WINDOW_DESCRIPTOR_1_ADDR + 0x16u) = 0x0012u;
    ABS16(r, WINDOW_DESCRIPTOR_1_ADDR + 0x14u) = 5u;
    ABS16(r, WINDOW_DESCRIPTOR_1_ADDR + 0x1Cu) = 0x000Cu;
    ABS16(r, WINDOW_DESCRIPTOR_1_ADDR + 0x1Eu) = 0x000Fu;
    ABS16(r, WINDOW_DESCRIPTOR_1_ADDR + 0x20u) = 0x0078u;
    ABS16(r, WINDOW_DESCRIPTOR_1_ADDR + 0x24u) = 0u;
    ABS16(r, WINDOW_DESCRIPTOR_1_ADDR + 0x28u) = 0u;
    ABS16(r, WINDOW_DESCRIPTOR_1_ADDR + 0x26u) = 0x1924u;
    ABS16(r, WINDOW_DESCRIPTOR_1_ADDR + 0x2Au) = 1u;
    ABS16(r, WINDOW_DESCRIPTOR_2_ADDR + 0x16u) = 2u;
    ABS16(r, WINDOW_DESCRIPTOR_2_ADDR + 0x14u) = 0x0016u;
    ABS16(r, WINDOW_DESCRIPTOR_2_ADDR + 0x1Cu) = 0x001Cu;
    ABS16(r, WINDOW_DESCRIPTOR_2_ADDR + 0x1Eu) = 3u;
    ABS16(r, WINDOW_DESCRIPTOR_2_ADDR + 0x20u) = 0x0018u;
    ABS16(r, WINDOW_DESCRIPTOR_2_ADDR + 0x24u) = 0u;
    ABS16(r, WINDOW_DESCRIPTOR_2_ADDR + 0x28u) = 0u;
    ABS16(r, WINDOW_DESCRIPTOR_2_ADDR + 0x26u) = 0x1924u;
    ABS16(r, WINDOW_DESCRIPTOR_2_ADDR + 0x2Au) = 1u;
    DP16(r, 0x02u) = 1u;
    DP16(r, 0x04u) = 4u;
    DP16(r, 0x06u) = 0x001Eu;
    DP16(r, 0x08u) = 0x0011u;
    r->a = 0x0011u;
    soe_nz16(r, r->a);
    soe_call_rtl(0x8CB647u, r);   /* window_box_frame_render */
    DP16(r, 0x02u) = 1u;
    DP16(r, 0x04u) = 0x0015u;
    DP16(r, 0x06u) = 0x001Eu;
    DP16(r, 0x08u) = 5u;
    r->a = 5u;
    soe_nz16(r, r->a);
    soe_call_rtl(0x8CB647u, r);   /* window_box_frame_render */
    soe_call_rtl(0x8CAFD0u, r);   /* dialogue_window_vram_blit_fullscreen */
    r->y = 0x0499u;
    soe_nz16(r, r->y);
    soe_call_rtl(0x8CAC8Au, r);   /* window_open_setup */
    DP16(r, 0x22u) = 0xC156u;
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
    r->y = 0x03A5u;
    soe_nz16(r, r->y);
    soe_call_rtl(0x8CAC8Au, r);   /* window_open_setup */
    ABS16(r, WINDOW_DESCRIPTOR_0_ADDR + 0x12u) |= 0x0400u;
    ABS16(r, WINDOW_DESCRIPTOR_1_ADDR + 0x12u) |= 0x0400u;
    ABS16(r, SAVE_PROMPT_YES_NO_SELECTION_ADDR) = 0u;
    saved_x = 0u;
    r->a = 0x0400u;
    r->x = 0u;
    soe_nz16(r, r->x);
    for (;;) {
        SOE_AT_LOOP(0xC0ED, r);
        r->x = saved_x;
        SOE_LOAD(0xC0EF, r->x);
        DP16(r, 0x12u) = ROM16(0x8CBBD8u + r->x);
        r->x = ROM16(0x8CBBB0u + r->x);
        SOE_LOAD(0xC0FA, r->x);
        r->a = RAM16(r->x);
        r->p = (uint8_t)((r->p & ~SOE_V) | ((DP16(r, 0x12u) & 0x4000u) != 0 ? SOE_V : 0));
        if ((r->a & DP16(r, 0x12u)) != 0) {
            SOE_AT(0xC103);
            r->a = ABS16(r, SAVE_PROMPT_YES_NO_SELECTION_ADDR);
            soe_cmp16(r, r->a, 4u);
            if ((int16_t)(r->a - 4u) >= 0) {
                SOE_AT(0xC10B);
                r->x = r->a & 3u;
                SOE_LOAD(0xC10E, r->x);
                r->a = 0x000Au;
                r->y = ROM16(0x8CC168u + r->x);
                soe_nz16(r, r->a);
                soe_call_rtl(0x8CA3AFu, r);   /* dialogue_multiline_text_line_wrap_and_blit */
            }
            SOE_AT(0xC11B);
            r->x = saved_x;
            SOE_LOAD(0xC11D, r->x);
            DP16(r, 0x22u) = ROM16(0x8CBC1Au + r->x);
            DP16(r, 0x24u) = 0x00C4u;
            r->x = ABS16(r, SAVE_PROMPT_YES_NO_SELECTION_ADDR) & 3u;
            SOE_LOAD(0xC12F, r->x);
            r->a = 0x0020u;
            r->y = ROM16(0x8CC168u + r->x);
            soe_nz16(r, r->a);
            soe_call_rtl(0x8CA3AFu, r);   /* dialogue_multiline_text_line_wrap_and_blit */
            soe_call_rtl(0x8C9E03u, r);   /* dialogue_format_and_append_line */
            ABS16(r, SAVE_PROMPT_YES_NO_SELECTION_ADDR)++;
            ABS16(r, SAVE_PROMPT_YES_NO_SELECTION_ADDR)++;
        }
        SOE_AT(0xC146);
        r->a = saved_x;
        soe_cmp16(r, saved_x, 0x0026u);
        if (saved_x == 0x0026u) {
            SOE_AT(0xC154);
            r->x = saved_x;
            soe_nz16(r, r->x);
            return;
        }
        SOE_AT(0xC14D);
        r->a += 2u;
        saved_x = r->a;
        SOE_PUSH(0xC14F, saved_x);
        r->x = r->a;
        soe_nz16(r, r->x);
    }
}
