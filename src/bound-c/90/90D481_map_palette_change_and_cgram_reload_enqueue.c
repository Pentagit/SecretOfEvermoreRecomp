/*
 * $90:D481 map_palette_change_and_cgram_reload_enqueue
 * (knowledge/routines/map_palette_change_and_cgram_reload_enqueue.md), RTS, 16-bit A, X, Y.
 *
 * Advances the active CGRAM color crossfade ($150C bit 0): blends 7 palette slots
 * (x = 4..28) via memory_block_copy_indirect_words ($90:D34C), steps COLOR_CROSSFADE_CURRENT_STEP
 * ($150E) toward COLOR_CROSSFADE_TARGET_STEP ($1510) by COLOR_CROSSFADE_STEP_RATE ($1512),
 * and uploads the blended buffer ($7E:6611) to CGRAM via cgram_palette_dma_enqueue_or_immediate.
 */
#include "soe.h"
#include "soe_ram.h"

void memory_block_copy_indirect_words_bind(soe_regs r);
void cgram_palette_dma_enqueue_or_immediate_bind(soe_regs r);

#define DP_STEP_ARG      0x12
#define DP_WORD_COUNT    0x14
#define DP_SRC_PTR       0x26
#define DP_SRC_BANK      0x28
#define DP_DELTA_PTR     0x2A
#define DP_DELTA_BANK    0x2C
#define DP_DST_PTR       0x2E
#define DP_DST_BANK      0x30

#define TBL_CROSSFADE_SRC 0x90D441u
#define TBL_CROSSFADE_DST 0x90D461u

SOE_BIND(map_palette_change_and_cgram_reload_enqueue, 0x90D481, RTS)
{
    SOE_AT(0xD481);
    uint16_t active = ABS16(r, COLOR_CROSSFADE_ACTIVE_FLAG_ADDR);
    if ((active & 0x0001u) == 0u) {
        r->a = active;
        soe_nz16(r, active);
        soe_bit_imm(r, active, 0x0001u);
        return;
    }

    SOE_AT(0xD48A);
    uint8_t saved_db = r->db;
    r->db = 0x90u;

    uint16_t x = 0x0004u;
    do {
        SOE_AT_LOOP(0xD490, r);
        DP16(r, DP_SRC_PTR) = ROM16(TBL_CROSSFADE_SRC + x);
        DP16(r, DP_SRC_BANK) = ROM16(TBL_CROSSFADE_SRC + 2u + x);
        DP16(r, DP_DELTA_PTR) = LONG16(0x7E65D1u + x);
        DP16(r, DP_DELTA_BANK) = LONG16(0x7E65D3u + x);
        DP16(r, DP_DST_PTR) = ROM16(TBL_CROSSFADE_DST + x);
        DP16(r, DP_DST_BANK) = ROM16(TBL_CROSSFADE_DST + 2u + x);
        DP16(r, DP_STEP_ARG) = ABS16(r, COLOR_CROSSFADE_CURRENT_STEP_ADDR);
        DP16(r, DP_WORD_COUNT) = 0x0010u;

        r->a = 0x0010u;
        r->x = x;
        soe_nz16(r, 0x0010u);
        memory_block_copy_indirect_words_bind(r);
        x = (uint16_t)(x + 4u);
    } while (x != 0x0020u);

    uint16_t cur = ABS16(r, COLOR_CROSSFADE_CURRENT_STEP_ADDR);
    uint16_t target = ABS16(r, COLOR_CROSSFADE_TARGET_STEP_ADDR);
    if (cur == target) {
        SOE_AT(0xD4E5);
        ABS16(r, COLOR_CROSSFADE_ACTIVE_FLAG_ADDR) &= 0xFFFEu;
    } else if (cur < target) {
        ABS16(r, COLOR_CROSSFADE_CURRENT_STEP_ADDR) =
            (uint16_t)(cur + ABS16(r, COLOR_CROSSFADE_STEP_RATE_ADDR));
    } else {
        SOE_AT(0xD4DC);
        ABS16(r, COLOR_CROSSFADE_CURRENT_STEP_ADDR) =
            (uint16_t)(cur - ABS16(r, COLOR_CROSSFADE_STEP_RATE_ADDR));
    }

    SOE_AT(0xD4EE);
    DP16(r, DP_SRC_PTR) = 0x6611u;
    DP16(r, DP_SRC_BANK) = 0x007Eu;
    DP16(r, DP_DST_PTR) = 0x0010u;
    r->a = 0x0010u;
    r->x = 0x00E0u;
    soe_nz16(r, 0x0010u);
    soe_carry(r, false);
    cgram_palette_dma_enqueue_or_immediate_bind(r);

    r->db = saved_db;
}
