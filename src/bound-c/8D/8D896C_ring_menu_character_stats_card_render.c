/*
 * $8D:896C ring_menu_character_stats_card_render, RTL, 16-bit A, 16-bit X and Y.
 * Ring menu character summary stats card renderer.
 *
 * Renders the character summary stats window displayed inside the ring menu system, drawing window frame borders and
 * establishing text fields for HP and attack statistics.
 *
 * Drafted from the asm by tools/c-to-rom/draft.mts; the description is the knowledge entry's (likely).
 */
#include "soe.h"
#include "soe_ram.h"

SOE_ENTRY_DB(ring_menu_character_stats_card_render, 0x8CAFEB, 0x8CB647, 0x8CAFD0, 0x8CAC8A)

SOE_BIND(ring_menu_character_stats_card_render, 0x8D896C, RTL)
{
    SOE_AT(0x896C);
    ABS16(r, WINDOW_DESCRIPTOR_0_ADDR + 0x0Au) = 0u;
    ABS16(r, WINDOW_DESCRIPTOR_0_ADDR + 0x0Cu) = 7u;
    ABS16(r, WINDOW_DESCRIPTOR_0_ADDR + 4u) = 4u;
    ABS16(r, WINDOW_DESCRIPTOR_0_ADDR + 6u) = 1u;
    ABS16(r, WINDOW_DESCRIPTOR_0_ADDR + 8u) = 1u;
    ABS16(r, WINDOW_DESCRIPTOR_1_ADDR + 0x0Au) = 0u;
    ABS16(r, WINDOW_DESCRIPTOR_1_ADDR + 0x0Cu) = 2u;
    ABS16(r, WINDOW_DESCRIPTOR_1_ADDR + 4u) = 4u;
    ABS16(r, WINDOW_DESCRIPTOR_1_ADDR + 6u) = 1u;
    ABS16(r, WINDOW_DESCRIPTOR_1_ADDR + 8u) = 1u;
    ABS16(r, WINDOW_DESCRIPTOR_2_ADDR + 0x0Au) = 0u;
    ABS16(r, WINDOW_DESCRIPTOR_2_ADDR + 0x0Cu) = 2u;
    ABS16(r, WINDOW_DESCRIPTOR_2_ADDR + 4u) = 4u;
    ABS16(r, WINDOW_DESCRIPTOR_2_ADDR + 6u) = 1u;
    ABS16(r, WINDOW_DESCRIPTOR_2_ADDR + 8u) = 1u;
    ABS16(r, WINDOW_DESCRIPTOR_3_ADDR + 0x0Au) = 0u;
    ABS16(r, WINDOW_DESCRIPTOR_3_ADDR + 0x0Cu) = 2u;
    ABS16(r, WINDOW_DESCRIPTOR_3_ADDR + 4u) = 4u;
    ABS16(r, WINDOW_DESCRIPTOR_3_ADDR + 6u) = 1u;
    ABS16(r, WINDOW_DESCRIPTOR_3_ADDR + 8u) = 1u;
    ABS16(r, WINDOW_DESCRIPTOR_4_ADDR + 0x0Au) = 0u;
    ABS16(r, WINDOW_DESCRIPTOR_4_ADDR + 0x0Cu) = 2u;
    ABS16(r, WINDOW_DESCRIPTOR_4_ADDR + 4u) = 4u;
    ABS16(r, WINDOW_DESCRIPTOR_4_ADDR + 6u) = 1u;
    ABS16(r, WINDOW_DESCRIPTOR_4_ADDR + 8u) = 1u;
    ABS16(r, WINDOW_DESCRIPTOR_5_ADDR + 0x0Au) = 0u;
    ABS16(r, WINDOW_DESCRIPTOR_5_ADDR + 0x0Cu) = 0u;
    ABS16(r, WINDOW_DESCRIPTOR_5_ADDR + 4u) = 4u;
    ABS16(r, WINDOW_DESCRIPTOR_5_ADDR + 6u) = 1u;
    ABS16(r, WINDOW_DESCRIPTOR_5_ADDR + 8u) = 1u;
    r->a = 1u;
    soe_nz16(r, r->a);
    soe_call_rtl(0x8CAFEBu, r);   /* dialogue_window_arrow_cursor_draw */
    DP16(r, 0x02u) = 1u;
    DP16(r, 0x04u) = 4u;
    DP16(r, 0x06u) = 0x0014u;
    DP16(r, 0x08u) = 4u;
    r->a = 4u;
    soe_nz16(r, r->a);
    soe_call_rtl(0x8CB647u, r);   /* window_box_frame_render */
    DP16(r, 0x02u) = 1u;
    DP16(r, 0x04u) = 8u;
    DP16(r, 0x06u) = 0x0014u;
    DP16(r, 0x08u) = 4u;
    r->a = 4u;
    soe_nz16(r, r->a);
    soe_call_rtl(0x8CB647u, r);   /* window_box_frame_render */
    DP16(r, 0x02u) = 1u;
    DP16(r, 0x04u) = 0x000Cu;
    DP16(r, 0x06u) = 0x0014u;
    DP16(r, 0x08u) = 4u;
    r->a = 4u;
    soe_nz16(r, r->a);
    soe_call_rtl(0x8CB647u, r);   /* window_box_frame_render */
    DP16(r, 0x02u) = 1u;
    DP16(r, 0x04u) = 0x0010u;
    DP16(r, 0x06u) = 0x0014u;
    DP16(r, 0x08u) = 4u;
    r->a = 4u;
    soe_nz16(r, r->a);
    soe_call_rtl(0x8CB647u, r);   /* window_box_frame_render */
    DP16(r, 0x02u) = 1u;
    DP16(r, 0x04u) = 0x0014u;
    DP16(r, 0x06u) = 0x001Eu;
    DP16(r, 0x08u) = 6u;
    r->a = 6u;
    soe_nz16(r, r->a);
    soe_call_rtl(0x8CB647u, r);   /* window_box_frame_render */
    DP16(r, 0x02u) = 0x0015u;
    DP16(r, 0x04u) = 4u;
    DP16(r, 0x06u) = 0x000Au;
    DP16(r, 0x08u) = 0x0010u;
    r->a = 0x0010u;
    soe_nz16(r, r->a);
    soe_call_rtl(0x8CB647u, r);   /* window_box_frame_render */
    soe_call_rtl(0x8CAFD0u, r);   /* dialogue_window_vram_blit_fullscreen */
    ABS16(r, WINDOW_DESCRIPTOR_0_ADDR + 0x16u) = 2u;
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
    ABS16(r, WINDOW_DESCRIPTOR_1_ADDR + 0x16u) = 4u;
    ABS16(r, WINDOW_DESCRIPTOR_1_ADDR + 0x14u) = 5u;
    ABS16(r, WINDOW_DESCRIPTOR_1_ADDR + 0x1Cu) = 0x0010u;
    ABS16(r, WINDOW_DESCRIPTOR_1_ADDR + 0x1Eu) = 2u;
    ABS16(r, WINDOW_DESCRIPTOR_1_ADDR + 0x20u) = 0x0010u;
    ABS16(r, WINDOW_DESCRIPTOR_1_ADDR + 0x24u) = 0u;
    ABS16(r, WINDOW_DESCRIPTOR_1_ADDR + 0x28u) = 0u;
    ABS16(r, WINDOW_DESCRIPTOR_1_ADDR + 0x26u) = 0x1924u;
    ABS16(r, WINDOW_DESCRIPTOR_1_ADDR + 0x2Au) = 1u;
    r->a = 1u;
    r->y = 0x0379u;
    soe_nz16(r, r->y);
    soe_call_rtl(0x8CAC8Au, r);   /* window_open_setup */
    ABS16(r, WINDOW_DESCRIPTOR_2_ADDR + 0x16u) = 4u;
    ABS16(r, WINDOW_DESCRIPTOR_2_ADDR + 0x14u) = 9u;
    ABS16(r, WINDOW_DESCRIPTOR_2_ADDR + 0x1Cu) = 0x0010u;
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
    ABS16(r, WINDOW_DESCRIPTOR_3_ADDR + 0x16u) = 4u;
    ABS16(r, WINDOW_DESCRIPTOR_3_ADDR + 0x14u) = 0x000Du;
    ABS16(r, WINDOW_DESCRIPTOR_3_ADDR + 0x1Cu) = 0x0010u;
    ABS16(r, WINDOW_DESCRIPTOR_3_ADDR + 0x1Eu) = 2u;
    ABS16(r, WINDOW_DESCRIPTOR_3_ADDR + 0x20u) = 0x0010u;
    ABS16(r, WINDOW_DESCRIPTOR_3_ADDR + 0x24u) = 0u;
    ABS16(r, WINDOW_DESCRIPTOR_3_ADDR + 0x28u) = 0u;
    ABS16(r, WINDOW_DESCRIPTOR_3_ADDR + 0x26u) = 0x1924u;
    ABS16(r, WINDOW_DESCRIPTOR_3_ADDR + 0x2Au) = 1u;
    r->a = 1u;
    r->y = 0x03DDu;
    soe_nz16(r, r->y);
    soe_call_rtl(0x8CAC8Au, r);   /* window_open_setup */
    ABS16(r, WINDOW_DESCRIPTOR_4_ADDR + 0x16u) = 4u;
    ABS16(r, WINDOW_DESCRIPTOR_4_ADDR + 0x14u) = 0x0011u;
    ABS16(r, WINDOW_DESCRIPTOR_4_ADDR + 0x1Cu) = 0x0010u;
    ABS16(r, WINDOW_DESCRIPTOR_4_ADDR + 0x1Eu) = 2u;
    ABS16(r, WINDOW_DESCRIPTOR_4_ADDR + 0x20u) = 0x0010u;
    ABS16(r, WINDOW_DESCRIPTOR_4_ADDR + 0x24u) = 0u;
    ABS16(r, WINDOW_DESCRIPTOR_4_ADDR + 0x28u) = 0u;
    ABS16(r, WINDOW_DESCRIPTOR_4_ADDR + 0x26u) = 0x1924u;
    ABS16(r, WINDOW_DESCRIPTOR_4_ADDR + 0x2Au) = 1u;
    r->a = 1u;
    r->y = 0x0409u;
    soe_nz16(r, r->y);
    soe_call_rtl(0x8CAC8Au, r);   /* window_open_setup */
    ABS16(r, WINDOW_DESCRIPTOR_5_ADDR + 0x16u) = 2u;
    ABS16(r, WINDOW_DESCRIPTOR_5_ADDR + 0x14u) = 0x0015u;
    ABS16(r, WINDOW_DESCRIPTOR_5_ADDR + 0x1Cu) = 0x001Cu;
    ABS16(r, WINDOW_DESCRIPTOR_5_ADDR + 0x1Eu) = 4u;
    ABS16(r, WINDOW_DESCRIPTOR_5_ADDR + 0x20u) = 0x0020u;
    ABS16(r, WINDOW_DESCRIPTOR_5_ADDR + 0x24u) = 0u;
    ABS16(r, WINDOW_DESCRIPTOR_5_ADDR + 0x28u) = 0u;
    ABS16(r, WINDOW_DESCRIPTOR_5_ADDR + 0x26u) = 0x1924u;
    ABS16(r, WINDOW_DESCRIPTOR_5_ADDR + 0x2Au) = 1u;
    r->a = 1u;
    r->y = 0x0435u;
    soe_nz16(r, r->y);
    soe_call_rtl(0x8CAC8Au, r);   /* window_open_setup */
}
