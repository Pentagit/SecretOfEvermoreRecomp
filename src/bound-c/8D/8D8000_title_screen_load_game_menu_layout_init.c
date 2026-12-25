/*
 * $8D:8000 title_screen_load_game_menu_layout_init, RTL, 16-bit A, 16-bit X and Y.
 * Title screen load game menu window layout initializer.
 *
 * Sets up window coordinates and background frames for the title screen load game menu, establishing the screen geometry
 * for the four save file slots.
 *
 * Drafted from the asm by tools/c-to-rom/draft.mts; the description is the knowledge entry's (likely).
 */
#include "soe.h"
#include "soe_ram.h"

SOE_ENTRY_DB(title_screen_load_game_menu_layout_init, 0x8CAFEB, 0x8CB647, 0x8CAFD0, 0x8CAC8A, 0x8C9E03, 0x8CBAAB)

SOE_BIND(title_screen_load_game_menu_layout_init, 0x8D8000, RTL)
{
    SOE_AT(0x8000);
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
    ABS16(r, WINDOW_DESCRIPTOR_2_ADDR + 0x0Cu) = 4u;
    ABS16(r, WINDOW_DESCRIPTOR_2_ADDR + 4u) = 4u;
    ABS16(r, WINDOW_DESCRIPTOR_2_ADDR + 6u) = 1u;
    ABS16(r, WINDOW_DESCRIPTOR_2_ADDR + 8u) = 1u;
    ABS16(r, WINDOW_DESCRIPTOR_5_ADDR + 0x0Au) = 0u;
    ABS16(r, WINDOW_DESCRIPTOR_5_ADDR + 0x0Cu) = 4u;
    ABS16(r, WINDOW_DESCRIPTOR_5_ADDR + 4u) = 4u;
    ABS16(r, WINDOW_DESCRIPTOR_5_ADDR + 6u) = 1u;
    ABS16(r, WINDOW_DESCRIPTOR_5_ADDR + 8u) = 1u;
    r->a = 1u;
    soe_nz16(r, r->a);
    soe_call_rtl(0x8CAFEBu, r);   /* dialogue_window_arrow_cursor_draw */
    DP16(r, 0x02u) = 1u;
    DP16(r, 0x04u) = 4u;
    DP16(r, 0x06u) = 0x000Fu;
    DP16(r, 0x08u) = 4u;
    r->a = 4u;
    soe_nz16(r, r->a);
    soe_call_rtl(0x8CB647u, r);   /* window_box_frame_render */
    DP16(r, 0x02u) = 1u;
    DP16(r, 0x04u) = 8u;
    DP16(r, 0x06u) = 0x001Eu;
    DP16(r, 0x08u) = 0x000Au;
    r->a = 0x000Au;
    soe_nz16(r, r->a);
    soe_call_rtl(0x8CB647u, r);   /* window_box_frame_render */
    DP16(r, 0x02u) = 1u;
    DP16(r, 0x04u) = 0x0012u;
    DP16(r, 0x06u) = 0x001Eu;
    DP16(r, 0x08u) = 8u;
    r->a = 8u;
    soe_nz16(r, r->a);
    soe_call_rtl(0x8CB647u, r);   /* window_box_frame_render */
    soe_call_rtl(0x8CAFD0u, r);   /* dialogue_window_vram_blit_fullscreen */
    ABS16(r, WINDOW_DESCRIPTOR_0_ADDR + 0x16u) = 2u;
    ABS16(r, WINDOW_DESCRIPTOR_0_ADDR + 0x14u) = 1u;
    ABS16(r, WINDOW_DESCRIPTOR_0_ADDR + 0x1Cu) = 0x0014u;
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
    DP16(r, 0x22u) = 0x824Fu;
    DP16(r, 0x24u) = 0x008Du;
    r->a = 0x008Du;
    r->y = 0x034Du;
    soe_nz16(r, r->a);
    soe_call_rtl(0x8C9E03u, r);   /* dialogue_format_and_append_line */
    ABS16(r, WINDOW_DESCRIPTOR_2_ADDR + 0x16u) = 2u;
    ABS16(r, WINDOW_DESCRIPTOR_2_ADDR + 0x14u) = 9u;
    ABS16(r, WINDOW_DESCRIPTOR_2_ADDR + 0x1Cu) = 0x001Cu;
    ABS16(r, WINDOW_DESCRIPTOR_2_ADDR + 0x1Eu) = 8u;
    ABS16(r, WINDOW_DESCRIPTOR_2_ADDR + 0x20u) = 0x0040u;
    ABS16(r, WINDOW_DESCRIPTOR_2_ADDR + 0x24u) = 0u;
    ABS16(r, WINDOW_DESCRIPTOR_2_ADDR + 0x28u) = 0u;
    ABS16(r, WINDOW_DESCRIPTOR_2_ADDR + 0x26u) = 0x1924u;
    ABS16(r, WINDOW_DESCRIPTOR_2_ADDR + 0x2Au) = 1u;
    r->a = 1u;
    r->y = 0x03A5u;
    soe_nz16(r, r->y);
    soe_call_rtl(0x8CAC8Au, r);   /* window_open_setup */
    ABSI16(r, 0x002Eu, r->y) = 0x0012u;
    ABSI16(r, 0x002Cu, r->y) = 4u;
    r->a = 4u;
    soe_nz16(r, r->a);
    soe_call_rtl(0x8CBAABu, r);   /* dialogue_window_border_tilemap_clear */
    ABS16(r, WINDOW_DESCRIPTOR_1_ADDR + 0x16u) = 2u;
    ABS16(r, WINDOW_DESCRIPTOR_1_ADDR + 0x14u) = 5u;
    ABS16(r, WINDOW_DESCRIPTOR_1_ADDR + 0x1Cu) = 0x000Du;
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
    ABS16(r, WINDOW_DESCRIPTOR_5_ADDR + 0x16u) = 2u;
    ABS16(r, WINDOW_DESCRIPTOR_5_ADDR + 0x14u) = 0x0013u;
    ABS16(r, WINDOW_DESCRIPTOR_5_ADDR + 0x1Cu) = 0x001Cu;
    ABS16(r, WINDOW_DESCRIPTOR_5_ADDR + 0x1Eu) = 6u;
    ABS16(r, WINDOW_DESCRIPTOR_5_ADDR + 0x20u) = 0x0030u;
    ABS16(r, WINDOW_DESCRIPTOR_5_ADDR + 0x24u) = 0u;
    ABS16(r, WINDOW_DESCRIPTOR_5_ADDR + 0x28u) = 0u;
    ABS16(r, WINDOW_DESCRIPTOR_5_ADDR + 0x26u) = 0x1924u;
    ABS16(r, WINDOW_DESCRIPTOR_5_ADDR + 0x2Au) = 1u;
    r->a = 1u;
    r->y = 0x0435u;
    soe_nz16(r, r->y);
    soe_call_rtl(0x8CAC8Au, r);   /* window_open_setup */
    DP16(r, 0x22u) = 0x8264u;
    DP16(r, 0x24u) = 0x008Du;
    r->a = 0x008Du;
    r->y = 0x0435u;
    soe_nz16(r, r->a);
    soe_call_rtl(0x8C9E03u, r);   /* dialogue_format_and_append_line */
}
