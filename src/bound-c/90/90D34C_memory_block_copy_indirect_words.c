/*
 * $90:D34C memory_block_copy_indirect_words (knowledge/routines/memory_block_copy_indirect_words.md), RTL, 16-bit A, X, Y.
 *
 * Palette color crossfader / block transfer:
 * - DP $14: word count (number of 16-bit BGR555 colors to process). If 0, returns immediately.
 * - DP $12: blend ratio (0..0x100).
 * - DP $26: far pointer to source palette A.
 * - DP $2A: far pointer to source palette B.
 * - DP $2E: far pointer to destination palette.
 *
 * If ratio == 0: copies words from [$26] to [$2E].
 * If ratio >= 0x100 (signed CMP #$0100, BPL): copies words from [$2A] to [$2E].
 * If 0 < ratio < 0x100 (BMI): blends each 15-bit BGR555 color:
 *   Red:   ((256 - ratio) * Red_A   + ratio * Red_B)   >> 8
 *   Green: ((256 - ratio) * Green_A + ratio * Green_B) >> 8
 *   Blue:  ((256 - ratio) * Blue_A  + ratio * Blue_B)  >> 8
 * Uses hardware multiplier ($4202/$4203 -> $4216).
 */

#include "soe.h"

#define RDMPYL      0x4216u
#define WRMPYA      0x4202u

/* The body is a draft (tools/c-to-rom/draft.mts --replace): the hand-written one was off where the recordings do not go
 * (the recomp's bind check: registers, flags or clocks). */
SOE_BIND(memory_block_copy_indirect_words, 0x90D34C, RTL)
{
    uint16_t io_value;
    uint16_t io_value_4;
    uint16_t io_value_7;
    bool kept;
    bool kept_2;

    SOE_AT(0xD34C);
    r->a = DP16(r, 0x14u);
    soe_nz16(r, r->a);
    if (r->a == 0) {
        SOE_AT(0xD350);
        return;
    }
    SOE_AT(0xD351);
    r->y = (uint16_t)((r->a - 1u) << 1);
    SOE_LOAD(0xD353, r->y);
    kept = ((r->a - 1u) & 0x8000u) != 0;
    r->a = DP16(r, 0x12u);
    soe_nz16(r, r->a);
    soe_carry(r, kept);
    if (r->a != 0) {
        SOE_AT(0xD361);
        soe_cmp16(r, r->a, 0x0100u);
        if ((int16_t)(r->a - 0x0100u) < 0) {
            for (;;) {
                SOE_AT_LOOP(0xD36F, r);
                r->a = (LONG16(SOE_DPPTR(r, 0x26u) + r->y) << 8 | LONG16(SOE_DPPTR(r, 0x26u) + r->y) >> 8) & 0x1F00u;
                soe_db_write16(r, WRMPYA, (uint16_t)(((r->a | DP16(r, 0x12u)) ^ 0x00FFu) + 1u));
                SOE_AT(0xD380);
                r->x = soe_db_read16(r, RDMPYL);
                r->a = (LONG16(SOE_DPPTR(r, 0x2Au) + r->y) << 8 | LONG16(SOE_DPPTR(r, 0x2Au) + r->y) >> 8) & 0x1F00u;
                soe_db_write16(r, WRMPYA, r->a | DP16(r, 0x12u));
                io_value = soe_db_read16(r, RDMPYL);
                LONG16(SOE_DPPTR(r, 0x2Eu) + r->y) = ((r->x + io_value) << 8 | (uint16_t)(r->x + io_value) >> 8) & 0x001Fu;
                soe_db_write16(r, WRMPYA, (uint16_t)(((((LONG16(SOE_DPPTR(r, 0x26u) + r->y) << 3) & 0x1F00u) | DP16(r, 0x12u)) ^
                    0x00FFu) + 1u));
                SOE_AT(0xD3AE);
                r->x = soe_db_read16(r, RDMPYL);
                soe_db_write16(r, WRMPYA, ((LONG16(SOE_DPPTR(r, 0x2Au) + r->y) << 3) & 0x1F00u) | DP16(r, 0x12u));
                io_value_4 = soe_db_read16(r, RDMPYL);
                r->a = ((((uint16_t)(r->x + io_value_4) >> 1) >> 2) & 0x03E0u) | LONG16(SOE_DPPTR(r, 0x2Eu) + r->y);
                LONG16(SOE_DPPTR(r, 0x2Eu) + r->y) = r->a;
                soe_db_write16(r, WRMPYA, (uint16_t)(((((LONG16(SOE_DPPTR(r, 0x26u) + r->y) >> 2) & 0x1F00u) | DP16(r, 0x12u)) ^
                    0x00FFu) + 1u));
                SOE_AT(0xD3E1);
                r->x = soe_db_read16(r, RDMPYL);
                soe_db_write16(r, WRMPYA, ((LONG16(SOE_DPPTR(r, 0x2Au) + r->y) >> 2) & 0x1F00u) | DP16(r, 0x12u));
                io_value_7 = soe_db_read16(r, RDMPYL);
                soe_carry(r, false);
                r->a = soe_adc16(r, r->x, io_value_7);
                kept_2 = ((r->a << 1) & 0x8000u) != 0;
                r->a = ((r->a << 2) & 0x7C00u) | LONG16(SOE_DPPTR(r, 0x2Eu) + r->y);
                LONG16(SOE_DPPTR(r, 0x2Eu) + r->y) = r->a;
                r->y -= 2u;
                soe_nz16(r, r->y);
                soe_carry(r, kept_2);
                if ((int16_t)r->y < 0) {
                    SOE_AT(0xD407);
                    return;
                }
                SOE_AT(0xD404);
            }
        } else {
            do {
                SOE_AT_LOOP(0xD366, r);
                r->a = LONG16(SOE_DPPTR(r, 0x2Au) + r->y);
                LONG16(SOE_DPPTR(r, 0x2Eu) + r->y) = r->a;
                r->y -= 2u;
                soe_nz16(r, r->y);
            } while ((int16_t)r->y >= 0);
            SOE_AT(0xD36E);
        }
    } else {
        do {
            SOE_AT_LOOP(0xD358, r);
            r->a = LONG16(SOE_DPPTR(r, 0x26u) + r->y);
            LONG16(SOE_DPPTR(r, 0x2Eu) + r->y) = r->a;
            r->y -= 2u;
            soe_nz16(r, r->y);
        } while ((int16_t)r->y >= 0);
        SOE_AT(0xD360);
    }
}
