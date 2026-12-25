/*
 * $8E:9FA8 shop_mode_catalog_loader, RTL, 16-bit A, 16-bit X and Y.
 * Route vendor shop catalogs by mode bitmask and position carousel icons.
 *
 * Routes shop view modes according to configuration bits in `$7E:0E6C` (Standard items, Alchemy ingredients, or
 * Rare/special goods), establishing circular carousel geometry (16px radius, $224^\circ$ arc span) and invoking sprite
 * layout routines `$90:CFF0` and `$90:CCA4`. Full disassembly and clean C reconstruction:
 * `docs/disassembly/ui/shop-mode-selector.md`.
 *
 * Drafted from the asm by tools/c-to-rom/draft.mts; the description is the knowledge entry's (confirmed).
 */
#include "soe.h"
#include "soe_ram.h"

void anim_record_init_from_script_ref_bind(soe_regs r);   /* $90:817B */
void vram_dma_upload_tile_block_bind(soe_regs r);   /* $80:8650 */
void palette_staging_buffer_flags_clear_direct_bind(soe_regs r);   /* $90:CCEC */

SOE_ENTRY_DB(shop_mode_catalog_loader, 0x90817B, 0x8CAC8A, 0x8CAF2B, 0x8C9E03, 0x90D020, 0x8EAEBC, 0x8EB0CF, 0x8CAFE6, 0x8EB232, 0x8CADE5)

SOE_BIND(shop_mode_catalog_loader, 0x8E9FA8, RTL)
{
    uint16_t saved_y;
    uint16_t stack;
    uint16_t stacked;
    uint16_t pulled;
    uint16_t pulled_2;
    uint16_t saved_y_2;
    uint16_t saved_x;
    uint16_t stacked_2;
    uint16_t pulled_3;
    uint16_t pulled_4;
    uint16_t pulled_5;
    uint16_t stacked_3;
    uint16_t pulled_6;

    SOE_AT(0x9FA8);
    r->a = ABS16(r, SHOP_MODE_CONFIG_MASK_ADDR);
    r->p = (uint8_t)((r->p & ~SOE_N) | ((int16_t)r->a < 0 ? SOE_N : 0));
    soe_bit_imm(r, r->a, 4u);
    if ((r->a & 4u) == 0) {
        goto at_9FB6;
    }
    SOE_AT(0x9FB0);
    soe_call_rtl(0x8E9BC1u, r);   /* shop_load_catalog */
    goto at_9FC5;
at_9FB6:
    SOE_AT(0x9FB6);
    soe_bit_imm(r, r->a, 8u);
    if ((r->a & 8u) == 0) {
        goto at_9FC1;
    }
    SOE_AT(0x9FBB);
    soe_call_rtl(0x8E9C28u, r);   /* shop_menu_load_armor_catalog_items */
    goto at_9FC5;
at_9FC1:
    SOE_AT(0x9FC1);
    soe_call_rtl(0x8E9BF4u, r);   /* shop_menu_load_item_catalog_items */
at_9FC5:
    SOE_AT(0x9FC5);
    DP16(r, 0x02u) = 0x0010u;
    DP16(r, 0x04u) = 0x00E0u;
    r->a = 0x00E0u;
    soe_nz16(r, r->a);
    soe_call_rtl(0x90CFF0u, r);   /* dim_cgram_palette_buffer_by_half */
    soe_call_rtl(0x90CCA4u, r);   /* palette_staging_cache_flags_clear */
    ABS16(r, RING_MENU_STATUS_FLAGS_ADDR) &= (uint16_t)~0x0030u;
    r->a = 0xAACBu;
    soe_nz16(r, r->a);
    soe_call_rtl(0x90CEEDu, r);   /* sprite_vram_3slot_cache_alloc */
    ABS16(r, MODE7_SPRITE_CACHE_SLOT_1_ADDR) = r->a;
    r->a = 0xAAEBu;
    soe_nz16(r, r->a);
    soe_call_rtl(0x90CEEDu, r);   /* sprite_vram_3slot_cache_alloc */
    ABS16(r, MODE7_SPRITE_CACHE_SLOT_0_ADDR) = r->a;
    r->x = 0x56EAu;
    r->y = 0x0DDBu;
    soe_nz16(r, r->x);
    anim_record_init_from_script_ref_bind(soe_pass(r));
    r->x = 0x56E6u;
    r->y = 0x0DEBu;
    soe_nz16(r, r->x);
    anim_record_init_from_script_ref_bind(soe_pass(r));
    ABS16(r, WINDOW_DESCRIPTOR_3_ADDR + 0x0Au) = 0u;
    ABS16(r, WINDOW_DESCRIPTOR_3_ADDR + 0x0Cu) = 0u;
    ABS16(r, WINDOW_DESCRIPTOR_3_ADDR + 4u) = 4u;
    ABS16(r, WINDOW_DESCRIPTOR_3_ADDR + 6u) = 1u;
    ABS16(r, WINDOW_DESCRIPTOR_3_ADDR + 8u) = 0u;
    ABS16(r, WINDOW_DESCRIPTOR_3_ADDR + 0x16u) = 0x000Du;
    ABS16(r, WINDOW_DESCRIPTOR_3_ADDR + 0x14u) = 0x0014u;
    ABS16(r, WINDOW_DESCRIPTOR_3_ADDR + 0x1Cu) = 8u;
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
    soe_call_rtl(0x8CAF2Bu, r);   /* window_tilemap_buffer_init */
    r->x = RAM16(AMMO_RESERVED_2348_ADDR) & 0x00FFu;
    SOE_LOAD(0xA06B, r->x);
    DP16(r, 0x02u) = ABSI16(r, CURRENCY_TALONS_ADDR, r->x);
    DP16(r, 0x04u) = ABSI16(r, CURRENCY_TALONS_ADDR + 2u, r->x) & 0x00FFu;
    DP16(r, 0x22u) = 0x2FF4u;
    DP16(r, 0x24u) = 0x007Eu;
    r->a = 0x007Eu;
    soe_nz16(r, r->a);
    soe_call_rtl(0x80B21Fu, r);   /* format_32bit_integer_to_decimal_ascii */
    r->y = 0x03DDu;
    soe_nz16(r, r->y);
    soe_call_rtl(0x8C9E03u, r);   /* dialogue_format_and_append_line */
at_A0DE:
    SOE_AT_LOOP(0xA0DE, r);
    ABS16(r, RING_MENU_CURSOR_SECTOR_ADDR) = 0xFFFFu;
    r->x = ABS16(r, RING_MENU_CALLER_ACTOR_ADDR);
    SOE_LOAD(0xA0E4, r->x);
    ABS16(r, CAMERA_SECONDARY_ACTOR_PTR_ADDR) = r->x;
    ABS16(r, RING_MENU_ORIGIN_X_ADDR) = RAM16(0x001Au + r->x);
    soe_carry(r, true);
    r->a = soe_sbc16(r, RAM16(0x001Cu + r->x), 0x000Du);
    ABS16(r, RING_MENU_ORIGIN_Y_ADDR) = r->a;
    soe_cmp16(r, r->x, 0x4E89u);
    if (r->x == 0x4E89u) {
        goto at_A10A;
    }
    SOE_AT(0xA105);
    soe_cmp16(r, r->x, 0x4F37u);
    if (r->x == 0x4F37u) {
        goto at_A10A;
    }
    SOE_AT(0xA111);
    r->y = 0u;
    goto at_A114;
at_A10A:
    SOE_AT(0xA10A);
    r->y = RAM16(0x0090u + r->x);
at_A114:
    SOE_AT(0xA114);
    DP16(r, 0x14u) = r->y;
    saved_y = r->y;
    SOE_PUSH(0xA116, saved_y);
    stack = soe_s(0x8EA117u);
    ABS16(r, RING_MENU_SAVED_STACK_PTR_ADDR) = stack;
    r->a = stack;
    soe_nz16(r, r->a);
at_A11B:
    SOE_AT_LOOP(0xA11B, r);
    r->y += 2u;
    r->x = LONG16(SOE_DPPTR(r, 0x97u) + r->y);
    SOE_LOAD(0xA11F, r->x);
    ABS16(r, RING_MENU_CATEGORY_INDEX_ADDR) = ROM16(0x8E9968u + r->x);
    r->a = ROM16(0x8E9920u + r->x);
    DP16(r, 0x95u) = r->a;
    r->x = r->a;
    SOE_LOAD(0xA12D, r->x);
    r->a = ABSI16(r, DIRECT_PAGE_BLOCK_ADDR, r->x);
    soe_nz16(r, r->a);
    if (r->a != 0) {
        goto at_A155;
    }
    SOE_AT(0xA133);
    r->a = (uint16_t)(LONG16(SOE_DPPTR(r, 0x97u)) << 1);
    DP16(r, 0x12u) = r->a;
    r->y = (uint16_t)(saved_y + 2u);
    if (r->y != DP16(r, 0x12u)) {
        goto at_A142;
    }
    SOE_AT(0xA13F);
    r->y = 0u;
at_A142:
    SOE_AT(0xA142);
    saved_y = r->y;
    SOE_PUSH(0xA142, saved_y);
    soe_cmp16(r, r->y, 0x0014u);
    if (r->y != 0x0014u) {
        goto at_A11B;
    }
    SOE_AT(0xA148);
    r->y = saved_y;
    soe_nz16(r, r->y);
    soe_call_rtl(0x90D020u, r);   /* load_up_to_7_tile_families_from_map_palette */
    soe_call_rtl(0x90CC69u, r);   /* entities_sync_palette_slots_and_refresh_chr */
    ABS16(r, CAMERA_SECONDARY_ACTOR_PTR_ADDR) = 0u;
    return;
at_A155:
    SOE_AT(0xA155);
    soe_call_rtl(0x8EAEBCu, r);   /* ring_menu_load_category_icons */
    soe_call_rtl(0x8EB0CFu, r);   /* mode7_flight_descent_step */
    ABS16(r, WINDOW_DESCRIPTOR_0_ADDR + 0x16u) = 2u;
    ABS16(r, WINDOW_DESCRIPTOR_0_ADDR + 0x14u) = 2u;
    ABS16(r, WINDOW_DESCRIPTOR_0_ADDR + 0x1Cu) = 0x001Cu;
    ABS16(r, WINDOW_DESCRIPTOR_0_ADDR + 0x1Eu) = 2u;
    ABS16(r, WINDOW_DESCRIPTOR_0_ADDR + 0x20u) = 0x0010u;
    ABS16(r, WINDOW_DESCRIPTOR_0_ADDR + 0x24u) = 0u;
    ABS16(r, WINDOW_DESCRIPTOR_0_ADDR + 0x28u) = 0u;
    r->a = ABS16(r, GAME_BOOT_SIGNATURE_ADDR);
    ABS16(r, WINDOW_DESCRIPTOR_0_ADDR + 0x26u) = r->a;
    ABS16(r, WINDOW_DESCRIPTOR_0_ADDR + 0x2Au) = 0u;
    r->y = 0x034Du;
    soe_nz16(r, r->y);
    soe_call_rtl(0x8CAC8Au, r);   /* window_open_setup */
    ABS16(r, WINDOW_DESCRIPTOR_0_ADDR + 4u) = 4u;
    ABS16(r, WINDOW_DESCRIPTOR_0_ADDR + 0x0Au) = 4u;
    ABS16(r, WINDOW_DESCRIPTOR_0_ADDR + 0x0Cu) = 2u;
    ABS16(r, WINDOW_DESCRIPTOR_0_ADDR + 6u) = 1u;
    ABS16(r, WINDOW_DESCRIPTOR_0_ADDR + 8u) = 0u;
    r->a = ABS16(r, RING_MENU_CATEGORY_INDEX_ADDR);
    r->p = (uint8_t)((r->p & ~SOE_N) | ((int16_t)r->a < 0 ? SOE_N : 0));
    soe_bit_imm(r, r->a, 1u);
    if ((r->a & 1u) == 0) {
        goto at_A201;
    }
    SOE_AT(0xA1BD);
    DP16(r, 0x02u) = 0x001Cu;
    DP16(r, 0x04u) = 2u;
    DP16(r, 0x06u) = 2u;
    DP16(r, 0x08u) = 2u;
    r->a = 2u;
    soe_nz16(r, r->a);
    soe_call_rtl(0x8CAFE6u, r);   /* mode7_stream_dialogue_window_rows */
    DP16(r, 0x2Eu) = 0x085Cu;
    DP16(r, 0x26u) = 0xC8B8u;
    DP16(r, 0x28u) = 0x007Fu;
    r->a = 0x007Fu;
    r->x = 4u;
    soe_nz16(r, r->x);
    vram_dma_upload_tile_block_bind(soe_pass(r));
    DP16(r, 0x2Eu) = 0x087Cu;
    DP16(r, 0x26u) = 0xC8F8u;
    DP16(r, 0x28u) = 0x007Fu;
    r->a = 0x007Fu;
    r->x = 4u;
    soe_nz16(r, r->x);
    vram_dma_upload_tile_block_bind(soe_pass(r));
at_A201:
    SOE_AT_LOOP(0xA201, r);
    DP16(r, 0x4Cu) = ABS16(r, RING_MENU_CALLER_ACTOR_ADDR);
    stacked = soe_stack16(0x8EA206u);
    r->y = (uint16_t)(stacked + 2u);
    r->a = LONG16(SOE_DPPTR(r, 0x97u) + r->y);
    r->x = r->a;
    SOE_LOAD(0xA20D, r->x);
    soe_nz16(r, r->x);
    soe_call_rts(0x8E0000u | LONG16(0x8E0000u | (0x9944u + r->x)), r);
    soe_bit_imm(r, r->a, 1u);
    if ((r->a & 1u) == 0) {
        goto at_A255;
    }
    SOE_AT(0xA216);
    soe_call_rtl(0x8EB19Bu, r);   /* mode7_vehicle_landing_touchdown_stepper */
at_A21A:
    SOE_AT_LOOP(0xA21A, r);
    DP16(r, 0x12u) = (uint16_t)(LONG16(SOE_DPPTR(r, 0x97u)) << 1);
    pulled = soe_pull16(0x8EA21Fu);
    r->a = (uint16_t)(pulled + 2u);
    if (r->a != DP16(r, 0x12u)) {
        goto at_A229;
    }
    SOE_AT(0xA226);
    r->a = 0u;
at_A229:
    SOE_AT(0xA229);
    saved_y = r->a;
    SOE_PUSH(0xA229, saved_y);
    soe_carry(r, false);
    r->a = soe_adc16(r, r->a, DP16(r, 0x97u));
    r->x = r->a;
    SOE_LOAD(0xA22D, r->x);
    r->x = LONG16(0x8E0002u + r->x);
    SOE_LOAD(0xA232, r->x);
    ABS16(r, RING_MENU_CATEGORY_INDEX_ADDR) = ROM16(0x8E9968u + r->x);
    r->a = ROM16(0x8E9920u + r->x);
    DP16(r, 0x95u) = r->a;
    r->y = r->a;
    SOE_LOAD(0xA240, r->y);
    r->a = ABSI16(r, DIRECT_PAGE_BLOCK_ADDR, r->y);
    soe_nz16(r, r->a);
    if (r->a == 0) {
        goto at_A21A;
    }
    SOE_AT(0xA246);
    palette_staging_buffer_flags_clear_direct_bind(soe_pass(r));
    soe_call_rtl(0x8EAEBCu, r);   /* ring_menu_load_category_icons */
    soe_call_rtl(0x8EB0CFu, r);   /* mode7_flight_descent_step */
    goto at_A201;
at_A255:
    SOE_AT(0xA255);
    soe_bit_imm(r, r->a, 2u);
    if ((r->a & 2u) == 0) {
        goto at_A298;
    }
    SOE_AT(0xA25A);
    soe_call_rtl(0x8EB1DAu, r);   /* mode7_flight_ascent_step */
at_A25E:
    SOE_AT_LOOP(0xA25E, r);
    DP16(r, 0x12u) = LONG16(SOE_DPPTR(r, 0x97u));
    pulled_2 = soe_pull16(0x8EA262u);
    r->a = (uint16_t)(pulled_2 - 2u);
    if ((int16_t)r->a >= 0) {
        goto at_A26C;
    }
    SOE_AT(0xA267);
    r->a = (uint16_t)((DP16(r, 0x12u) << 1) - 2u);
at_A26C:
    SOE_AT(0xA26C);
    saved_y = r->a;
    SOE_PUSH(0xA26C, saved_y);
    soe_carry(r, false);
    r->a = soe_adc16(r, r->a, DP16(r, 0x97u));
    r->x = r->a;
    SOE_LOAD(0xA270, r->x);
    r->x = LONG16(0x8E0002u + r->x);
    SOE_LOAD(0xA275, r->x);
    ABS16(r, RING_MENU_CATEGORY_INDEX_ADDR) = ROM16(0x8E9968u + r->x);
    r->a = ROM16(0x8E9920u + r->x);
    DP16(r, 0x95u) = r->a;
    r->y = r->a;
    SOE_LOAD(0xA283, r->y);
    r->a = ABSI16(r, DIRECT_PAGE_BLOCK_ADDR, r->y);
    soe_nz16(r, r->a);
    if (r->a == 0) {
        goto at_A25E;
    }
    SOE_AT(0xA289);
    palette_staging_buffer_flags_clear_direct_bind(soe_pass(r));
    soe_call_rtl(0x8EAEBCu, r);   /* ring_menu_load_category_icons */
    soe_call_rtl(0x8EB232u, r);   /* mode7_flight_cockpit_hud_and_projection_step */
    goto at_A201;
at_A298:
    SOE_AT(0xA298);
    if ((r->a & 0x0080u) == 0) {
        goto at_A2CA;
    }
    SOE_AT(0xA29D);
    r->y = DP16(r, 0x95u);
    soe_nz16(r, r->y);
    palette_staging_buffer_flags_clear_direct_bind(soe_pass(r));
    r->a = ABS16(r, RING_MENU_CATEGORY_INDEX_ADDR);
    r->p = (uint8_t)((r->p & ~SOE_N) | ((int16_t)r->a < 0 ? SOE_N : 0));
    soe_bit_imm(r, r->a, 1u);
    if ((r->a & 1u) == 0) {
        goto at_A2BF;
    }
    SOE_AT(0xA2AB);
    r->a = 0xAACBu;
    soe_nz16(r, r->a);
    soe_call_rtl(0x90CEEDu, r);   /* sprite_vram_3slot_cache_alloc */
    ABS16(r, MODE7_SPRITE_CACHE_SLOT_1_ADDR) = r->a;
    r->a = 0xAAEBu;
    soe_nz16(r, r->a);
    soe_call_rtl(0x90CEEDu, r);   /* sprite_vram_3slot_cache_alloc */
    ABS16(r, MODE7_SPRITE_CACHE_SLOT_0_ADDR) = r->a;
at_A2BF:
    SOE_AT(0xA2BF);
    soe_call_rtl(0x8EAEBCu, r);   /* ring_menu_load_category_icons */
    soe_call_rtl(0x8EB232u, r);   /* mode7_flight_cockpit_hud_and_projection_step */
    goto at_A201;
at_A2CA:
    SOE_AT(0xA2CA);
    soe_bit_imm(r, r->a, 4u);
    if ((r->a & 4u) == 0) {
        goto at_A2DE;
    }
    SOE_AT(0xA2CF);
    palette_staging_buffer_flags_clear_direct_bind(soe_pass(r));
    soe_call_rtl(0x8EAEBCu, r);   /* ring_menu_load_category_icons */
    soe_call_rtl(0x8EB232u, r);   /* mode7_flight_cockpit_hud_and_projection_step */
    goto at_A201;
at_A2DE:
    SOE_AT(0xA2DE);
    if ((r->a & 8u) == 0) {
        goto at_A329;
    }
    SOE_AT(0xA2E3);
    ABS16(r, RING_MENU_DEPTH_ADDR)++;
    saved_y_2 = r->y;
    SOE_PUSH(0xA2E6, saved_y_2);
    saved_x = r->x;
    SOE_PUSH(0xA2E7, saved_x);
    soe_nz16(r, ABS16(r, RING_MENU_DEPTH_ADDR));
at_A2E8:
    SOE_AT_LOOP(0xA2E8, r);
    r->a = (uint16_t)(LONG16(SOE_DPPTR(r, 0x97u)) << 1);
    DP16(r, 0x12u) = r->a;
    soe_cmp16(r, r->x, DP16(r, 0x12u));
    if ((int16_t)(r->x - DP16(r, 0x12u)) < 0) {
        goto at_A2F4;
    }
    SOE_AT(0xA2F1);
    soe_call_rtl(0x8EAD67u, r);   /* ring_close */
    return;
at_A2F4:
    SOE_AT(0xA2F4);
    soe_carry(r, false);
    r->a = soe_adc16(r, r->x, DP16(r, 0x97u));
    r->x = r->a;
    SOE_LOAD(0xA2F8, r->x);
    r->x = LONG16(0x8E0002u + r->x);
    SOE_LOAD(0xA2FD, r->x);
    ABS16(r, RING_MENU_CATEGORY_INDEX_ADDR) = ROM16(0x8E9968u + r->x);
    r->a = ROM16(0x8E9920u + r->x);
    DP16(r, 0x95u) = r->a;
    r->x = r->a;
    SOE_LOAD(0xA30B, r->x);
    r->a = ABSI16(r, DIRECT_PAGE_BLOCK_ADDR, r->x);
    soe_nz16(r, r->a);
    if (r->a != 0) {
        goto at_A31A;
    }
    SOE_AT(0xA311);
    stacked_2 = soe_stack16(0x8EA311u);
    r->a = (uint16_t)(stacked_2 + 2u);
    SOE_PUSH(0xA315, r->a);
    r->x = r->a;
    soe_nz16(r, r->x);
    goto at_A2E8;
at_A31A:
    SOE_AT(0xA31A);
    palette_staging_buffer_flags_clear_direct_bind(soe_pass(r));
    soe_call_rtl(0x8EAEBCu, r);   /* ring_menu_load_category_icons */
    soe_call_rtl(0x8EB232u, r);   /* mode7_flight_cockpit_hud_and_projection_step */
    goto at_A201;
at_A329:
    SOE_AT(0xA329);
    if ((r->a & 0x0020u) == 0) {
        goto at_A367;
    }
    SOE_AT(0xA32E);
    ABS16(r, RING_MENU_DEPTH_ADDR) = 0u;
    r->a = ABS16(r, RING_MENU_SAVED_STACK_PTR_ADDR);
    soe_tcs(0x8EA334u, r);
    pulled_3 = soe_pull16(0x8EA335u);
    r->x = ABS16(r, RING_MENU_CALLER_ACTOR_ADDR);
    SOE_LOAD(0xA336, r->x);
    RAM16(0x0090u + r->x) = pulled_3;
    r->a = pulled_3;
    soe_nz16(r, r->x);
    palette_staging_buffer_flags_clear_direct_bind(soe_pass(r));
    r->a = ABS16(r, RING_MENU_CALLER_ACTOR_ADDR);
    soe_cmp16(r, r->a, 0x4E89u);
    if (r->a == 0x4E89u) {
        goto at_A359;
    }
    SOE_AT(0xA349);
    ABS16(r, RING_MENU_CALLER_ACTOR_ADDR) = 0x4E89u;
    DP16(r, 0x97u) = 0x998Cu;
    r->a = 0x998Cu;
    soe_nz16(r, r->a);
    goto at_A364;
at_A359:
    SOE_AT(0xA359);
    DP16(r, 0x97u) = 0x9998u;
    ABS16(r, RING_MENU_CALLER_ACTOR_ADDR) = 0x4F37u;
    r->a = 0x4F37u;
    soe_nz16(r, r->a);
at_A364:
    SOE_AT(0xA364);
    goto at_A0DE;
at_A367:
    SOE_AT(0xA367);
    r->a = ABS16(r, RING_MENU_DEPTH_ADDR);
    soe_nz16(r, r->a);
    if (r->a == 0) {
        goto at_A39E;
    }
    SOE_AT(0xA36C);
    soe_call_rtl(0x8EB19Bu, r);   /* mode7_vehicle_landing_touchdown_stepper */
    ABS16(r, RING_MENU_DEPTH_ADDR)--;
    pulled_4 = soe_pull16(0x8EA373u);
    pulled_5 = soe_pull16(0x8EA374u);
    DP16(r, 0x97u) = pulled_5;
    stacked_3 = soe_stack16(0x8EA377u);
    soe_carry(r, false);
    r->a = soe_adc16(r, stacked_3, DP16(r, 0x97u));
    r->x = r->a;
    SOE_LOAD(0xA37C, r->x);
    r->x = LONG16(0x8E0002u + r->x);
    SOE_LOAD(0xA381, r->x);
    ABS16(r, RING_MENU_CATEGORY_INDEX_ADDR) = ROM16(0x8E9968u + r->x);
    r->a = ROM16(0x8E9920u + r->x);
    DP16(r, 0x95u) = r->a;
    soe_nz16(r, r->a);
    palette_staging_buffer_flags_clear_direct_bind(soe_pass(r));
    soe_call_rtl(0x8EAEBCu, r);   /* ring_menu_load_category_icons */
    soe_call_rtl(0x8EB232u, r);   /* mode7_flight_cockpit_hud_and_projection_step */
    goto at_A201;
at_A39E:
    SOE_AT(0xA39E);
    soe_call_rtl(0x8EB1DAu, r);   /* mode7_flight_ascent_step */
    DP16(r, 0x02u) = 0x0010u;
    DP16(r, 0x04u) = 0x00E0u;
    r->a = 0x00E0u;
    soe_nz16(r, r->a);
    soe_call_rtl(0x90D020u, r);   /* load_up_to_7_tile_families_from_map_palette */
    soe_call_rtl(0x90CC69u, r);   /* entities_sync_palette_slots_and_refresh_chr */
    ABS16(r, CAMERA_SECONDARY_ACTOR_PTR_ADDR) = 0u;
    r->y = 0x034Du;
    soe_nz16(r, r->y);
    soe_call_rtl(0x8CADE5u, r);   /* cutscene_camera_zoom_and_dialog_anchor_step */
    soe_bit_imm(r, ABS16(r, RING_MENU_CATEGORY_INDEX_ADDR), 1u);
    ABS16(r, RING_MENU_CATEGORY_INDEX_ADDR) &= (uint16_t)~1u;
    r->a = 1u;
    if (r->p & SOE_Z) {
        goto at_A3CD;
    }
    SOE_AT(0xA3C6);
    r->y = 0x03DDu;
    soe_nz16(r, r->y);
    soe_call_rtl(0x8CADE5u, r);   /* cutscene_camera_zoom_and_dialog_anchor_step */
at_A3CD:
    SOE_AT(0xA3CD);
    pulled_6 = soe_pull16(0x8EA3CDu);
    r->x = DP16(r, 0x97u);
    r->a = pulled_6;
    soe_cmp16(r, r->x, 0x998Cu);
    if (r->x == 0x998Cu) {
        goto at_A3DA;
    }
    SOE_AT(0xA3D5);
    soe_cmp16(r, r->x, 0x9998u);
    if (r->x != 0x9998u) {
        goto at_A3E1;
    }
at_A3DA:
    SOE_AT(0xA3DA);
    r->x = ABS16(r, RING_MENU_CALLER_ACTOR_ADDR);
    SOE_LOAD(0xA3DA, r->x);
    RAM16(0x0090u + r->x) = r->a;
    soe_nz16(r, r->x);
at_A3E1:
    SOE_AT(0xA3E1);
    ABS16(r, MODE7_CAMERA_TARGET_OFFSET_X_ADDR) = 0u;
    ABS16(r, MODE7_CAMERA_TARGET_OFFSET_Y_ADDR) = 0u;
    DP16(r, 0x95u) = 0u;
}
