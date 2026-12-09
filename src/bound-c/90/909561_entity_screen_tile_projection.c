/*
 * $90:9561 entity_screen_tile_projection (knowledge/routines/entity_screen_tile_projection.md), RTL, 16-bit A, X, Y.
 *
 * Is the point (DP $46 x, DP $48 y) of the entity DP $4C standing clear of the room's solid shapes? The point must lie
 * inside the room's bounds ($0F48 <= x < $0F4C, $0F4A <= y < $0F4E, signed by N), else C clear at once. Then it finds
 * the metatile cell under (x - 8, y - 3): DP $56 = its offset into the room grid (row ((y - 3) >> 4) x the width $08EE
 * through the multiplier, + column ((x >> 3) - 1) & ~1, counted in words), DP $68 = the pixel row inside it + 6,
 * DP $66 = the pixel column + $10. For the cell and its right neighbour ([$56], [$56] + 2), eval_tile_collision gives
 * the geometry code of the metatile's collision word; a solid shape (code not 0) has two edge profiles, $90:97D5 and
 * $90:97F5 (one word pointer per code, to a byte per pixel row). The right cell's edges count $10 further.
 *   - first edge >= the column: the cell is passed, go up one row (DP $68 - $10, $56 + the row stride $0F46);
 *   - else second edge >= the column: C clear (the point touches the shape);
 *   - else (or code 0) the next cell, and after the right cell the row above.
 * When the row would go above the cell's top (DP $68 - $10 < 0): C set. At most two rows (DP $68 starts at 6..$15).
 *
 * DB is $90 inside (the profiles are ROM), the caller's on return; N Z from that PLB. The edge reads at
 * $90:9649-$97CA. The long pointer [$56] uses the caller's bank byte in DP $58.
 */

/*
 * Routine Rating & Verification:
 * - Target Routine:   entity_screen_tile_projection ($909561) [RTL]
 * - Test Method:      G1 differential testing (trampoline + 4th MB bridge in snes9x / cpu65816)
 * - Initial ROM ASM:  115 instructions (232 bytes)
 * - Compiled C ASM:   586 instructions [Calypsi 65816 -O1 --speed]
 * - Code Expansion:   5.1x instructions vs ROM
 * - ASM Closeness:    100% state parity per call (A, X, Y, S, D, DB, P, WRAM, I/O order match ROM)
 * - Rating Hash:      b7aa76a6c6ef14c2
 * - Rating Status:    VALID (unmodified since rating)
 */
#include "soe.h"
#include "soe_ram.h"

void eval_tile_collision_bind(soe_regs r);

#define FIRST_EDGE_PROFILES  0x97D5u   /* bank $90 (DB): a word pointer per geometry code */
#define SECOND_EDGE_PROFILES 0x97F5u
#define CELL_COLLISION_WORD  0x7F0004u /* + the metatile's offset: its collision word */

#define DP_ENTITY      0x4C
#define DP_POINT_X     0x46
#define DP_POINT_Y     0x48
#define DP_TILE_WORD   0x50
#define DP_CELL        0x56            /* [$56]: the cell's word in the room grid, bank DP $58 */
#define DP_CELL_COLUMN 0x66
#define DP_CELL_ROW    0x68

static uint32_t cell_ptr(soe_regs r)
{
    return (uint32_t)DP8(r, DP_CELL + 2) << 16 | DP16(r, DP_CELL);
}

/** [$56],y / TAX / LDA $7F0004,x / STA $50 / JSL eval_tile_collision: Z set when the cell is open. */
static void evaluate_cell(soe_regs r, uint16_t word_offset)
{
    uint16_t metatile = LONG16((cell_ptr(r) + word_offset) & 0xFFFFFFu);

    r->x = metatile;
    r->a = LONG16(CELL_COLLISION_WORD + metatile);
    soe_nz16(r, r->a);
    DP16(r, DP_TILE_WORD) = r->a;
    eval_tile_collision_bind(r);
}

/** ASL; TAX (the geometry code x 2, done once per cell by the caller) then LDA $68; CLC; ADC profiles,x; TAY;
 *  LDA $0000,y; AND #$FF: the edge of this pixel row. Leaves C from the ADC (the right cell's ADC #$10 takes it in). */
static uint16_t edge_at_row(soe_regs r, uint16_t profiles)
{
    uint16_t y, a;

    soe_carry(r, false);
    y = soe_adc16(r, DP16(r, DP_CELL_ROW), ABS16(r, (uint16_t)(profiles + r->x)));
    r->y = y;
    a = (uint16_t)(ABS16(r, y) & 0x00FF);
    soe_nz16(r, a);
    return a;
}

/** CMP $66: the BPL that follows tests N. */
static bool edge_reaches_column(soe_regs r, uint16_t edge)
{
    r->a = edge;
    soe_cmp16(r, edge, DP16(r, DP_CELL_COLUMN));
    return !(r->p & SOE_N);
}

static void geometry_index(soe_regs r)
{
    soe_carry(r, (r->a & 0x8000) != 0);                      /* ASL A; TAX */
    r->a = (uint16_t)(r->a << 1);
    soe_nz16(r, r->a);
    r->x = r->a;
}

SOE_BIND(entity_screen_tile_projection, 0x909561, RTL)
{
    uint8_t caller_db = r->db;
    uint16_t x, y, a, row;
    bool clear;

    SOE_AT(0x9561);
    r->db = 0x90;                                            /* PHB; PHK; PLB */
    r->y = DP16(r, DP_ENTITY);

    /* the room's bounds */
    y = DP16(r, DP_POINT_Y);
    r->a = y;
    soe_cmp16(r, y, ABS16(r, VIEWPORT_CULL_MIN_Y_ADDR));
    if (r->p & SOE_N) { SOE_AT(0x9590); goto outside; }
    SOE_AT(0x956D);
    soe_cmp16(r, y, ABS16(r, VIEWPORT_CULL_MAX_Y_ADDR));
    if (!(r->p & SOE_N)) { SOE_AT(0x9590); goto outside; }
    SOE_AT(0x9572);
    soe_carry(r, true);
    row = soe_sbc16(r, y, 0x0003);
    row = (uint16_t)((row >> 3) & 0x00FE);                   /* LSR x3, AND #$FE (their C: the next CMP's) */
    a =(uint16_t)((uint16_t)(row << 8) | ABS16(r, ROOM_METATILE_WIDTH_ADDR));   /* XBA; ORA $08EE */
    soe_io_write16(0x004202, a);                             /* the width x the row */
    x = DP16(r, DP_POINT_X);
    r->a = x;
    soe_cmp16(r, x, ABS16(r, VIEWPORT_CULL_MIN_X_ADDR));
    if (r->p & SOE_N) { SOE_AT(0x9590); goto outside; }
    SOE_AT(0x958B);
    soe_cmp16(r, x, ABS16(r, VIEWPORT_CULL_MAX_X_ADDR));
    if (!(r->p & SOE_N)) goto outside;                       /* falls into $9590 */
    SOE_AT(0x9593);

    /* the cell under (x - 8, y - 3) */
    a = (uint16_t)(((uint16_t)((x >> 3) - 1u)) & 0x00FE);
    soe_carry(r, false);
    a = soe_adc16(r, a, soe_io_read16(0x004216));
    DP16(r, DP_CELL) = a;
    soe_carry(r, true);
    a = soe_sbc16(r, y, 0x0003);
    a = (uint16_t)(a & 0x000F);
    soe_carry(r, false);
    DP16(r, DP_CELL_ROW) = soe_adc16(r, a, 0x0006);
    soe_carry(r, true);
    a = soe_sbc16(r, x, 0x0008);
    a = (uint16_t)(a & 0x000F);
    soe_carry(r, false);
    a = soe_adc16(r, a, 0x0010);
    r->a = a;
    soe_nz16(r, a);
    DP16(r, DP_CELL_COLUMN) = a;

    for (;;) {
        uint16_t edge;

        SOE_AT(0x95BF);
        /* the cell itself */
        evaluate_cell(r, 0);
        if (r->p & SOE_Z) {
            SOE_AT(0x95F2);
        } else {
            SOE_AT(0x95CE);
            geometry_index(r);
            edge = edge_at_row(r, FIRST_EDGE_PROFILES);
            SOE_LOAD(0x95D3, r->y);                          /* the row in bank $90's ROM: FastROM for the walk */
            if (edge_reaches_column(r, edge)) { SOE_AT(0x962E); goto row_above; }
            SOE_AT(0x95E1);
            edge = edge_at_row(r, SECOND_EDGE_PROFILES);
            SOE_LOAD(0x95E4, r->y);
            if (edge_reaches_column(r, edge)) { SOE_AT(0x9643); clear = false; break; }
            SOE_AT(0x95F2);
        }
        /* its right neighbour: the edges count $10 further (ADC #$10 with the profile ADC's carry) */
        r->y = 0x0002;
        evaluate_cell(r, 2);
        if (r->p & SOE_Z) { SOE_AT(0x962E); goto row_above; }
        SOE_AT(0x9604);
        geometry_index(r);
        edge = edge_at_row(r, FIRST_EDGE_PROFILES);
        SOE_LOAD(0x9609, r->y);
        edge = soe_adc16(r, edge, 0x0010);
        if (edge_reaches_column(r, edge)) { SOE_AT(0x962E); goto row_above; }
        SOE_AT(0x961A);
        edge = edge_at_row(r, SECOND_EDGE_PROFILES);
        SOE_LOAD(0x961D, r->y);
        edge = soe_adc16(r, edge, 0x0010);
        if (edge_reaches_column(r, edge)) { SOE_AT(0x9643); clear = false; break; }
        SOE_AT(0x962E);
    row_above:
        soe_carry(r, true);
        a = soe_sbc16(r, DP16(r, DP_CELL_ROW), 0x0010);
        r->a = a;
        if (a & 0x8000) { SOE_AT(0x9646); clear = true; break; }
        SOE_AT(0x9636);
        DP16(r, DP_CELL_ROW) = a;
        soe_carry(r, false);
        a = soe_adc16(r, DP16(r, DP_CELL), ABS16(r, ROOM_TILE_WIDTH_ADDR));
        r->a = a;
        DP16(r, DP_CELL) = a;
    }
    r->db = caller_db;                                       /* PLB */
    soe_nz8(r, caller_db);
    soe_carry(r, clear);
    return;

outside:
    r->db = caller_db;                                       /* PLB; CLC */
    soe_nz8(r, caller_db);
    soe_carry(r, false);
}
