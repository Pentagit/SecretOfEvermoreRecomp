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

SOE_BIND(field_ambient_animation_and_screen_effects_tick, 0x8F9535, RTL)
{
    SOE_AT(0x9535);
    uint16_t flags = LONG16(0x7E0000u | ROOM_TRANSITION_AND_SCRIPT_FLAGS_22EB_ADDR);
    if ((flags & 0x0001u) != 0u) {
        r->a = flags;
        soe_nz16(r, 1u);
        return;
    }

    SOE_AT(0x953F);
    uint16_t ctrl = ABS16(r, 0x0F42u);
    if (ctrl == ENTITY_PLAYER_BOY_ADDR) {
        SOE_AT(0x954A);
        r->x = ENTITY_PLAYER_BOY_ADDR;
        if (ABS16(r, STATUS_CLEANSE_ACTIVE_FLAG_ADDR) != 0u) {
            SOE_AT(0x9558);
            r->a = ABS16(r, STATUS_CLEANSE_ACTIVE_FLAG_ADDR);
            soe_nz16(r, r->a);
            soe_carry(r, true);
            return;
        }
        uint16_t status = LONG16(0x7E0000u + ENT_STATUS_OFF + ENTITY_PLAYER_BOY_ADDR);
        if (status != 0u) {
            SOE_AT(0x9558);
            r->a = status;
            soe_nz16(r, status);
            soe_carry(r, true);
            return;
        }

        SOE_AT(0x9559);
        uint16_t pct = ABS16(r, WEAPON_CHARGE_PERCENTAGE_ADDR);
        if (pct == 0u) {
            uint16_t stam = LONG16(BOY_STAMINA_ADDR);
            if (stam == 0u || ((SOE_AT(0x9564), (int16_t)(stam - 0x0400u) >= 0))) {
                SOE_AT(0x95A9);
                uint16_t stage = ABS16(r, WEAPON_CHARGE_LEVEL_STAGE_ADDR);
                if (stage == 0u) {
                    r->a = 0u;
                    soe_nz16(r, 0u);
                    soe_carry(r, stam != 0u);
                    return;
                }
                SOE_AT(0x95C1);
                write_cgram_restore_and_tail(r, BOY_PAL_SRC_OFF, 0x00E1u);
                return;
            }
            uint16_t fc = ABS16(r, FIELD_FRAME_COUNTER_ADDR) & 0x000Fu;
            if (fc == 0u) {
                SOE_AT(0x95C1);
                write_cgram_restore_and_tail(r, BOY_PAL_SRC_OFF, 0x00E1u);
                return;
            }
            if ((fc & 0x0007u) != 0u) {
                SOE_AT(0x95A8);
                r->a = fc & 0x0007u;
                soe_nz16(r, r->a);
                soe_carry(r, false);
                return;
            }
            SOE_AT(0x9576);
            run_tint_blend(r, BOY_STATS_ADDR + 9u, 0x8000u, 0x0080u, 0x0040u, 0x00E1u);
            return;
        }

        SOE_AT(0x95AF);
        ABS16(r, WEAPON_CHARGE_PERCENTAGE_ADDR) = (uint16_t)(pct - 1u);
        if (pct == 1u) {
            SOE_AT(0x95BA);
            r->a = SFX_STATUS_TICK;
            soe_nz16(r, SFX_STATUS_TICK);
            soe_carry(r, false);
            play_sound_bind(r);
            SOE_AT(0x95C1);
            write_cgram_restore_and_tail(r, BOY_PAL_SRC_OFF, 0x00E1u);
            return;
        }
        if (pct == 0x000Fu) {
            SOE_AT(0x95DE);
            run_tint_blend(r, BOY_STATS_ADDR + 9u, 0x9720u, 0x008Fu, 0x0030u, 0x00E1u);
            return;
        }
        r->a = pct;
        soe_nz16(r, pct);
        soe_carry(r, pct >= 0x000Fu);
        return;
    }

    SOE_AT(0x9635);
    r->x = ENTITY_COMPANION_DOG_ADDR;
    if (ABS16(r, STATUS_CLEANSE_ACTIVE_FLAG_ADDR) != 0u) {
        SOE_AT(0x9643);
        r->a = ABS16(r, STATUS_CLEANSE_ACTIVE_FLAG_ADDR);
        soe_nz16(r, r->a);
        soe_carry(r, ctrl >= ENTITY_PLAYER_BOY_ADDR);
        return;
    }
    uint16_t status = LONG16(0x7E0000u + ENT_STATUS_OFF + ENTITY_COMPANION_DOG_ADDR);
    if (status != 0u) {
        SOE_AT(0x9643);
        r->a = status;
        soe_nz16(r, status);
        soe_carry(r, ctrl >= ENTITY_PLAYER_BOY_ADDR);
        return;
    }

    SOE_AT(0x9644);
    uint16_t pct = ABS16(r, WEAPON_CHARGE_PERCENTAGE_ADDR);
    if (pct == 0u) {
        uint16_t stam = LONG16(DOG_STAMINA_ADDR);
        if (stam == 0u || ((SOE_AT(0x964F), (int16_t)(stam - 0x0400u) >= 0))) {
            SOE_AT(0x9694);
            uint16_t stage = ABS16(r, WEAPON_CHARGE_LEVEL_STAGE_ADDR);
            if (stage == 0u) {
                r->a = 0u;
                soe_nz16(r, 0u);
                soe_carry(r, stam != 0u);
                return;
            }
            SOE_AT(0x96AC);
            write_cgram_restore_and_tail(r, DOG_PAL_SRC_OFF, 0x00F1u);
            return;
        }
        uint16_t fc = ABS16(r, FIELD_FRAME_COUNTER_ADDR) & 0x000Fu;
        if (fc == 0u) {
            SOE_AT(0x96AC);
            write_cgram_restore_and_tail(r, DOG_PAL_SRC_OFF, 0x00F1u);
            return;
        }
        if ((fc & 0x0007u) != 0u) {
            SOE_AT(0x9693);
            r->a = fc & 0x0007u;
            soe_nz16(r, r->a);
            soe_carry(r, false);
            return;
        }
        SOE_AT(0x9661);
        run_tint_blend(r, DOG_STATS_ADDR + 9u, 0x8000u, 0x0080u, 0x0040u, 0x00F1u);
        return;
    }

    SOE_AT(0x969A);
    ABS16(r, WEAPON_CHARGE_PERCENTAGE_ADDR) = (uint16_t)(pct - 1u);
    if (pct == 1u) {
        SOE_AT(0x96A5);
        r->a = SFX_STATUS_TICK;
        soe_nz16(r, SFX_STATUS_TICK);
        soe_carry(r, false);
        play_sound_bind(r);
        SOE_AT(0x96AC);
        write_cgram_restore_and_tail(r, DOG_PAL_SRC_OFF, 0x00F1u);
        return;
    }
    if (pct == 0x000Fu) {
        SOE_AT(0x96C9);
        run_tint_blend(r, DOG_STATS_ADDR + 9u, 0x9720u, 0x008Fu, 0x0030u, 0x00F1u);
        return;
    }
    r->a = pct;
    soe_nz16(r, pct);
    soe_carry(r, pct >= 0x000Fu);
}
