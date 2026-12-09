/*
 * $90:98FA hud_compass_needle_update (knowledge/routines/hud_compass_needle_update.md), RTS, 16-bit A, X, Y.
 *
 * The old name is wrong: this is the field's BG tilemap streamer, once a frame. For BG1, then BG2, it takes the metatile
 * window from the layer's scroll shadows (left = HOFS >> 4, top = (VOFS + 1) >> 4), and the move since last frame:
 *   DP $46 / $48 = the new left / top, DP $0A / $0C = new - old (0 = no move);
 *   the window: left and right = left + $0FAC (the row's cells), top and bottom = top + $F;
 * then $90:999C builds the newly exposed row and $90:99FB the newly exposed column (each does nothing when its delta
 * is 0) from the room grid through the layer's word table [$26] (bank $7F: BG1 from $7F:0000, BG2 from $7F:0002),
 * into the buffers $097A / $08FA (BG1) and $09BA / $093A (BG2). DP $04 = the tile word's high bits: 0 for BG1, $0400
 * for BG2. The BG2 column is a tail (JMP $99FB): its RTS is this routine's.
 *
 * Registers and flags out: the column builder's.
 */

/*
 * Routine Rating & Verification:
 * - Target Routine:   hud_compass_needle_update ($9098FA) [RTS]
 * - Test Method:      G1 differential testing (trampoline + 4th MB bridge in snes9x / cpu65816)
 * - Initial ROM ASM:  144 instructions (296 bytes)
 * - Compiled C ASM:   131 instructions [Calypsi 65816 -O1 --speed]
 * - Code Expansion:   0.9x instructions vs ROM
 * - ASM Closeness:    100% state parity per call (A, X, Y, S, D, DB, P, WRAM, I/O order match ROM)
 * - Rating Hash:      d7c6db2988e30f4b
 * - Rating Status:    VALID (unmodified since rating)
 */
#include "soe.h"
#include "soe_ram.h"

void room_tilemap_layer2_parallax_offset_calc_bind(soe_regs r);    /* $90:999C: the exposed row */
void room_collision_word_fetch_at_pixel_coords_bind(soe_regs r);   /* $90:99FB: the exposed column */

#define BG1_ROW_BUFFER     0x097Au
#define BG1_COLUMN_BUFFER  0x08FAu
#define BG2_ROW_BUFFER     0x09BAu
#define BG2_COLUMN_BUFFER  0x093Au
#define WINDOW_CELLS_WIDE  ROOM_PALETTE_GROUP_ID_ADDR   /* $0FAC: cells in a row, added to the left edge */
#define WINDOW_CELLS_TALL  0x000Fu
#define BG2_TILE_HIGH_BITS 0x0400u

#define DP_LEFT        0x46
#define DP_TOP         0x48
#define DP_LEFT_MOVED  0x0A
#define DP_TOP_MOVED   0x0C
#define DP_TILE_HIGH   0x04
#define DP_WORDS       0x26   /* [$26]: the layer's metatile words, bank $28 */
#define DP_BUFFER      0x2E

/** LDA scroll; (INC A;) LSR x4; STA dp; SEC; SBC old; STA moved; LDA dp; STA old; CLC: the new edge, the old edge
 *  stored. Returns the edge with C clear (the caller's ADC follows). */
static uint16_t window_edge(soe_regs r, uint16_t scroll, bool round_up, uint8_t dp, uint8_t moved_dp, uint16_t old_addr)
{
    uint16_t edge = ABS16(r, scroll);

    if (round_up) edge = (uint16_t)(edge + 1u);
    edge = (uint16_t)(edge >> 4);
    DP16(r, dp) = edge;
    soe_carry(r, true);
    DP16(r, moved_dp) = soe_sbc16(r, edge, ABS16(r, old_addr));
    r->a = edge;
    soe_nz16(r, edge);
    ABS16(r, old_addr) = edge;
    soe_carry(r, false);
    return edge;
}

/** One layer's window: left/right then top/bottom. */
static void layer_window(soe_regs r, uint16_t hofs, uint16_t vofs, uint16_t left, uint16_t right, uint16_t top,
                         uint16_t bottom)
{
    uint16_t a;

    a = window_edge(r, hofs, false, DP_LEFT, DP_LEFT_MOVED, left);
    ABS16(r, right) = soe_adc16(r, a, ABS16(r, WINDOW_CELLS_WIDE));
    a = window_edge(r, vofs, true, DP_TOP, DP_TOP_MOVED, top);
    a = soe_adc16(r, a, WINDOW_CELLS_TALL);
    r->a = a;
    ABS16(r, bottom) = a;
}

static void set_buffer(soe_regs r, uint16_t buffer)
{
    r->a = buffer;
    soe_nz16(r, buffer);
    DP16(r, DP_BUFFER) = buffer;
}

SOE_BIND(hud_compass_needle_update, 0x9098FA, RTS)
{
    SOE_AT(0x98FA);
    /* BG1 */
    layer_window(r, PPU_SHADOW_BG1HOFS_ADDR, PPU_SHADOW_BG1VOFS_ADDR, MINIMAP_RADAR_WINDOW_LEFT_ADDR,
                 MINIMAP_RADAR_WINDOW_RIGHT_ADDR, MINIMAP_RADAR_WINDOW_TOP_ADDR, MINIMAP_RADAR_WINDOW_BOTTOM_ADDR);
    DP16(r, DP_TILE_HIGH) = 0;
    DP16(r, DP_WORDS + 1) = 0x7F00;                          /* LDA #$7F00; STA $27: bank $7F in $28 */
    DP16(r, DP_WORDS) = 0;                                   /* STZ $26 (and $27) */
    set_buffer(r, BG1_ROW_BUFFER);
    room_tilemap_layer2_parallax_offset_calc_bind(r);
    set_buffer(r, BG1_COLUMN_BUFFER);
    room_collision_word_fetch_at_pixel_coords_bind(r);

    /* BG2 */
    layer_window(r, PPU_SHADOW_BG2HOFS_ADDR, PPU_SHADOW_BG2VOFS_ADDR, BG2_METATILE_VIEWPORT_LEFT_ADDR,
                 BG2_METATILE_VIEWPORT_RIGHT_ADDR, BG2_METATILE_VIEWPORT_TOP_ADDR, BG2_METATILE_VIEWPORT_BOTTOM_ADDR);
    DP16(r, DP_TILE_HIGH) = BG2_TILE_HIGH_BITS;
    DP16(r, DP_WORDS) = 0x0002;
    r->a = 0x0002;
    soe_nz16(r, 0x0002);
    set_buffer(r, BG2_ROW_BUFFER);
    room_tilemap_layer2_parallax_offset_calc_bind(r);
    set_buffer(r, BG2_COLUMN_BUFFER);
    room_collision_word_fetch_at_pixel_coords_bind(r);       /* JMP $99FB */
}
