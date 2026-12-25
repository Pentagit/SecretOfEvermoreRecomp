/*
 * $8F:9535 field_ambient_animation_and_screen_effects_tick
 * (knowledge/routines/field_ambient_animation_and_screen_effects_tick.md), RTL, 16-bit A, X, Y.
 *
 * Per-frame status-tint / low-stamina palette pulse for the active controlled character (Boy or Dog).
 * Skips when ROOM_TRANSITION_AND_SCRIPT_FLAGS_22EB bit 0 is set, STATUS_CLEANSE_ACTIVE_FLAG is non-zero,
 * or the character's status-effect word (+$9A,x) is non-zero. Otherwise pulses the character's CGRAM
 * palette ($00E1 Boy / $00F1 Dog) via memory_block_copy_indirect_words and cgram_palette_dma_enqueue_or_immediate,
 * playing SFX $0018 when WEAPON_CHARGE_PERCENTAGE ($0B47) hits 0.
 */
#include "soe.h"
#include "soe_ram.h"

void play_sound_bind(soe_regs r);
void cgram_palette_dma_enqueue_or_immediate_bind(soe_regs r);
void memory_block_copy_indirect_words_bind(soe_regs r);

#define DP_COUNT_12          0x12
#define DP_PAL_COUNT_14      0x14
#define DP_SRC_PTR           0x26
#define DP_SRC_BANK          0x28
#define DP_BLEND_A           0x2A
#define DP_BLEND_A_BANK      0x2C
#define DP_DST_PTR           0x2E
#define DP_DST_BANK          0x30

#define ENT_STATUS_OFF       0x009Au
#define BOY_STAMINA_ADDR     0x7E4EB7u
#define DOG_STAMINA_ADDR     0x7E4F65u
#define BOY_PAL_SRC_OFF      (0x6187u + 0x01C2u)
#define DOG_PAL_SRC_OFF      (0x6187u + 0x01E2u)
#define PAL_SCRATCH_ADDR     0x3274u
#define SFX_STATUS_TICK      0x0018u

static void write_cgram_restore_and_tail(soe_regs r, uint16_t pal_src_off, uint16_t cgram_dst)
{
    ABS16(r, WEAPON_CHARGE_LEVEL_STAGE_ADDR) = 0u;
    DP16(r, DP_SRC_BANK) = 0x007Eu;
    DP16(r, DP_SRC_PTR) = pal_src_off;
    DP16(r, DP_DST_PTR) = cgram_dst;
    r->a = cgram_dst;
    r->x = 0x001Eu;
    soe_nz16(r, r->a);
    soe_carry(r, true);
    cgram_palette_dma_enqueue_or_immediate_bind(r);
}

static void run_tint_blend(soe_regs r, uint16_t stats_pal_ptr_addr, uint16_t blend_lo,
                           uint16_t blend_hi, uint16_t count_12, uint16_t cgram_dst)
{
    uint8_t saved_db = r->db;
    r->db = 0x7Eu;
    uint16_t ptr = (uint16_t)(ABS16(r, stats_pal_ptr_addr) + 2u);
    r->x = ptr;
    DP16(r, DP_SRC_PTR) = ptr;
    DP16(r, DP_SRC_BANK) = 0x0090u;
    DP16(r, DP_BLEND_A) = blend_lo;
    DP16(r, DP_BLEND_A_BANK) = blend_hi;
    DP16(r, DP_DST_PTR) = PAL_SCRATCH_ADDR;
    DP16(r, DP_DST_BANK) = 0x007Eu;
    DP16(r, DP_COUNT_12) = count_12;
    DP16(r, DP_PAL_COUNT_14) = 0x000Fu;

    r->db = 0x80u;
    r->a = 0x000Fu;
    soe_nz16(r, 0x000Fu);
    memory_block_copy_indirect_words_bind(r);

    r->db = 0x7Eu;
    ABS16(r, WEAPON_CHARGE_LEVEL_STAGE_ADDR)++;
    DP16(r, DP_SRC_PTR) = PAL_SCRATCH_ADDR;
    DP16(r, DP_SRC_BANK) = 0x007Eu;
    DP16(r, DP_DST_PTR) = cgram_dst;
    uint16_t x = (uint16_t)(DP16(r, DP_PAL_COUNT_14) << 1);
    r->a = x;
    r->x = x;
    soe_nz16(r, x);
    soe_carry(r, false);
    cgram_palette_dma_enqueue_or_immediate_bind(r);
    r->db = saved_db;
}

SOE_OWN_DB(field_ambient_animation_and_screen_effects_tick, 0x8085FA)

/* The body is a draft (tools/c-to-rom/draft.mts --replace): the hand-written one was off where the recordings do not go
 * (the recomp's bind check: registers, flags or clocks). */
SOE_BIND(field_ambient_animation_and_screen_effects_tick, 0x8F9535, RTL)
{
    uint8_t caller_db_3;
    uint16_t before;
    uint8_t caller_db;
    uint16_t before_2;

    SOE_AT(0x9535);
    r->a = RAM16(ROOM_TRANSITION_AND_SCRIPT_FLAGS_22EB_ADDR);
    r->p = (uint8_t)((r->p & ~SOE_N) | ((int16_t)r->a < 0 ? SOE_N : 0));
    soe_bit_imm(r, r->a, 1u);
    if ((r->a & 1u) == 0) {
        SOE_AT(0x953F);
        r->a = ABS16(r, CAMERA_TARGET_ACTOR_PTR_ADDR);
        soe_cmp16(r, r->a, 0x4E89u);
        if (r->a == 0x4E89u) {
            SOE_AT(0x954A);
            r->a = ABS16(r, STATUS_CLEANSE_ACTIVE_FLAG_ADDR);
            r->x = 0x4E89u;
            soe_nz16(r, r->a);
            if (r->a != 0) {
                SOE_AT(0x9558);
                return;
            }
            SOE_AT(0x9552);
            r->a = RAM16(0x009Au + r->x);
            soe_nz16(r, r->a);
            if (r->a == 0) {
                SOE_AT(0x9559);
                r->a = ABS16(r, WEAPON_CHARGE_PERCENTAGE_ADDR);
                if (r->a != 0) {
                    SOE_AT(0x95AF);
                    ABS16(r, WEAPON_CHARGE_PERCENTAGE_ADDR)--;
                    if (ABS16(r, WEAPON_CHARGE_PERCENTAGE_ADDR) == 0) {
                        SOE_AT(0x95BA);
                        r->a = 0x0018u;
                        soe_nz16(r, r->a);
                        play_sound_bind(soe_pass(r));
                        goto at_95C1;
                    }
                    SOE_AT(0x95B4);
                    soe_cmp16(r, r->a, 0x000Fu);
                    if (r->a != 0x000Fu) {
                        SOE_AT(0x95B9);
                        return;
                    }
                    SOE_AT(0x95DE);
                    caller_db = r->db;
                    r->db = 0x7Eu;
                    r->x = (uint16_t)(RAM16(BOY_STATS_ADDR + 9u) + 2u);
                    DP16(r, 0x26u) = r->x;
                    DP16(r, 0x28u) = 0x0090u;
                    DP16(r, 0x2Au) = 0x9720u;
                    DP16(r, 0x2Cu) = 0x008Fu;
                    DP16(r, 0x2Eu) = 0x3274u;
                    DP16(r, 0x30u) = 0x007Eu;
                    DP16(r, 0x12u) = 0x0030u;
                    DP16(r, 0x14u) = 0x000Fu;
                    r->a = 0x000Fu;
                } else {
                    SOE_AT(0x955E);
                    r->a = RAM16(ENTITY_PLAYER_BOY_ADDR + 0x2Eu);
                    if (r->a != 0) {
                        SOE_AT(0x9564);
                        soe_cmp16(r, r->a, 0x0400u);
                        if ((int16_t)(r->a - 0x0400u) < 0) {
                            SOE_AT(0x9569);
                            r->a = ABS16(r, FIELD_FRAME_COUNTER_ADDR) & 0x000Fu;
                            if (r->a == 0) {
                                goto at_95C1;
                            }
                            SOE_AT(0x9571);
                            r->a &= 7u;
                            soe_nz16(r, r->a);
                            if (r->a != 0) {
                                SOE_AT(0x95A8);
                                return;
                            }
                            SOE_AT(0x9576);
                            caller_db = r->db;
                            r->db = 0x7Eu;
                            r->x = (uint16_t)(RAM16(BOY_STATS_ADDR + 9u) + 2u);
                            DP16(r, 0x26u) = r->x;
                            DP16(r, 0x28u) = 0x0090u;
                            DP16(r, 0x2Au) = 0x8000u;
                            DP16(r, 0x2Cu) = 0x0080u;
                            DP16(r, 0x2Eu) = 0x3274u;
                            DP16(r, 0x30u) = 0x007Eu;
                            DP16(r, 0x12u) = 0x0040u;
                            DP16(r, 0x14u) = 0x000Fu;
                            r->a = 0x000Fu;
                            goto at_960E;
                        }
                    }
                    SOE_AT(0x95A9);
                    r->a = ABS16(r, WEAPON_CHARGE_LEVEL_STAGE_ADDR);
                    soe_nz16(r, r->a);
                    if (r->a != 0) {
                        goto at_95C1;
                    }
                    SOE_AT(0x95AE);
                    return;
                }
            at_960E:
                SOE_AT(0x960E);
                r->db = 0x80u;
                soe_nz8(r, 0x80u);
                soe_call_rtl(0x90D34Cu, r);   /* memory_block_copy_indirect_words */
                r->db = 0x7Eu;
                RAM16(WEAPON_CHARGE_LEVEL_STAGE_ADDR)++;
                DP16(r, 0x26u) = 0x3274u;
                DP16(r, 0x28u) = 0x007Eu;
                DP16(r, 0x2Eu) = 0x00E1u;
                r->a = DP16(r, 0x14u);
                before_2 = r->a;
                r->a = (uint16_t)(before_2 << 1);
                r->x = r->a;
                soe_nz16(r, r->x);
                soe_carry(r, (before_2 & 0x8000u) != 0);
                cgram_palette_dma_enqueue_or_immediate_bind(soe_pass(r));
                r->db = caller_db;
                soe_nz8(r, caller_db);
                return;
            at_95C1:
                SOE_AT(0x95C1);
                ABS16(r, WEAPON_CHARGE_LEVEL_STAGE_ADDR) = 0u;
                DP16(r, 0x28u) = 0x007Eu;
                soe_carry(r, false);
                r->a = soe_adc16(r, 0x6187u, 0x01C2u);
                DP16(r, 0x26u) = r->a;
                DP16(r, 0x2Eu) = 0x00E1u;
                r->a = 0x00E1u;
                r->x = 0x001Eu;
                soe_nz16(r, r->x);
                cgram_palette_dma_enqueue_or_immediate_bind(soe_pass(r));
                return;
            }
            SOE_AT(0x9558);
            return;
        }
        SOE_AT(0x9547);
        SOE_AT(0x9635);
        r->a = ABS16(r, STATUS_CLEANSE_ACTIVE_FLAG_ADDR);
        r->x = 0x4F37u;
        soe_nz16(r, r->a);
        if (r->a != 0) {
            SOE_AT(0x9643);
            return;
        }
        SOE_AT(0x963D);
        r->a = RAM16(0x009Au + r->x);
        soe_nz16(r, r->a);
        if (r->a == 0) {
            SOE_AT(0x9644);
            r->a = ABS16(r, WEAPON_CHARGE_PERCENTAGE_ADDR);
            if (r->a != 0) {
                SOE_AT(0x969A);
                ABS16(r, WEAPON_CHARGE_PERCENTAGE_ADDR)--;
                if (ABS16(r, WEAPON_CHARGE_PERCENTAGE_ADDR) == 0) {
                    SOE_AT(0x96A5);
                    r->a = 0x0018u;
                    soe_nz16(r, r->a);
                    play_sound_bind(soe_pass(r));
                    goto at_96AC;
                }
                SOE_AT(0x969F);
                soe_cmp16(r, r->a, 0x000Fu);
                if (r->a != 0x000Fu) {
                    SOE_AT(0x96A4);
                    return;
                }
                SOE_AT(0x96C9);
                caller_db_3 = r->db;
                r->db = 0x7Eu;
                r->x = (uint16_t)(RAM16(DOG_STATS_ADDR + 9u) + 2u);
                DP16(r, 0x26u) = r->x;
                DP16(r, 0x28u) = 0x0090u;
                DP16(r, 0x2Au) = 0x9720u;
                DP16(r, 0x2Cu) = 0x008Fu;
                DP16(r, 0x2Eu) = 0x3274u;
                DP16(r, 0x30u) = 0x007Eu;
                DP16(r, 0x12u) = 0x0030u;
                DP16(r, 0x14u) = 0x000Fu;
                r->a = 0x000Fu;
            } else {
                SOE_AT(0x9649);
                r->a = RAM16(ENTITY_COMPANION_DOG_ADDR + 0x2Eu);
                if (r->a != 0) {
                    SOE_AT(0x964F);
                    soe_cmp16(r, r->a, 0x0400u);
                    if ((int16_t)(r->a - 0x0400u) < 0) {
                        SOE_AT(0x9654);
                        r->a = ABS16(r, FIELD_FRAME_COUNTER_ADDR) & 0x000Fu;
                        if (r->a == 0) {
                            goto at_96AC;
                        }
                        SOE_AT(0x965C);
                        r->a &= 7u;
                        soe_nz16(r, r->a);
                        if (r->a != 0) {
                            SOE_AT(0x9693);
                            return;
                        }
                        SOE_AT(0x9661);
                        caller_db_3 = r->db;
                        r->db = 0x7Eu;
                        r->x = (uint16_t)(RAM16(DOG_STATS_ADDR + 9u) + 2u);
                        DP16(r, 0x26u) = r->x;
                        DP16(r, 0x28u) = 0x0090u;
                        DP16(r, 0x2Au) = 0x8000u;
                        DP16(r, 0x2Cu) = 0x0080u;
                        DP16(r, 0x2Eu) = 0x3274u;
                        DP16(r, 0x30u) = 0x007Eu;
                        DP16(r, 0x12u) = 0x0040u;
                        DP16(r, 0x14u) = 0x000Fu;
                        r->a = 0x000Fu;
                        goto at_96F9;
                    }
                }
                SOE_AT(0x9694);
                r->a = ABS16(r, WEAPON_CHARGE_LEVEL_STAGE_ADDR);
                soe_nz16(r, r->a);
                if (r->a != 0) {
                    goto at_96AC;
                }
                SOE_AT(0x9699);
                return;
            }
        at_96F9:
            SOE_AT(0x96F9);
            r->db = 0x80u;
            soe_nz8(r, 0x80u);
            soe_call_rtl(0x90D34Cu, r);   /* memory_block_copy_indirect_words */
            r->db = 0x7Eu;
            RAM16(WEAPON_CHARGE_LEVEL_STAGE_ADDR)++;
            DP16(r, 0x26u) = 0x3274u;
            DP16(r, 0x28u) = 0x007Eu;
            DP16(r, 0x2Eu) = 0x00F1u;
            r->a = DP16(r, 0x14u);
            before = r->a;
            r->a = (uint16_t)(before << 1);
            r->x = r->a;
            soe_nz16(r, r->x);
            soe_carry(r, (before & 0x8000u) != 0);
            cgram_palette_dma_enqueue_or_immediate_bind(soe_pass(r));
            r->db = caller_db_3;
            soe_nz8(r, caller_db_3);
            return;
        at_96AC:
            SOE_AT(0x96AC);
            ABS16(r, WEAPON_CHARGE_LEVEL_STAGE_ADDR) = 0u;
            DP16(r, 0x28u) = 0x007Eu;
            soe_carry(r, false);
            r->a = soe_adc16(r, 0x6187u, 0x01E2u);
            DP16(r, 0x26u) = r->a;
            DP16(r, 0x2Eu) = 0x00F1u;
            r->a = 0x00F1u;
            r->x = 0x001Eu;
            soe_nz16(r, r->x);
            cgram_palette_dma_enqueue_or_immediate_bind(soe_pass(r));
            return;
        }
        SOE_AT(0x9643);
        return;
    }
    SOE_AT(0x953E);
}
