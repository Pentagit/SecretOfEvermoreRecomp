/*
 * $80:CFA9 mode7_camera_matrix_projection_update (knowledge entry of that name), RTS, 16-bit A, X, Y. It runs on into
 * $80:D113 (row_table_low_bytes_from_bank_b0.md), which nothing else enters.
 *
 * The sky above the Mode 7 ground is Mode 2 with offset-per-tile: one row of 32 vertical offsets a column, which makes
 * the horizon tilt. The row of the vehicle's bank ($14C6, 0..30) is copied from the table at $80:E293 (32 words a row) to
 * $7E:2050, each word raised by the horizon's height $14C8.
 * The second half copies the low bytes of the same row to $7E:2090, but with DB = $B0: $B0:E293 lies past the end of the
 * 3 MB ROM (docs/vanilla-bugs/mode7-bank-b0-oob-read.md). Nothing reads those 32 bytes.
 * Both halves are unrolled in the ROM, 32 times each.
 *
 * SOE_FUZZ_WRAM(0x14C8, 2)
 */

/*
 * Routine Rating & Verification:
 * - Target Routine:   mode7_camera_matrix_projection_update ($80CFA9) [RTS]
 * - Test Method:      G1 differential testing (trampoline + 4th MB bridge in snes9x / cpu65816)
 * - Initial ROM ASM:  208 instructions (598 bytes)
 * - Compiled C ASM:   246 instructions [Calypsi 65816 -O1 --speed]
 * - Code Expansion:   1.2x instructions vs ROM
 * - ASM Closeness:    100% state parity per call (A, X, Y, S, D, DB, P, WRAM, I/O order match ROM)
 * - Rating Hash:      aaf3089ead44a5bb
 * - Rating Status:    VALID (unmodified since rating)
 */
#include "soe.h"
#include "soe_ram.h"

#define SKY_COLUMNS        32u
#define SKY_ROWS_TABLE     0xE293u  /* DB:$E293, rows of SKY_COLUMNS words */
#define PAST_THE_ROM_BANK  0xB0

/* The flight runs with DB = $80: the table is ROM as long as the row stays inside the bank ($B0's half is ROM space too). */
#define LAST_ROW_IN_BANK   0x0074u
SOE_DB_GATE(mode7_camera_matrix_projection_update)
{
    return !(r->db & 0x40) && ABS16(r, MODE7_AIRCRAFT_YAW_HEADING_ADDR) <= LAST_ROW_IN_BANK;
}

SOE_BIND(mode7_camera_matrix_projection_update, 0x80CFA9, RTS)
{
    uint8_t caller_db = r->db;
    uint16_t row, column, offset = 0;

    SOE_AT(0xCFA9);
    row = (uint16_t)(ABS16(r, MODE7_AIRCRAFT_YAW_HEADING_ADDR) << 6);
    r->x = row;
    for (column = 0; column < SKY_COLUMNS; column++) {
        soe_carry(r, false);
        offset = soe_adc16(r, ABSI16(r, SKY_ROWS_TABLE + column * 2u, row), ABS16(r, MODE7_CAMERA_FOCAL_DISTANCE_ADDR));
        RAM16(MODE7_TRANSFORM_MATRIX_WORDS_ADDR + column * 2u) = offset;
    }

    SOE_AT(0xD113);
    r->db = PAST_THE_ROM_BANK;                              /* PHB; PEA $B090; PLB; PLB */
    r->a = offset;                                          /* 8-bit loads: the high byte stays */
    for (column = 0; column < SKY_COLUMNS; column++) {
        soe_set_a8(r, ABSI8(r, SKY_ROWS_TABLE + column * 2u, row));
        RAM8(MODE7_PERSPECTIVE_SCALE_BYTES_ADDR + column) = SOE_A8(r);
    }
    r->db = caller_db;
    soe_nz8(r, caller_db);                                  /* PLB */
}
