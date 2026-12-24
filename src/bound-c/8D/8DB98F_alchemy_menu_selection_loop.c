/*
 * $8D:B98F alchemy_menu_selection_loop, RTL, 16-bit A, 16-bit X and Y.
 * Alchemy spell selection menu interactive loop.
 *
 * Interactive cursor and selection loop for the alchemy menu opened by script opcode `0x63`.
 *
 * Drafted from the asm by tools/c-to-rom/draft.mts; the description is the knowledge entry's (likely).
 */
#include "soe.h"
#include "soe_ram.h"

#define MDMAEN      0x420Bu
#define WMADDH      0x2183u
#define WMADDL      0x2181u

void sprite_tile_vram_dma_enqueue_bind(soe_regs r);   /* $90:CFB8 */
void oam_finalize_and_blank_unused_bind(soe_regs r);   /* $80:8FEE */
void joypad_button_typematic_repeat_bind(soe_regs r);   /* $80:8838 */
void play_sound_bind(soe_regs r);   /* $8C:82DC */
void vram_dma_upload_tile_block_bind(soe_regs r);   /* $80:8650 */

SOE_ENTRY_DB(alchemy_menu_selection_loop, 0x8DBCE9, 0x8CAF2B, 0x8C9E03)

SOE_BIND(alchemy_menu_selection_loop, 0x8DB98F, RTL)
{
    uint16_t saved_x;
    uint16_t saved_a_3;
    uint16_t saved_x_4;
    uint16_t saved_y_3;
    uint16_t saved_a_4;
    uint16_t saved_x_5;
    uint16_t saved_y_4;
    uint16_t saved_a_2;
    uint16_t saved_x_3;
    uint16_t saved_y_2;
    uint8_t caller_db_2;
    uint16_t saved_a;
    uint16_t saved_x_2;
    uint16_t saved_y;
    uint8_t caller_db;

    SOE_AT(0xB98F);
    RAM16(AUDIO_CHAN_VOL_ATTEN_ADDR) = 0x8868u;
    ABS16(r, JOYPAD_REPEAT_DELAY_ADDR) = 0x000Fu;
    ABS16(r, JOYPAD_REPEAT_RATE_ADDR) = 5u;
    r->a = 0xC30Bu;
    r->x = 0u;
    soe_nz16(r, r->x);
    sprite_tile_vram_dma_enqueue_bind(soe_pass(r));
    r->a = 0xC32Bu;
    r->x = 2u;
    soe_nz16(r, r->x);
    sprite_tile_vram_dma_enqueue_bind(soe_pass(r));
    r->a = 0xAA4Bu;
    r->x = 6u;
    soe_nz16(r, r->x);
    sprite_tile_vram_dma_enqueue_bind(soe_pass(r));
    r->a = 0xA98Bu;
    r->x = 8u;
    soe_nz16(r, r->x);
    sprite_tile_vram_dma_enqueue_bind(soe_pass(r));
    DP16(r, 0x24u) = 0x00C4u;
    ABS16(r, ALCHEMY_RING_BROWSE_MODE_ADDR)++;
    r->a = 0x00C4u;
    soe_nz16(r, ABS16(r, ALCHEMY_RING_BROWSE_MODE_ADDR));
    soe_call_rtl(0x8DBF33u, r);   /* alchemy_ring_menu_filter_unlocked_formulas */
    soe_nz16(r, r->y);
    soe_carry(r, true);
    if (r->y != 0) {
        SOE_AT(0xB9DE);
        soe_carry(r, true);
        r->a = soe_sbc16(r, r->y, ABS16(r, ALCHEMY_MENU_SELECTED_SPELL_INDEX_ADDR));
        soe_cmp16(r, r->a, 0x0014u);
        if ((int16_t)(r->a - 0x0014u) < 0) {
            SOE_AT(0xB9F3);
            r->a = ABS16(r, ALCHEMY_MENU_SELECTED_SPELL_INDEX_ADDR);
            soe_cmp16(r, r->a, 0x0014u);
            if ((int16_t)(r->a - 0x0014u) >= 0) {
                SOE_AT(0xB9FB);
                soe_carry(r, true);
                r->a = soe_sbc16(r, r->y, 0x0014u);
                soe_cmp16(r, r->a, ABS16(r, ALCHEMY_MENU_SELECTED_SPELL_INDEX_ADDR));
                if ((int16_t)(r->a - ABS16(r, ALCHEMY_MENU_SELECTED_SPELL_INDEX_ADDR)) < 0) {
                    goto at_BA10;
                }
                SOE_AT(0xBA05);
                r->a = ABS16(r, ALCHEMY_MENU_SELECTED_SPELL_INDEX_ADDR);
                soe_cmp16(r, r->y, 0x0016u);
                if ((int16_t)(r->y - 0x0016u) >= 0) {
                    goto at_BA10;
                }
            }
            SOE_AT(0xBA0D);
            r->a = 0u;
        at_BA10:
            SOE_AT(0xBA10);
            ABS16(r, ALCHEMY_MENU_PAGE_INDEX_ADDR) = r->a;
            ABS16(r, RING_MENU_CALLER_CHAR_INDEX_ADDR) = r->a;
        } else {
            SOE_AT(0xB9E8);
            r->a = ABS16(r, ALCHEMY_MENU_SELECTED_SPELL_INDEX_ADDR);
            ABS16(r, ALCHEMY_MENU_PAGE_INDEX_ADDR) = r->a;
            ABS16(r, RING_MENU_CALLER_CHAR_INDEX_ADDR) = r->a;
        }
        SOE_AT(0xBA16);
        ABS16(r, ALCHEMY_MENU_ACTIVE_FORMULA_ADDR) = 0xFFFFu;
        ABS16(r, QUEST_MENU_LATCHED_SELECTION_ADDR) = 0x000Au;
        ABS16(r, WINDOW_DESCRIPTOR_1_ADDR) = 0u;
        ABS16(r, WINDOW_DESCRIPTOR_1_ADDR + 2u) = 4u;
        DP16(r, 0x24u) = 0x00C4u;
        r->a = 0x00C4u;
        soe_nz16(r, r->a);
        for (;;) {
            SOE_AT_LOOP(0xBA33, r);
            r->x = ABS16(r, RING_MENU_CALLER_CHAR_INDEX_ADDR);
            r->a = ABSI16(r, ALCHEMY_MENU_SPELL_IDS_BUF_ADDR, r->x);
            soe_nz16(r, r->a);
            if ((int16_t)r->a < 0) {
                break;
            }
            SOE_AT(0xBA3B);
            r->x = r->a;
            soe_nz16(r, r->x);
            soe_call_rtl(0x91CCC3u, r);   /* alchemy_ring_find */
            if (r->p & SOE_C) {
                SOE_AT(0xBA42);
                soe_bit_imm(r, ABS16(r, WINDOW_DESCRIPTOR_1_ADDR + 0x12u), 8u);
                ABS16(r, WINDOW_DESCRIPTOR_1_ADDR + 0x12u) |= 8u;
                r->a = 8u;
                r->p = (uint8_t)((r->p & ~SOE_N) | ((int16_t)r->a < 0 ? SOE_N : 0));
            }
            SOE_AT(0xBA48);
            saved_x = r->x;
            SOE_PUSH(0xBA48, saved_x);
            soe_call_rts(0x8DBED2u, r);   /* alchemy_menu_ingredient_stock_ratio_formatter */
            ABS16(r, QUEST_MENU_LATCHED_SELECTION_ADDR)--;
            r->x = saved_x;
            soe_nz16(r, ABS16(r, QUEST_MENU_LATCHED_SELECTION_ADDR));
            if (ABS16(r, QUEST_MENU_LATCHED_SELECTION_ADDR) == 0) {
                break;
            }
            SOE_AT(0xBA52);
            ABS16(r, RING_MENU_CALLER_CHAR_INDEX_ADDR) += 2u;
            ABSI16(r, DIRECT_PAGE_BLOCK_ADDR, r->y) = 0u;
            soe_carry(r, false);
            r->a = soe_adc16(r, ABSI16(r, 0x0002u, r->y), 0x000Du);
            ABSI16(r, 0x0002u, r->y) = r->a;
        }
        SOE_AT(0xBA6D);
        soe_call_rtl(0x8DBDACu, r);   /* alchemy_ring_menu_init_ingredient_anims */
        r->a = ABS16(r, ALCHEMY_MENU_SELECTED_SPELL_INDEX_ADDR);
        ABS16(r, RING_MENU_CALLER_CHAR_INDEX_ADDR) = r->a;
        soe_nz16(r, r->a);
        for (;;) {
            SOE_AT_LOOP(0xBA77, r);
            soe_call_rtl(0x8DBCE9u, r);   /* alchemy_menu_selected_formula_ingredient_stock_check */
            soe_call_rts(0x8DBDE6u, r);   /* ring_menu_render_ingredient_icons */
            soe_call_rts(0x8DBE42u, r);   /* ring_menu_item_icon_graphic_and_palette_setup */
            soe_call_rtl(0x8DBD72u, r);   /* ring_menu_draw_alchemy_submenu_cursor */
            oam_finalize_and_blank_unused_bind(soe_pass(r));
            soe_call_rtl(0x8CB63Bu, r);   /* wait_for_vblank_with_engine_tick */
            r->a = ABS16(r, JOYPAD1_HELD_ADDR);
            if (r->a == 0) {
                SOE_AT(0xBA92);
                r->a = ABS16(r, RING_MENU_CALLER_CHAR_INDEX_ADDR);
                soe_cmp16(r, r->a, ABS16(r, ALCHEMY_MENU_ACTIVE_FORMULA_ADDR));
                if (r->a != ABS16(r, ALCHEMY_MENU_ACTIVE_FORMULA_ADDR)) {
                    SOE_AT(0xBA9A);
                    ABS16(r, ALCHEMY_MENU_ACTIVE_FORMULA_ADDR) = r->a;
                    r->x = ABSI16(r, ALCHEMY_MENU_SPELL_IDS_BUF_ADDR, r->a);
                    DP16(r, 0x22u) = ROM16(0xC45D51u + r->x);
                    DP16(r, 0x24u) = 0x00C4u;
                    r->a = 0x00C4u;
                    r->y = 0x03A5u;
                    soe_nz16(r, r->y);
                    soe_call_rtl(0x8CAF2Bu, r);   /* window_tilemap_buffer_init */
                    soe_call_rtl(0x8C9E03u, r);   /* dialogue_format_and_append_line */
                    continue;
                }
            }
            SOE_AT(0xBABA);
            r->a &= 0xDF00u;
            soe_nz16(r, r->a);
            joypad_button_typematic_repeat_bind(soe_pass(r));
            if ((r->a & 0x0A00u) != 0) {
                SOE_AT(0xBAC9);
                r->a = ABS16(r, RING_MENU_CALLER_CHAR_INDEX_ADDR);
                soe_nz16(r, r->a);
                if (r->a == 0) {
                    SOE_AT(0xBACE);
                    continue;
                }
                SOE_AT(0xBAD1);
                r->a -= 2u;
                ABS16(r, RING_MENU_CALLER_CHAR_INDEX_ADDR) = r->a;
                saved_a = r->a;
                SOE_PUSH(0xBAD6, saved_a);
                saved_x_2 = r->x;
                SOE_PUSH(0xBAD7, saved_x_2);
                saved_y = r->y;
                SOE_PUSH(0xBAD8, saved_y);
                r->a = 3u;
                soe_nz16(r, r->a);
                play_sound_bind(soe_pass(r));
                r->a = saved_a;
                r->x = saved_x_2;
                r->y = saved_y;
                soe_cmp16(r, saved_a, ABS16(r, ALCHEMY_MENU_PAGE_INDEX_ADDR));
                if ((int16_t)(saved_a - ABS16(r, ALCHEMY_MENU_PAGE_INDEX_ADDR)) >= 0) {
                    SOE_AT(0xBAE8);
                    SOE_AT(0xBB9A);
                    continue;
                }
                SOE_AT(0xBAEB);
                DP16(r, 0x28u) = 0x007Fu;
                DP16(r, 0x26u) = 0xA548u;
                DP16(r, 0x2Eu) = 0x0EA4u;
                caller_db = r->db;
                r->a = 0x152Eu;
                r->x = 0xBA61u;
                r->y = 0xBA7Bu;
                soe_mvp(r, 0x7Fu, 0x7Fu);
                r->db = caller_db;
                DP16(r, 0x12u) = 0u;
                RAM16(0x1A540u) = 0u;
                RAM16(0x1A542u) = 0u;
                RAM16(0x1A544u) = 0u;
                RAM16(0x1A546u) = 0u;
                RAM16(0x1A548u) = 0u;
                RAM16(0x1A54Au) = 0u;
                RAM16(0x1A54Cu) = 0u;
                RAM16(0x1A54Eu) = 0u;
                RAM16(0x1A550u) = 0u;
                RAM16(0x1A552u) = 0u;
                RAM16(0x1A554u) = 0u;
                RAM16(0x1A556u) = 0u;
                RAM16(0x1A558u) = 0u;
                r->a = 0u;
                soe_nz16(r, r->a);
                soe_carry(r, false);
                do {
                    SOE_AT_LOOP(0xBB42, r);
                    soe_db_write16(r, WMADDL, (uint16_t)(r->a + 0xA53Cu + (r->p & SOE_C)));
                    r->p |= SOE_M;
                    soe_db_write8(r, WMADDH, 0x7Fu);
                    soe_db_write16(r, 0x4315u, 0x001Au);
                    soe_db_write16(r, 0x4312u, 0xBD70u);
                    soe_db_write8(r, 0x4314u, 0x8Du);
                    soe_db_write16(r, 0x4310u, 0x8008u);
                    soe_db_write8(r, MDMAEN, 2u);
                    soe_set_a8(r, 2u);
                    r->p &= (uint8_t)~SOE_M;
                    soe_carry(r, false);
                    r->a = soe_adc16(r, DP16(r, 0x12u), 0x0110u);
                    DP16(r, 0x12u) = r->a;
                    r->x = 0x8008u;
                    soe_cmp16(r, r->a, 0x1540u);
                } while ((int16_t)(r->a - 0x1540u) < 0);
                SOE_AT(0xBB7A);
                r->x = 0x152Eu;
                soe_nz16(r, r->x);
                vram_dma_upload_tile_block_bind(soe_pass(r));
                soe_call_rtl(0x8CB63Bu, r);   /* wait_for_vblank_with_engine_tick */
                ABS16(r, WINDOW_DESCRIPTOR_1_ADDR + 2u) = 4u;
                ABS16(r, WINDOW_DESCRIPTOR_1_ADDR) = 0u;
                ABS16(r, ALCHEMY_MENU_PAGE_INDEX_ADDR)--;
                ABS16(r, ALCHEMY_MENU_PAGE_INDEX_ADDR)--;
            } else {
                SOE_AT(0xBAC6);
                SOE_AT(0xBB9D);
                if ((r->a & 0x0500u) == 0) {
                    SOE_AT(0xBBA2);
                    SOE_AT(0xBC67);
                    if ((r->a & 0x8000u) == 0) {
                        SOE_AT(0xBCD0);
                        soe_bit_imm(r, r->a, 0x5000u);
                        if ((r->a & 0x5000u) == 0) {
                            SOE_AT(0xBCE6);
                            continue;
                        }
                        break;
                    }
                    SOE_AT(0xBC6C);
                    saved_a_3 = r->a;
                    SOE_PUSH(0xBC6C, saved_a_3);
                    saved_x_4 = r->x;
                    SOE_PUSH(0xBC6D, saved_x_4);
                    saved_y_3 = r->y;
                    SOE_PUSH(0xBC6E, saved_y_3);
                    r->a = 0x0012u;
                    soe_nz16(r, r->a);
                    play_sound_bind(soe_pass(r));
                    r->x = ABS16(r, RING_MENU_CALLER_CHAR_INDEX_ADDR);
                    r->a = ABSI16(r, ALCHEMY_MENU_SPELL_IDS_BUF_ADDR, r->x);
                    r->x = r->a;
                    r->y = saved_y_3;
                    soe_nz16(r, r->x);
                    soe_call_rtl(0x91CCC3u, r);   /* alchemy_ring_find */
                    if (r->p & SOE_C) {
                        SOE_AT(0xBCAD);
                        soe_call_rtl(0x91CC90u, r);   /* alchemy_ring_put */
                        if (!(r->p & SOE_C)) {
                            SOE_AT(0xBCB3);
                            soe_call_rtl(0x8DBDACu, r);   /* alchemy_ring_menu_init_ingredient_anims */
                            ABS16(r, WINDOW_DESCRIPTOR_1_ADDR) = 0u;
                            ABS16(r, WINDOW_DESCRIPTOR_1_ADDR + 2u) = ABS16(r, SAVE_PROMPT_YES_NO_SELECTION_ADDR);
                            r->x = ABS16(r, RING_MENU_CALLER_CHAR_INDEX_ADDR);
                            r->a = ABSI16(r, ALCHEMY_MENU_SPELL_IDS_BUF_ADDR, r->x);
                            r->x = r->a;
                            soe_nz16(r, r->x);
                            soe_call_rts(0x8DBED2u, r);   /* alchemy_menu_ingredient_stock_ratio_formatter */
                        }
                        SOE_AT(0xBCCD);
                        continue;
                    }
                    SOE_AT(0xBC86);
                    soe_call_rtl(0x91CCABu, r);   /* alchemy_ring_take_off */
                    soe_call_rtl(0x8DBDACu, r);   /* alchemy_ring_menu_init_ingredient_anims */
                    ABS16(r, WINDOW_DESCRIPTOR_1_ADDR + 0x12u) |= 8u;
                    ABS16(r, WINDOW_DESCRIPTOR_1_ADDR) = 0u;
                    ABS16(r, WINDOW_DESCRIPTOR_1_ADDR + 2u) = ABS16(r, SAVE_PROMPT_YES_NO_SELECTION_ADDR);
                    r->x = ABS16(r, RING_MENU_CALLER_CHAR_INDEX_ADDR);
                    r->a = ABSI16(r, ALCHEMY_MENU_SPELL_IDS_BUF_ADDR, r->x);
                    r->x = r->a;
                    soe_nz16(r, r->x);
                    soe_call_rts(0x8DBED2u, r);   /* alchemy_menu_ingredient_stock_ratio_formatter */
                    continue;
                }
                SOE_AT(0xBBA5);
                r->x = (uint16_t)(ABS16(r, RING_MENU_CALLER_CHAR_INDEX_ADDR) + 2u);
                r->a = ABSI16(r, ALCHEMY_MENU_SPELL_IDS_BUF_ADDR, r->x);
                soe_nz16(r, r->a);
                if ((int16_t)r->a < 0) {
                    SOE_AT(0xBBAF);
                    continue;
                }
                SOE_AT(0xBBB2);
                saved_a_2 = r->a;
                SOE_PUSH(0xBBB2, saved_a_2);
                saved_x_3 = r->x;
                SOE_PUSH(0xBBB3, saved_x_3);
                saved_y_2 = r->y;
                SOE_PUSH(0xBBB4, saved_y_2);
                r->a = 3u;
                soe_nz16(r, r->a);
                play_sound_bind(soe_pass(r));
                ABS16(r, RING_MENU_CALLER_CHAR_INDEX_ADDR) = saved_x_3;
                soe_carry(r, true);
                r->a = soe_sbc16(r, saved_x_3, 0x0014u);
                r->x = saved_x_3;
                r->y = saved_y_2;
                if ((int16_t)(r->a - ABS16(r, ALCHEMY_MENU_PAGE_INDEX_ADDR)) < 0) {
                    SOE_AT(0xBBCC);
                    SOE_AT(0xBC5D);
                    soe_carry(r, false);
                    r->a = soe_adc16(r, r->a, 0x000Du);
                    ABS16(r, SAVE_PROMPT_YES_NO_SELECTION_ADDR) = r->a;
                    continue;
                }
                SOE_AT(0xBBCF);
                DP16(r, 0x2Eu) = 0x0EA4u;
                DP16(r, 0x28u) = 0x007Fu;
                DP16(r, 0x26u) = 0xA548u;
                caller_db_2 = r->db;
                r->a = 0x152Eu;
                r->x = 0xA562u;
                r->y = 0xA548u;
                soe_mvn(r, 0x7Fu, 0x7Fu);
                r->db = caller_db_2;
                DP16(r, 0x12u) = 0u;
                r->a = 0u;
                soe_nz16(r, r->a);
                soe_carry(r, false);
                do {
                    SOE_AT_LOOP(0xBBEF, r);
                    soe_db_write16(r, WMADDL, (uint16_t)(r->a + 0xA63Eu + (r->p & SOE_C)));
                    r->p |= SOE_M;
                    soe_db_write8(r, WMADDH, 0x7Fu);
                    soe_db_write16(r, 0x4315u, 0x001Au);
                    soe_db_write16(r, 0x4312u, 0xBD70u);
                    soe_db_write8(r, 0x4314u, 0x8Du);
                    soe_db_write16(r, 0x4310u, 0x8008u);
                    soe_db_write8(r, MDMAEN, 2u);
                    soe_set_a8(r, 2u);
                    r->p &= (uint8_t)~SOE_M;
                    soe_carry(r, false);
                    r->a = soe_adc16(r, DP16(r, 0x12u), 0x0110u);
                    DP16(r, 0x12u) = r->a;
                    r->x = 0x8008u;
                    soe_cmp16(r, r->a, 0x1540u);
                } while ((int16_t)(r->a - 0x1540u) < 0);
                SOE_AT(0xBC27);
                r->x = 0x152Eu;
                soe_nz16(r, r->x);
                vram_dma_upload_tile_block_bind(soe_pass(r));
                soe_call_rtl(0x8CB63Bu, r);   /* wait_for_vblank_with_engine_tick */
                ABS16(r, WINDOW_DESCRIPTOR_1_ADDR + 2u) = 0x0079u;
                ABS16(r, WINDOW_DESCRIPTOR_1_ADDR) = 0u;
                ABS16(r, ALCHEMY_MENU_PAGE_INDEX_ADDR)++;
                ABS16(r, ALCHEMY_MENU_PAGE_INDEX_ADDR)++;
            }
            SOE_AT(0xBC44);
            r->x = ABS16(r, RING_MENU_CALLER_CHAR_INDEX_ADDR);
            r->a = ABSI16(r, ALCHEMY_MENU_SPELL_IDS_BUF_ADDR, r->x);
            r->x = r->a;
            soe_nz16(r, r->x);
            soe_call_rtl(0x91CCC3u, r);   /* alchemy_ring_find */
            if (r->p & SOE_C) {
                SOE_AT(0xBC51);
                soe_bit_imm(r, ABS16(r, WINDOW_DESCRIPTOR_1_ADDR + 0x12u), 8u);
                ABS16(r, WINDOW_DESCRIPTOR_1_ADDR + 0x12u) |= 8u;
                r->a = 8u;
                r->p = (uint8_t)((r->p & ~SOE_N) | ((int16_t)r->a < 0 ? SOE_N : 0));
            }
            SOE_AT(0xBC57);
            soe_call_rts(0x8DBED2u, r);   /* alchemy_menu_ingredient_stock_ratio_formatter */
        }
        SOE_AT(0xBCD5);
        saved_a_4 = r->a;
        SOE_PUSH(0xBCD5, saved_a_4);
        saved_x_5 = r->x;
        SOE_PUSH(0xBCD6, saved_x_5);
        saved_y_4 = r->y;
        SOE_PUSH(0xBCD7, saved_y_4);
        r->a = 0x0012u;
        soe_nz16(r, r->a);
        play_sound_bind(soe_pass(r));
        r->a = saved_a_4;
        r->x = saved_x_5;
        r->y = saved_y_4;
        soe_nz16(r, r->a);
        SOE_AT(0xBCE2);
        ABS16(r, ALCHEMY_RING_BROWSE_MODE_ADDR) = 0u;
        return;
    }
    SOE_AT(0xB9DB);
    SOE_AT(0xBCE2);
    ABS16(r, ALCHEMY_RING_BROWSE_MODE_ADDR) = 0u;
}
