/*
 * $80:D934 mode7_flight_heading_yaw_rotation_matrix_calc (knowledge/routines/mode7_flight_heading_yaw_rotation_matrix_calc.md),
 * RTS, 16-bit A, X, Y.
 *
 * Fills the per-scanline Mode 7 matrix buffers that HDMA channels 6 and 7 stream to M7A..M7D: $7F:D000 (M7A, M7B) and
 * $7F:D380 (M7C, M7D), 4 bytes a scanline, from scanline 60 + $14B8 to the end ($0380 bytes).
 *   - The angle: DP $BD = ($BB - $40) & $FF. $DA6B folds a 0..$FF angle into a quarter-wave index 0..$40; the row of
 *     that index in the product table $7F:0000 starts at index << 9 (256 words a row): $B5 for $BD, $B7 for $BD + $40.
 *   - Per scanline, the column is DP $B3 (high byte of DP $08, which grows by DP $B9 each line, from 0): the word at
 *     row + column * 2. When that is the same address as on the line before (DP $0A for $B7's row, $0E for $B5's,
 *     kept from the last call), the word is the rounded-up mean with the one two columns on (ADC with CPX's C = 1).
 *     The word is negated when its angle is $80 or more (DEC; EOR #$FFFF).
 *   - $B7's word goes to M7A and M7D; $B5's to M7B and, negated, to M7C.
 * DP $B3 is kept (DP $02); the reads of $7F:0000 run with DB = $7F, the one read before ($14B8) with the caller's DB.
 * The old entry's "$80:AD28 multiply" and "$80:F693 table" are not called here: the products are precomputed in $7F.
 *
 * Not checked yet (2026-12-09): G1 finds no entry state (the reference run, and the local 7-hour .evsmv run under
 * snes9x, never fly), and the recomp's local i08-mode7-from-state recording desyncs with no binding at all. Not in the
 * recomp's bindings.txt until a run reaches the flight.
 */
#include "soe.h"
#include "soe_ram.h"

void angle_to_first_quadrant_index_bind(soe_regs r);   /* $80:DA6B */

#define DP_SAVED_COLUMN  0x02
#define DP_DEST          0x04       /* the scanline's offset in the buffers */
#define DP_COS_ANGLE     0x06
#define DP_DISTANCE      0x08       /* 8.8: the column is its high byte */
#define DP_LAST_COS_ADDR 0x0A
#define DP_LAST_SIN_ADDR 0x0E
#define DP_FOLD_SCRATCH  0x16       /* $DA6B */
#define DP_COLUMN        0xB3
#define DP_SIN_ROW       0xB5
#define DP_COS_ROW       0xB7
#define DP_DISTANCE_STEP 0xB9
#define DP_HEADING       0xBB
#define DP_ANGLE         0xBD

#define QUARTER          0x0040u
#define HALF             0x0080u
#define FIRST_LINE       0x003Cu    /* + $14B8, x 4 */
#define BUFFERS_END      0x0380u
#define PRODUCTS         0x0000u    /* $7F:0000 */
#define M7AB             0xD000u    /* $7F:D000 */
#define M7CD             0xD380u    /* $7F:D380 */

/**
 * @brief $80:DA6B: folds an angle 0..$FF into its quarter-wave index 0..$40 (the |sin| table's index).
 * @param angle the angle (A at the JSR).
 * @return the index (A at the RTS); DP $16 is written on the two mirrored quarters.
 */
static uint16_t fold_angle(soe_regs r, uint16_t angle)
{
    SOE_AT(0xDA6B);
    if (angle >= 0x00C1) {
        SOE_AT(0xDA7B);
        DP16(r, DP_FOLD_SCRATCH) = (uint16_t)(angle - 0x00C0);
        return (uint16_t)(QUARTER - DP16(r, DP_FOLD_SCRATCH));
    }
    SOE_AT(0xDA70);
    if (angle >= 0x0081) { SOE_AT(0xDA88); return (uint16_t)(angle - 0x0080); }
    SOE_AT(0xDA75);
    if (angle >= 0x0041) {
        SOE_AT(0xDA8D);
        DP16(r, DP_FOLD_SCRATCH) = (uint16_t)(angle - 0x0040);
        return (uint16_t)(QUARTER - DP16(r, DP_FOLD_SCRATCH));
    }
    SOE_AT(0xDA7A);
    return angle;
}

/** JSR $DA6B; AND #$FF; XBA; ASL: the angle's row offset in the product table. */
static uint16_t product_row(soe_regs r, uint16_t angle)
{
    return (uint16_t)((fold_angle(r, angle) & 0x00FF) << 9);
}

/**
 * @brief One scanline's product word, as the asm reads it with DB = $7F.
 * @param addr the word's address (row + column * 2); last: the DP slot with the address read on the line before.
 * @return the word, the mean with the one two columns on when the address did not move.
 */
static uint16_t product(soe_regs r, uint16_t addr, uint8_t last, bool sin_side)
{
    uint16_t w = ABSI16(r, PRODUCTS, addr);

    if (addr == DP16(r, last)) {
        if (sin_side) SOE_AT(0xD9B9); else SOE_AT(0xD992);
        w = (uint16_t)((uint16_t)(w + ABSI16(r, PRODUCTS + 4u, addr) + 1u) >> 1);  /* C = 1 from CPX */
    } else {
        if (sin_side) SOE_AT(0xD9BD); else SOE_AT(0xD996);
    }
    DP16(r, last) = addr;
    return w;
}

static uint16_t negate(uint16_t w) { return (uint16_t)((w - 1u) ^ 0xFFFFu); }

/* The body is a draft (tools/c-to-rom/draft.mts --replace): the hand-written one was off where the recordings do not go
 * (the recomp's bind check: registers, flags or clocks). */
SOE_BIND(mode7_flight_heading_yaw_rotation_matrix_calc, 0x80D934, RTS)
{
    uint8_t caller_db;
    bool kept;

    SOE_AT(0xD934);
    DP16(r, 0xBDu) = (DP16(r, 0xBBu) - 0x0040u) & 0x00FFu;
    r->x = DP16(r, 0xB3u);
    DP16(r, 0x02u) = r->x;
    DP16(r, 0xB3u) = 0u;
    DP16(r, 0x08u) = 0u;
    soe_carry(r, false);
    r->a = soe_adc16(r, 0x003Cu, ABS16(r, MODE7_CAMERA_PITCH_ALTITUDE_ADDR));
    DP16(r, 0x04u) = (uint16_t)(r->a << 2);
    kept = ((r->a << 1) & 0x8000u) != 0;
    r->a = DP16(r, 0xBDu);
    soe_nz16(r, r->a);
    soe_carry(r, kept);
    angle_to_first_quadrant_index_bind(soe_pass(r));
    DP16(r, 0xB5u) = (uint16_t)(((r->a & 0x00FFu) << 8 | (r->a & 0x00FFu) >> 8) << 1);
    soe_carry(r, false);
    r->a = soe_adc16(r, DP16(r, 0xBDu), 0x0040u);
    r->a &= 0x00FFu;
    soe_nz16(r, r->a);
    angle_to_first_quadrant_index_bind(soe_pass(r));
    DP16(r, 0xB7u) = (uint16_t)(((r->a & 0x00FFu) << 8 | (r->a & 0x00FFu) >> 8) << 1);
    caller_db = r->db;
    r->db = 0x7Fu;
    soe_carry(r, false);
    r->a = soe_adc16(r, DP16(r, 0xBDu), 0x0040u);
    r->a &= 0x00FFu;
    DP16(r, 0x06u) = r->a;
    soe_nz16(r, r->a);
    for (;;) {
        SOE_AT_LOOP(0xD982, r);
        r->x = (uint16_t)((DP16(r, 0xB3u) << 1) + DP16(r, 0xB7u));
        r->a = RAM16(ROOM_METATILE_GRID_ADDR + r->x);
        r->y = DP16(r, 0x06u);
        soe_cmp16(r, r->x, DP16(r, 0x0Au));
        if (r->x == DP16(r, 0x0Au)) {
            SOE_AT(0xD992);
            r->a = (uint16_t)(r->a + RAM16(0x10004u + r->x) + (r->p & SOE_C)) >> 1;
        }
        SOE_AT(0xD996);
        DP16(r, 0x0Au) = r->x;
        if (r->y >= 0x0080u) {
            SOE_AT(0xD99D);
            r->a = (uint16_t)((r->a - 1u) ^ 0xFFFFu);
        }
        SOE_AT(0xD9A1);
        r->x = DP16(r, 0x04u);
        RAM16(0x1D000u + r->x) = r->a;
        RAM16(0x1D382u + r->x) = r->a;
        r->x = (uint16_t)((DP16(r, 0xB3u) << 1) + DP16(r, 0xB5u));
        r->a = RAM16(ROOM_METATILE_GRID_ADDR + r->x);
        r->y = DP16(r, 0xBDu);
        soe_cmp16(r, r->x, DP16(r, 0x0Eu));
        if (r->x == DP16(r, 0x0Eu)) {
            SOE_AT(0xD9B9);
            r->a = (uint16_t)(r->a + RAM16(0x10004u + r->x) + (r->p & SOE_C)) >> 1;
        }
        SOE_AT(0xD9BD);
        DP16(r, 0x0Eu) = r->x;
        if (r->y >= 0x0080u) {
            SOE_AT(0xD9C4);
            r->a = (uint16_t)((r->a - 1u) ^ 0xFFFFu);
        }
        SOE_AT(0xD9C8);
        r->x = DP16(r, 0x04u);
        RAM16(0x1D002u + r->x) = r->a;
        RAM16(0x1D380u + r->x) = (uint16_t)((r->a - 1u) ^ 0xFFFFu);
        soe_carry(r, false);
        r->a = soe_adc16(r, DP16(r, 0x08u), DP16(r, 0xB9u));
        DP16(r, 0x08u) = r->a;
        r->a = (uint16_t)((r->a & 0xFF00u) << 8 | (r->a & 0xFF00u) >> 8);
        DP16(r, 0xB3u) = r->a;
        r->x += 4u;
        DP16(r, 0x04u) = r->x;
        soe_cmp16(r, r->x, 0x0380u);
        if (r->x >= 0x0380u) {
            SOE_AT(0xD9EF);
            r->db = caller_db;
            r->x = DP16(r, 0x02u);
            DP16(r, 0xB3u) = r->x;
            soe_nz16(r, r->x);
            return;
        }
        SOE_AT(0xD9EC);
    }
}

/* The one DB-relative read before the PLB to $7F, $14B8, needs WRAM: DB $7E or a system bank. */
SOE_DB_GATE(mode7_flight_heading_yaw_rotation_matrix_calc) { return r->db == 0x7E || (r->db & 0x7F) < 0x40; }
