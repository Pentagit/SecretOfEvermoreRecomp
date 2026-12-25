/*
 * $8D:82F0 action_screen_formatter, RTL, 16-bit A, 16-bit X and Y.
 * Action screen: draw the rows, levels and their greying.
 *
 * Draws the *Action* page of the ring (how the partner behaves, and how far each charges): the Boy's row on top, the
 * Dog's below, each with the levels 0 to 3. A level the character has not reached is grey: the Boy's from the level of
 * the weapon in his hand, the Dog's from `DOG_ATTACK_LEVEL`. The words at the row ends come from
 * `routines/action_screen_labels_draw.md`, the markers from `routines/action_screen_markers_draw.md`; the page then runs
 * in `routines/action_screen_loop.md`.
 *
 * Drafted from the asm by tools/c-to-rom/draft.mts; the description is the knowledge entry's (likely).
 */
#include "soe.h"
#include "soe_ram.h"

void cgram_palette_dma_enqueue_or_immediate_bind(soe_regs r);   /* $80:85FA */

SOE_ENTRY_DB(action_screen_formatter, 0x8085FA, 0x8CAFEB, 0x8CB647, 0x8CAFD0, 0x8CAC8A, 0x8C9E03)

SOE_BIND(action_screen_formatter, 0x8D82F0, RTL)
{
    SOE_AT(0x82F0);
    DP16(r, 0x26u) = 0x1EE4u;
    DP16(r, 0x28u) = 0x00C4u;
    DP16(r, 0x2Eu) = 0u;
    r->a = 0u;
    r->x = 8u;
    soe_nz16(r, r->x);
    cgram_palette_dma_enqueue_or_immediate_bind(soe_pass(r));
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
    ABS16(r, WINDOW_DESCRIPTOR_2_ADDR + 0x0Cu) = 0u;
    ABS16(r, WINDOW_DESCRIPTOR_2_ADDR + 4u) = 1u;
    ABS16(r, WINDOW_DESCRIPTOR_2_ADDR + 6u) = 1u;
    ABS16(r, WINDOW_DESCRIPTOR_2_ADDR + 8u) = 1u;
    ABS16(r, WINDOW_DESCRIPTOR_3_ADDR + 0x0Au) = 0u;
    ABS16(r, WINDOW_DESCRIPTOR_3_ADDR + 0x0Cu) = 0u;
    ABS16(r, WINDOW_DESCRIPTOR_3_ADDR + 4u) = 1u;
    ABS16(r, WINDOW_DESCRIPTOR_3_ADDR + 6u) = 1u;
    ABS16(r, WINDOW_DESCRIPTOR_3_ADDR + 8u) = 1u;
    r->a = 1u;
    soe_nz16(r, r->a);
    soe_call_rtl(0x8CAFEBu, r);   /* dialogue_window_arrow_cursor_draw */
    DP16(r, 0x02u) = 1u;
    DP16(r, 0x04u) = 4u;
    DP16(r, 0x06u) = 0x001Au;
    DP16(r, 0x08u) = 9u;
    r->a = 9u;
    soe_nz16(r, r->a);
    soe_call_rtl(0x8CB647u, r);   /* window_box_frame_render */
    DP16(r, 0x02u) = 1u;
    DP16(r, 0x04u) = 0x000Du;
    DP16(r, 0x06u) = 0x001Au;
    DP16(r, 0x08u) = 9u;
    r->a = 9u;
    soe_nz16(r, r->a);
    soe_call_rtl(0x8CB647u, r);   /* window_box_frame_render */
    DP16(r, 0x02u) = 1u;
    DP16(r, 0x04u) = 0x0016u;
    DP16(r, 0x06u) = 0x001Eu;
    DP16(r, 0x08u) = 4u;
    r->a = 4u;
    soe_nz16(r, r->a);
    soe_call_rtl(0x8CB647u, r);   /* window_box_frame_render */
    DP16(r, 0x02u) = 0x001Bu;
    DP16(r, 0x04u) = 4u;
    DP16(r, 0x06u) = 4u;
    DP16(r, 0x08u) = 9u;
    r->a = 9u;
    soe_nz16(r, r->a);
    soe_call_rtl(0x8CB647u, r);   /* window_box_frame_render */
    DP16(r, 0x02u) = 0x001Bu;
    DP16(r, 0x04u) = 0x000Du;
    DP16(r, 0x06u) = 4u;
    DP16(r, 0x08u) = 9u;
    r->a = 9u;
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
    DP16(r, 0x22u) = 0x85EBu;
    DP16(r, 0x24u) = 0x008Du;
    r->a = 0x008Du;
    r->y = 0x034Du;
    soe_nz16(r, r->a);
    soe_call_rtl(0x8C9E03u, r);   /* dialogue_format_and_append_line */
    ABS16(r, WINDOW_DESCRIPTOR_1_ADDR + 0x16u) = 2u;
    ABS16(r, WINDOW_DESCRIPTOR_1_ADDR + 0x14u) = 0x0017u;
    ABS16(r, WINDOW_DESCRIPTOR_1_ADDR + 0x1Cu) = 0x001Cu;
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
    ABS16(r, WINDOW_DESCRIPTOR_2_ADDR + 0x16u) = 0x001Cu;
    ABS16(r, WINDOW_DESCRIPTOR_2_ADDR + 0x14u) = 5u;
    ABS16(r, WINDOW_DESCRIPTOR_2_ADDR + 0x1Cu) = 2u;
    ABS16(r, WINDOW_DESCRIPTOR_2_ADDR + 0x1Eu) = 7u;
    ABS16(r, WINDOW_DESCRIPTOR_2_ADDR + 0x20u) = 0x0038u;
    ABS16(r, WINDOW_DESCRIPTOR_2_ADDR + 0x24u) = 0u;
    ABS16(r, WINDOW_DESCRIPTOR_2_ADDR + 0x28u) = 0u;
    ABS16(r, WINDOW_DESCRIPTOR_2_ADDR + 0x26u) = 0x1924u;
    ABS16(r, WINDOW_DESCRIPTOR_2_ADDR + 0x2Au) = 1u;
    r->a = 1u;
    r->y = 0x03A5u;
    soe_nz16(r, r->y);
    soe_call_rtl(0x8CAC8Au, r);   /* window_open_setup */
    ABS16(r, WINDOW_DESCRIPTOR_3_ADDR + 0x16u) = 0x001Cu;
    ABS16(r, WINDOW_DESCRIPTOR_3_ADDR + 0x14u) = 0x000Eu;
    ABS16(r, WINDOW_DESCRIPTOR_3_ADDR + 0x1Cu) = 2u;
    ABS16(r, WINDOW_DESCRIPTOR_3_ADDR + 0x1Eu) = 7u;
    ABS16(r, WINDOW_DESCRIPTOR_3_ADDR + 0x20u) = 0x0038u;
    ABS16(r, WINDOW_DESCRIPTOR_3_ADDR + 0x24u) = 0u;
    ABS16(r, WINDOW_DESCRIPTOR_3_ADDR + 0x28u) = 0u;
    ABS16(r, WINDOW_DESCRIPTOR_3_ADDR + 0x26u) = 0x1924u;
    ABS16(r, WINDOW_DESCRIPTOR_3_ADDR + 0x2Au) = 1u;
    r->a = 1u;
    r->y = 0x03DDu;
    soe_nz16(r, r->y);
    soe_call_rtl(0x8CAC8Au, r);   /* window_open_setup */
    DP16(r, 0x22u) = 0x8607u;
    DP16(r, 0x24u) = 0x008Du;
    r->a = 0x008Du;
    r->y = 0x0379u;
    soe_nz16(r, r->a);
    soe_call_rtl(0x8C9E03u, r);   /* dialogue_format_and_append_line */
    DP16(r, 0x22u) = 0x85FBu;
    DP16(r, 0x24u) = 0x008Du;
    r->a = 0x008Du;
    r->y = 0x03A5u;
    soe_nz16(r, r->a);
    soe_call_rtl(0x8C9E03u, r);   /* dialogue_format_and_append_line */
    r->x = ABS16(r, EQUIPPED_WEAPON_ADDR);
    SOE_LOAD(0x8525, r->x);
    r->a = LONG16(0x000ADEu + r->x) & 0x00FFu;
    soe_cmp16(r, r->a, 1u);
    if ((int16_t)(r->a - 1u) < 0) {
        SOE_AT(0x8534);
        ABS16(r, WINDOW_DESCRIPTOR_2_ADDR + 0x12u) |= 8u;
    }
    SOE_AT(0x853A);
    DP16(r, 0x22u) = 0x85FFu;
    r->a = 0x85FFu;
    soe_nz16(r, r->a);
    soe_call_rtl(0x8C9E03u, r);   /* dialogue_format_and_append_line */
    r->x = ABS16(r, EQUIPPED_WEAPON_ADDR);
    SOE_LOAD(0x8543, r->x);
    r->a = LONG16(0x000ADEu + r->x) & 0x00FFu;
    soe_cmp16(r, r->a, 2u);
    if ((int16_t)(r->a - 2u) < 0) {
        SOE_AT(0x8552);
        ABS16(r, WINDOW_DESCRIPTOR_2_ADDR + 0x12u) |= 8u;
    }
    SOE_AT(0x8558);
    DP16(r, 0x22u) = 0x8602u;
    r->a = 0x8602u;
    soe_nz16(r, r->a);
    soe_call_rtl(0x8C9E03u, r);   /* dialogue_format_and_append_line */
    r->x = ABS16(r, EQUIPPED_WEAPON_ADDR);
    SOE_LOAD(0x8561, r->x);
    r->a = LONG16(0x000ADEu + r->x) & 0x00FFu;
    soe_cmp16(r, r->a, 3u);
    if ((int16_t)(r->a - 3u) < 0) {
        SOE_AT(0x8570);
        ABS16(r, WINDOW_DESCRIPTOR_2_ADDR + 0x12u) |= 8u;
    }
    SOE_AT(0x8576);
    DP16(r, 0x22u) = 0x8605u;
    r->a = 0x8605u;
    soe_nz16(r, r->a);
    soe_call_rtl(0x8C9E03u, r);   /* dialogue_format_and_append_line */
    ABS16(r, WINDOW_DESCRIPTOR_2_ADDR + 0x12u) &= (uint16_t)~8u;
    DP16(r, 0x22u) = 0x85FBu;
    DP16(r, 0x24u) = 0x008Du;
    r->a = 0x008Du;
    r->y = 0x03DDu;
    soe_nz16(r, r->a);
    soe_call_rtl(0x8C9E03u, r);   /* dialogue_format_and_append_line */
    r->a = ABS16(r, BOY_CHARGE_CAPACITY_ADDR + 1u) & 0x00FFu;
    soe_cmp16(r, r->a, 1u);
    if ((int16_t)(r->a - 1u) < 0) {
        SOE_AT(0x85A1);
        ABS16(r, WINDOW_DESCRIPTOR_3_ADDR + 0x12u) |= 8u;
    }
    SOE_AT(0x85A7);
    DP16(r, 0x22u) = 0x85FFu;
    r->a = 0x85FFu;
    soe_nz16(r, r->a);
    soe_call_rtl(0x8C9E03u, r);   /* dialogue_format_and_append_line */
    r->a = ABS16(r, BOY_CHARGE_CAPACITY_ADDR + 1u) & 0x00FFu;
    soe_cmp16(r, r->a, 2u);
    if ((int16_t)(r->a - 2u) < 0) {
        SOE_AT(0x85BB);
        ABS16(r, WINDOW_DESCRIPTOR_3_ADDR + 0x12u) |= 8u;
    }
    SOE_AT(0x85C1);
    DP16(r, 0x22u) = 0x8602u;
    r->a = 0x8602u;
    soe_nz16(r, r->a);
    soe_call_rtl(0x8C9E03u, r);   /* dialogue_format_and_append_line */
    r->a = ABS16(r, BOY_CHARGE_CAPACITY_ADDR + 1u) & 0x00FFu;
    soe_cmp16(r, r->a, 3u);
    if ((int16_t)(r->a - 3u) < 0) {
        SOE_AT(0x85D5);
        ABS16(r, WINDOW_DESCRIPTOR_3_ADDR + 0x12u) |= 8u;
    }
    SOE_AT(0x85DB);
    DP16(r, 0x22u) = 0x8605u;
    r->a = 0x8605u;
    soe_nz16(r, r->a);
    soe_call_rtl(0x8C9E03u, r);   /* dialogue_format_and_append_line */
    soe_bit_imm(r, ABS16(r, WINDOW_DESCRIPTOR_3_ADDR + 0x12u), 8u);
    ABS16(r, WINDOW_DESCRIPTOR_3_ADDR + 0x12u) &= (uint16_t)~8u;
    r->a = 8u;
    r->p = (uint8_t)((r->p & ~SOE_N) | ((int16_t)r->a < 0 ? SOE_N : 0));
}
