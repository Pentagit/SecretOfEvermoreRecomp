/*
 * $8D:9DB4 ring_menu_item_selection_formatter, RTL, 16-bit A, 16-bit X and Y.
 * Consumable item ring menu description and inventory formatter.
 *
 * Constructs the item description window and inventory counter display when browsing consumable recovery items in the
 * ring menu.
 *
 * Drafted from the asm by tools/c-to-rom/draft.mts; the description is the knowledge entry's (likely).
 */
#include "soe.h"
#include "soe_ram.h"

SOE_ENTRY_DB(ring_menu_item_selection_formatter, 0x8CAFEB, 0x8CB647, 0x8CAFD0, 0x8CAC8A, 0x8C9E03)

SOE_BIND(ring_menu_item_selection_formatter, 0x8D9DB4, RTL)
{
    SOE_AT(0x9DB4);
    ABS16(r, WINDOW_DESCRIPTOR_0_ADDR + 0x0Au) = 0u;
    ABS16(r, WINDOW_DESCRIPTOR_0_ADDR + 0x0Cu) = 7u;
    ABS16(r, WINDOW_DESCRIPTOR_0_ADDR + 4u) = 4u;
    ABS16(r, WINDOW_DESCRIPTOR_0_ADDR + 6u) = 1u;
    ABS16(r, WINDOW_DESCRIPTOR_0_ADDR + 8u) = 1u;
    ABS16(r, WINDOW_DESCRIPTOR_4_ADDR + 0x0Au) = 0u;
    ABS16(r, WINDOW_DESCRIPTOR_4_ADDR + 0x0Cu) = 0u;
    ABS16(r, WINDOW_DESCRIPTOR_4_ADDR + 4u) = 4u;
    ABS16(r, WINDOW_DESCRIPTOR_4_ADDR + 6u) = 1u;
    ABS16(r, WINDOW_DESCRIPTOR_4_ADDR + 8u) = 1u;
    ABS16(r, WINDOW_DESCRIPTOR_5_ADDR + 0x0Au) = 0u;
    ABS16(r, WINDOW_DESCRIPTOR_5_ADDR + 0x0Cu) = 3u;
    ABS16(r, WINDOW_DESCRIPTOR_5_ADDR + 4u) = 4u;
    ABS16(r, WINDOW_DESCRIPTOR_5_ADDR + 6u) = 1u;
    ABS16(r, WINDOW_DESCRIPTOR_5_ADDR + 8u) = 1u;
    r->a = 1u;
    soe_nz16(r, r->a);
    soe_call_rtl(0x8CAFEBu, r);   /* dialogue_window_arrow_cursor_draw */
    DP16(r, 0x02u) = 1u;
    DP16(r, 0x04u) = 4u;
    DP16(r, 0x06u) = 0x001Eu;
    DP16(r, 0x08u) = 0x000Cu;
    r->a = 0x000Cu;
    soe_nz16(r, r->a);
    soe_call_rtl(0x8CB647u, r);   /* window_box_frame_render */
    DP16(r, 0x02u) = 1u;
    DP16(r, 0x04u) = 0x0010u;
    DP16(r, 0x06u) = 0x001Eu;
    DP16(r, 0x08u) = 0x000Au;
    r->a = 0x000Au;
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
    DP16(r, 0x22u) = 0x9F35u;
    DP16(r, 0x24u) = 0x008Du;
    r->a = 0x008Du;
    r->y = 0x034Du;
    soe_nz16(r, r->a);
    soe_call_rtl(0x8C9E03u, r);   /* dialogue_format_and_append_line */
    ABS16(r, WINDOW_DESCRIPTOR_4_ADDR + 0x16u) = 2u;
    ABS16(r, WINDOW_DESCRIPTOR_4_ADDR + 0x14u) = 0x0011u;
    ABS16(r, WINDOW_DESCRIPTOR_4_ADDR + 0x1Cu) = 0x000Fu;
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
    DP16(r, 0x22u) = 0x9F63u;
    DP16(r, 0x24u) = 0x008Du;
    r->a = 0x008Du;
    soe_nz16(r, r->a);
    soe_call_rtl(0x8C9E03u, r);   /* dialogue_format_and_append_line */
    soe_call_rtl(0x8D9F1Cu, r);   /* ring_menu_render_item_description */
}
