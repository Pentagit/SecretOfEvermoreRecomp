/*
 * $8E:E124 field_cutscene_freeze_init_and_entities_deactivate, RTL, 16-bit A, 16-bit X and Y.
 * Cutscene freeze initializer and entity slots deactivator.
 *
 * The game over: runs when $143C names a dead Boy (PLAYER_DAMAGE_REACTION_ACTOR), fades to black, lays the two down,
 * shows "Sadly, ... never came back" and resets the game (`$8E:E3C3`), unless `$22EA` bit `$40` is set. Disables
 * execution for all 16 entity slots, pauses dialog queues, saves palette buffers, and suspends standard field gameplay.
 *
 * Drafted from the asm by tools/c-to-rom/draft.mts; the description is the knowledge entry's (likely).
 */
#include "soe.h"
#include "soe_ram.h"

#define CGADSUB     0x2131u
#define CGWSEL      0x2130u
#define TM          0x212Cu
#define TMW         0x212Eu
#define TS          0x212Du
#define TSW         0x212Fu

void field_cutscene_dialogue_sound_cleanup_bind(soe_regs r);   /* $8F:89A3 */
void cutscene_pause_activate_bind(soe_regs r);   /* $8C:C543 */
void strcpy_24bit_pointers_bind(soe_regs r);   /* $80:B149 */
void cgram_palette_dma_enqueue_or_immediate_bind(soe_regs r);   /* $80:85FA */
void anim_start_record_bind(soe_regs r);   /* $90:8124 */

SOE_ENTRY_DB(field_cutscene_freeze_init_and_entities_deactivate, 0x8F89A3, 0x90D34C, 0x8085FA, 0x8EE41E, 0x8CAC8A, 0x8C9E03, 0x8084C9)

SOE_BIND(field_cutscene_freeze_init_and_entities_deactivate, 0x8EE124, RTL)
{
    uint8_t caller_db;
    uint16_t saved_a;
    uint8_t caller_db_2;
    uint16_t saved_a_2;

    SOE_AT(0xE124);
    ABS16(r, PLAYER_DAMAGE_REACTION_ACTOR_ADDR) = 0xFFFFu;
    r->a = ABS16(r, JOYPAD1_TRIGGERED_ADDR);
    soe_nz16(r, r->a);
    if (r->a == 0) {
        SOE_AT(0xE120);
        soe_call_rtl(0x8084C9u, r);   /* fatal_reset_recovery_handler */
        return;
    }
    SOE_AT(0xE12F);
    soe_bit_imm(r, r->a, 0x0080u);
    if ((r->a & 0x0080u) != 0) {
        SOE_AT(0xE120);
        soe_call_rtl(0x8084C9u, r);   /* fatal_reset_recovery_handler */
        return;
    }
    SOE_AT(0xE134);
    caller_db = r->db;
    r->db = 0x7Eu;
    RAM16(ANIM_ALCHEMY_SLOTS_BASE_ADDR + 0x14u) = 0u;
    RAM16(ANIM_ALCHEMY_SLOTS_BASE_ADDR + 0x54u) = 0u;
    RAM16(ANIM_ALCHEMY_SLOTS_BASE_ADDR + 0x94u) = 0u;
    RAM16(ANIM_ALCHEMY_SLOTS_BASE_ADDR + 0xD4u) = 0u;
    RAM16(ANIM_ALCHEMY_SLOTS_BASE_ADDR + 0x0114u) = 0u;
    RAM16(ANIM_ALCHEMY_SLOTS_BASE_ADDR + 0x0154u) = 0u;
    RAM16(ANIM_ALCHEMY_SLOTS_BASE_ADDR + 0x0194u) = 0u;
    RAM16(ANIM_ALCHEMY_SLOTS_BASE_ADDR + 0x01D4u) = 0u;
    RAM16(PROJ_ALCHEMY_SLOTS_BASE_ADDR + 0x14u) = 0u;
    RAM16(PROJ_ALCHEMY_SLOTS_BASE_ADDR + 0x8Au) = 0u;
    RAM16(PROJ_ALCHEMY_SLOTS_BASE_ADDR + 0x0100u) = 0u;
    RAM16(PROJ_ALCHEMY_SLOTS_BASE_ADDR + 0x0176u) = 0u;
    RAM16(PROJ_ALCHEMY_SLOTS_BASE_ADDR + 0x01ECu) = 0u;
    RAM16(PROJ_ALCHEMY_SLOTS_BASE_ADDR + 0x0262u) = 0u;
    RAM16(PROJ_ALCHEMY_SLOTS_BASE_ADDR + 0x02D8u) = 0u;
    RAM16(PROJ_ALCHEMY_SLOTS_BASE_ADDR + 0x034Eu) = 0u;
    r->db = caller_db;
    r->a = ABS16(r, HUD_DIRTY_UPDATE_FLAGS_ADDR) & 0xFFFEu;
    ABS16(r, HUD_DIRTY_UPDATE_FLAGS_ADDR) = r->a;
    soe_nz16(r, r->a);
    field_cutscene_dialogue_sound_cleanup_bind(soe_pass(r));
    soe_call_rtl(0x8CC4F6u, r);   /* cutscene_dialogue_queue_reset */
    cutscene_pause_activate_bind(soe_pass(r));
    r->p |= SOE_M;
    soe_set_a8(r, RAM8(DOG_NAMED_FLAG_ADDR));
    r->p &= (uint8_t)~SOE_M;
    if ((SOE_A8(r) & 1u) == 0) {
        SOE_AT(0xE18C);
        DP16(r, 0x22u) = 0x2234u;
        DP16(r, 0x24u) = 0x007Eu;
        DP16(r, 0x26u) = 0xE3E9u;
        DP16(r, 0x28u) = 0x008Eu;
        r->a = 0x008Eu;
        soe_nz16(r, r->a);
        strcpy_24bit_pointers_bind(soe_pass(r));
    }
    SOE_AT(0xE1A4);
    r->x = 0x01FEu;
    soe_nz16(r, r->x);
    do {
        SOE_AT_LOOP(0xE1A7, r);
        r->a = RAM16(SPRITE_CGRAM_SHADOW_ADDR + r->x);
        RAM16(0x1B400u + r->x) = r->a;
        r->x -= 2u;
        soe_nz16(r, r->x);
    } while ((int16_t)r->x >= 0);
    SOE_AT(0xE1B3);
    r->p |= SOE_M;
    DP8(r, 0x9Bu) = 0xF8u;
    soe_set_a8(r, 0xF8u);
    r->p &= (uint8_t)~SOE_M;
    saved_a = 0x0100u;
    r->a = 0x0100u;
    soe_nz16(r, r->a);
    for (;;) {
        SOE_AT_LOOP(0xE1BF, r);
        soe_carry(r, true);
        r->a = soe_sbc16(r, saved_a, 8u);
        if (r->p & SOE_N) {
            break;
        }
        SOE_AT(0xE1C6);
        DP16(r, 0x12u) = r->a;
        DP16(r, 0x14u) = 0x0010u;
        DP16(r, 0x26u) = 0x8000u;
        DP16(r, 0x28u) = 0x0080u;
        DP16(r, 0x2Au) = 0xB420u;
        DP16(r, 0x2Cu) = 0x007Fu;
        DP16(r, 0x2Eu) = 0x61A7u;
        DP16(r, 0x30u) = 0x007Eu;
        r->a = 0x007Eu;
        soe_nz16(r, r->a);
        do {
            SOE_AT_LOOP(0xE1EB, r);
            soe_call_rtl(0x90D34Cu, r);   /* memory_block_copy_indirect_words */
            DP16(r, 0x2Eu) += 0x0020u;
            soe_carry(r, false);
            r->a = soe_adc16(r, DP16(r, 0x2Au), 0x0020u);
            DP16(r, 0x2Au) = r->a;
            soe_cmp16(r, r->a, 0xB5C0u);
        } while ((int16_t)(r->a - 0xB5C0u) < 0);
        SOE_AT(0xE204);
        saved_a = DP16(r, 0x12u);
        SOE_PUSH(0xE206, saved_a);
        DP16(r, 0x26u) = 0x61A7u;
        DP16(r, 0x28u) = 0x007Eu;
        DP16(r, 0x2Eu) = 0x0010u;
        DP16(r, 0x30u) = 0u;
        r->a = 0u;
        r->x = 0x01A0u;
        soe_nz16(r, r->x);
        cgram_palette_dma_enqueue_or_immediate_bind(soe_pass(r));
        soe_call_rtl(0x8EE41Eu, r);   /* per_frame_field_tick */
    }
    SOE_AT(0xE228);
    r->p |= SOE_M;
    soe_db_write8(r, TM, 0x14u);
    ABS8(r, MAP_TM_MIRROR_ADDR) = 0x14u;
    soe_db_write8(r, TS, 0u);
    ABS8(r, MAP_TS_MIRROR_ADDR) = 0x14u;
    soe_db_write8(r, TMW, 0u);
    soe_db_write8(r, TSW, 0u);
    soe_db_write8(r, CGADSUB, 0u);
    ABS8(r, MAP_CGADSUB_MIRROR_ADDR) = 0x14u;
    soe_db_write8(r, CGWSEL, 0u);
    ABS8(r, MAP_CGWSEL_MIRROR_ADDR) = 0x14u;
    soe_set_a8(r, 0x14u);
    r->p &= (uint8_t)~SOE_M;
    soe_nz8(r, SOE_A8(r));
    soe_call_rtl(0x8FB38Eu, r);   /* entities_frame_tick_update */
    ABS16(r, WINDOW_DESCRIPTOR_0_ADDR + 0x16u) = 3u;
    ABS16(r, WINDOW_DESCRIPTOR_0_ADDR + 0x14u) = 4u;
    ABS16(r, WINDOW_DESCRIPTOR_0_ADDR + 0x1Cu) = 0x001Au;
    ABS16(r, WINDOW_DESCRIPTOR_0_ADDR + 0x1Eu) = 0x000Au;
    ABS16(r, WINDOW_DESCRIPTOR_0_ADDR + 0x20u) = 0x0050u;
    ABS16(r, WINDOW_DESCRIPTOR_0_ADDR + 0x24u) = 0u;
    ABS16(r, WINDOW_DESCRIPTOR_0_ADDR + 0x28u) = 0u;
    ABS16(r, WINDOW_DESCRIPTOR_0_ADDR + 0x26u) = 0x1924u;
    ABS16(r, WINDOW_DESCRIPTOR_0_ADDR + 0x2Au) = 1u;
    ABSI16(r, 0x0006u, 0x034Du) = 1u;
    ABSI16(r, 0x0008u, 0x034Du) = 0u;
    ABSI16(r, 0x0004u, 0x034Du) = 4u;
    ABSI16(r, 0x000Cu, 0x034Du) = 4u;
    ABSI16(r, 0x000Au, 0x034Du) = 4u;
    r->a = 4u;
    r->y = 0x034Du;
    soe_nz16(r, r->a);
    soe_call_rtl(0x8CAC8Au, r);   /* window_open_setup */
    r->a = 0x0017u;
    soe_nz16(r, r->a);
    soe_call_rtl(0x8C828Fu, r);   /* play_music_track */
    caller_db_2 = r->db;
    r->db = 0x7Eu;
    RAM16(ENTITY_PLAYER_BOY_ADDR + 0x10u) |= 0x0040u;
    RAM16(ENTITY_COMPANION_DOG_ADDR + 0x10u) |= 0x0040u;
    RAM16(ENTITY_PLAYER_BOY_ADDR + 0x12u) |= 0x0100u;
    RAM16(ENTITY_COMPANION_DOG_ADDR + 0x12u) |= 0x0100u;
    DP16(r, 0x4Cu) = 0x4E89u;
    r->a = 0x0100u;
    r->x = 0x41BAu;
    r->y = 0x4E89u;
    soe_nz16(r, r->x);
    anim_start_record_bind(soe_pass(r));
    r->y = 0x4E89u;
    soe_nz16(r, r->y);
    soe_call_rtl(0x9080D2u, r);   /* entity_anim_frame_advance_step */
    DP16(r, 0x4Cu) = 0x4F37u;
    r->x = RAM16(DOG_FORM_BASE_MAGIC_DEF_ADDR);
    r->y = 0x4F37u;
    soe_nz16(r, r->x);
    anim_start_record_bind(soe_pass(r));
    r->y = 0x4F37u;
    soe_nz16(r, r->y);
    soe_call_rtl(0x9080D2u, r);   /* entity_anim_frame_advance_step */
    r->db = caller_db_2;
    DP16(r, 0x22u) = 0xE3F1u;
    DP16(r, 0x24u) = 0x008Eu;
    r->a = 0x008Eu;
    r->y = 0x034Du;
    soe_nz16(r, r->a);
    soe_call_rtl(0x8C9E03u, r);   /* dialogue_format_and_append_line */
    saved_a_2 = 0x0100u;
    r->a = 0x0100u;
    soe_nz16(r, r->a);
    for (;;) {
        SOE_AT_LOOP(0xE300, r);
        soe_carry(r, true);
        r->a = soe_sbc16(r, saved_a_2, 8u);
        if (r->p & SOE_N) {
            break;
        }
        SOE_AT(0xE30A);
        DP16(r, 0x12u) = r->a;
        DP16(r, 0x14u) = 0x0010u;
        DP16(r, 0x26u) = 0x8000u;
        DP16(r, 0x28u) = 0x0080u;
        DP16(r, 0x2Au) = 0xB5C0u;
        DP16(r, 0x2Cu) = 0x007Fu;
        DP16(r, 0x2Eu) = 0x6347u;
        DP16(r, 0x30u) = 0x007Eu;
        r->a = 0x007Eu;
        soe_nz16(r, r->a);
        soe_call_rtl(0x90D34Cu, r);   /* memory_block_copy_indirect_words */
        DP16(r, 0x2Au) = 0xB5E0u;
        DP16(r, 0x2Cu) = 0x007Fu;
        DP16(r, 0x2Eu) = 0x6367u;
        DP16(r, 0x30u) = 0x007Eu;
        r->a = 0x007Eu;
        soe_nz16(r, r->a);
        soe_call_rtl(0x90D34Cu, r);   /* memory_block_copy_indirect_words */
        DP16(r, 0x14u) = 4u;
        DP16(r, 0x2Au) = 0x3864u;
        DP16(r, 0x2Cu) = 0x00C4u;
        DP16(r, 0x2Eu) = 0x6197u;
        DP16(r, 0x30u) = 0x007Eu;
        r->a = 0x007Eu;
        soe_nz16(r, r->a);
        soe_call_rtl(0x90D34Cu, r);   /* memory_block_copy_indirect_words */
        DP16(r, 0x2Au) = 0x386Cu;
        DP16(r, 0x2Cu) = 0x00C4u;
        DP16(r, 0x2Eu) = 0x619Fu;
        DP16(r, 0x30u) = 0x007Eu;
        r->a = 0x007Eu;
        soe_nz16(r, r->a);
        soe_call_rtl(0x90D34Cu, r);   /* memory_block_copy_indirect_words */
        saved_a_2 = DP16(r, 0x12u);
        SOE_PUSH(0xE382, saved_a_2);
        DP16(r, 0x26u) = 0x6197u;
        DP16(r, 0x28u) = 0x007Eu;
        DP16(r, 0x2Eu) = 8u;
        DP16(r, 0x30u) = 0u;
        r->a = 0u;
        r->x = 0x01F0u;
        soe_nz16(r, r->x);
        cgram_palette_dma_enqueue_or_immediate_bind(soe_pass(r));
        soe_call_rtl(0x8EE41Eu, r);   /* per_frame_field_tick */
    }
    SOE_AT(0xE307);
    SOE_AT(0xE3A5);
    DP16(r, 0x22u) = 0xE41Cu;
    DP16(r, 0x24u) = 0x008Eu;
    r->a = 0x008Eu;
    r->y = 0x034Du;
    soe_nz16(r, r->a);
    soe_call_rtl(0x8C9E03u, r);   /* dialogue_format_and_append_line */
    soe_call_rtl(0x8EE56Au, r);   /* menu_open_delay_frames_and_input_flush */
    r->a = RAM16(GAMEPLAY_FLAGS_22EA_ADDR);
    r->p = (uint8_t)((r->p & ~SOE_N) | ((int16_t)r->a < 0 ? SOE_N : 0));
    soe_bit_imm(r, r->a, 0x0040u);
    if ((r->a & 0x0040u) != 0) {
        SOE_AT(0xE3C7);
        RAM16(GAMEPLAY_FLAGS_22EA_ADDR) |= 8u;
        RAM16(GAMEPLAY_FLAGS_22EA_ADDR) |= 0x0020u;
        r->a = RAM16(GAMEPLAY_FLAGS_22EA_ADDR) | 0x0010u;
        RAM16(GAMEPLAY_FLAGS_22EA_ADDR) = r->a;
        soe_nz16(r, r->a);
        return;
    }
    SOE_AT(0xE3C3);
    soe_call_rtl(0x8084C9u, r);   /* fatal_reset_recovery_handler */
}
