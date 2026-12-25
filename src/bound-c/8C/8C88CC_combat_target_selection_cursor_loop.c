/*
 * $8C:88CC combat_target_selection_cursor_loop, RTL, 16-bit A, 16-bit X and Y.
 * Combat target selection cursor loop and VRAM cursor renderer.
 *
 * Interactive targeting cursor loop used during combat, alchemy spell casting, and item usage. Renders targeting arrow
 * cursor sprite, navigates between valid hostile or friendly entity slots, and stores the chosen target in $05AF.
 *
 * Drafted from the asm by tools/c-to-rom/draft.mts; the description is the knowledge entry's (likely).
 */
#include "soe.h"
#include "soe_ram.h"

void anim_record_init_from_script_ref_bind(soe_regs r);   /* $90:817B */
void sprite_tile_vram_dma_enqueue_bind(soe_regs r);   /* $90:CFB8 */
void joypad_acknowledge_or_clear_buttons_bind(soe_regs r);   /* $80:8597 */

SOE_ENTRY_DB(combat_target_selection_cursor_loop, 0x90817B)

SOE_BIND(combat_target_selection_cursor_loop, 0x8C88CC, RTL)
{
    uint16_t saved_y;
    uint8_t caller_db;

    SOE_AT(0x88CC);
    saved_y = r->y;
    ABSI16(r, 0x000Cu, 0x087Au) = 6u;
    r->a = 6u;
    r->x = 0x5732u;
    r->y = 0x087Au;
    soe_nz16(r, r->x);
    anim_record_init_from_script_ref_bind(soe_pass(r));
    RAM16(PALETTE_CYCLE_STEP_2_ADDR) = r->d;
    r->a = 0xA92Bu;
    r->x = 6u;
    soe_nz16(r, r->a);
    sprite_tile_vram_dma_enqueue_bind(soe_pass(r));
    caller_db = r->db;
    r->db = 0x7Eu;
    RAM16(TARGET_REQUEST_MASK_ADDR) &= (uint16_t)~1u;
    RAM16(TARGET_REQUEST_MASK_ADDR) |= 0x0100u;
    r->a = RAM16(TARGET_REQUEST_MASK_ADDR);
    r->y = saved_y;
    r->p = (uint8_t)((r->p & ~SOE_N) | ((int16_t)r->a < 0 ? SOE_N : 0));
    soe_bit_imm(r, r->a, 0x0200u);
    if ((r->a & 0x0200u) != 0) {
        SOE_AT(0x8907);
        soe_call_rtl(0x8C879Bu, r);   /* combat_target_list_build_enemies */
        if (!(r->p & SOE_C)) {
            goto at_8915;
        }
    }
    SOE_AT(0x890D);
    soe_call_rtl(0x8C8719u, r);   /* target_list_builders */
    if (r->p & SOE_C) {
        SOE_AT(0x8913);
        r->db = caller_db;
        soe_nz8(r, caller_db);
        return;
    }
at_8915:
    for (;;) {
        SOE_AT_LOOP(0x8915, r);
        r->a = RAM16(TARGET_REQUEST_MASK_ADDR);
        r->p = (uint8_t)((r->p & ~SOE_N) | ((int16_t)r->a < 0 ? SOE_N : 0));
        soe_bit_imm(r, r->a, 0x0100u);
        if ((r->a & 0x0100u) != 0) {
            SOE_AT(0x891D);
            r->a &= 0xFEFFu;
            RAM16(TARGET_REQUEST_MASK_ADDR) = r->a;
            soe_nz16(r, r->a);
            soe_call_rts(0x8C89DFu, r);   /* dialogue_window_render_speaker_name */
        }
        SOE_AT(0x8926);
        soe_call_rtl(0x8C888Fu, r);   /* render_damage_popup_sprites_to_oam */
        soe_call_rtl(0x8EE4BBu, r);   /* gameplay_frame_hud_physics_and_oam_tick */
        r->a = RAM16(JOYPAD1_HELD_ADDR) & 0xCF00u;
        soe_nz16(r, r->a);
        if (r->a != 0) {
            SOE_AT(0x8936);
            joypad_acknowledge_or_clear_buttons_bind(soe_pass(r));
            r->x = RAM16(TARGET_SELECTION_ACTOR_LIST_PTR_ADDR);
            r->p = (uint8_t)((r->p & ~SOE_N) | ((int16_t)r->x < 0 ? SOE_N : 0));
            if ((r->a & 0x0A00u) == 0) {
                SOE_AT(0x8976);
                if ((r->a & 0x0500u) == 0) {
                    SOE_AT(0x89B6);
                    if ((r->a & 0x4000u) == 0) {
                        SOE_AT(0x89C1);
                        soe_bit_imm(r, r->a, 0x8000u);
                        if ((r->a & 0x8000u) != 0) {
                            break;
                        }
                        SOE_AT(0x89DC);
                    } else {
                        SOE_AT(0x89BB);
                        r->db = caller_db;
                        r->x = 0u;
                        soe_nz16(r, r->x);
                        soe_carry(r, true);
                        return;
                    }
                } else {
                    SOE_AT(0x897B);
                    r->a = RAM16(TARGET_REQUEST_MASK_ADDR);
                    r->p = (uint8_t)((r->p & ~SOE_N) | ((int16_t)r->a < 0 ? SOE_N : 0));
                    soe_bit_imm(r, r->a, 0x0200u);
                    if ((r->a & 0x0200u) == 0) {
                        SOE_AT(0x8986);
                        if ((r->a & 1u) == 0) {
                            SOE_AT(0x898B);
                            r->y = RAM16(r->x);
                            soe_nz16(r, r->y);
                            soe_call_rtl(0x8C8735u, r);   /* target_find_next_valid_enemy_in_chain */
                            if (!(r->p & SOE_C)) {
                                SOE_AT(0x8994);
                                continue;
                            }
                            SOE_AT(0x8997);
                            r->a = RAM16(TARGET_REQUEST_MASK_ADDR);
                            r->p = (uint8_t)((r->p & ~SOE_N) | ((int16_t)r->a < 0 ? SOE_N : 0));
                            soe_bit_imm(r, r->a, 2u);
                            if ((r->a & 2u) == 0) {
                                SOE_AT(0x899F);
                                soe_call_rtl(0x8C879Bu, r);   /* combat_target_list_build_enemies */
                                continue;
                            }
                        }
                        SOE_AT(0x89A6);
                        r->y = 0u;
                        soe_nz16(r, r->y);
                        soe_call_rtl(0x8C8735u, r);   /* target_find_next_valid_enemy_in_chain */
                        soe_bit_imm(r, RAM16(TARGET_REQUEST_MASK_ADDR), 1u);
                        RAM16(TARGET_REQUEST_MASK_ADDR) &= (uint16_t)~1u;
                        r->a = 1u;
                        r->p = (uint8_t)((r->p & ~SOE_N) | ((int16_t)r->a < 0 ? SOE_N : 0));
                    } else {
                        SOE_AT(0x8983);
                    }
                }
            } else {
                SOE_AT(0x8942);
                r->a = RAM16(TARGET_REQUEST_MASK_ADDR);
                r->p = (uint8_t)((r->p & ~SOE_N) | ((int16_t)r->a < 0 ? SOE_N : 0));
                soe_bit_imm(r, r->a, 0x0200u);
                if ((r->a & 0x0200u) == 0) {
                    SOE_AT(0x894A);
                    if ((r->a & 1u) == 0) {
                        SOE_AT(0x894F);
                        r->y = RAM16(r->x);
                        soe_nz16(r, r->y);
                        soe_call_rtl(0x8C8762u, r);   /* target_find_first_valid_enemy_in_chain */
                        if (!(r->p & SOE_C)) {
                            continue;
                        }
                        SOE_AT(0x8958);
                        r->a = RAM16(TARGET_REQUEST_MASK_ADDR);
                        r->p = (uint8_t)((r->p & ~SOE_N) | ((int16_t)r->a < 0 ? SOE_N : 0));
                        soe_bit_imm(r, r->a, 2u);
                        if ((r->a & 2u) == 0) {
                            SOE_AT(0x8960);
                            soe_call_rtl(0x8C879Bu, r);   /* combat_target_list_build_enemies */
                            continue;
                        }
                    }
                    SOE_AT(0x8967);
                    r->y = 0u;
                    soe_nz16(r, r->y);
                    soe_call_rtl(0x8C8762u, r);   /* target_find_first_valid_enemy_in_chain */
                    soe_bit_imm(r, RAM16(TARGET_REQUEST_MASK_ADDR), 1u);
                    RAM16(TARGET_REQUEST_MASK_ADDR) &= (uint16_t)~1u;
                    r->a = 1u;
                    r->p = (uint8_t)((r->p & ~SOE_N) | ((int16_t)r->a < 0 ? SOE_N : 0));
                }
            }
        }
    }
    SOE_AT(0x89C6);
    r->y = RAM16(TARGET_SELECTION_ACTOR_LIST_PTR_ADDR);
    r->x = RAM16(r->y);
    if (r->x == 0) {
        SOE_AT(0x89BB);
        r->db = caller_db;
        r->x = 0u;
        soe_nz16(r, r->x);
        soe_carry(r, true);
        return;
    }
    SOE_AT(0x89CE);
    r->a = RAM16(0x0002u + r->y);
    if (r->a == 0) {
        SOE_AT(0x89D6);
        RAM16(SELECTED_TARGET_ACTOR_ADDR) = r->x;
        r->db = caller_db;
        soe_nz8(r, caller_db);
        soe_carry(r, false);
        return;
    }
    SOE_AT(0x89D3);
    r->x = 0u;
    SOE_AT(0x89D6);
    RAM16(SELECTED_TARGET_ACTOR_ADDR) = r->x;
    r->db = caller_db;
    soe_nz8(r, caller_db);
    soe_carry(r, false);
}
