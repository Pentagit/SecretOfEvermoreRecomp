/*
 * $8D:A099 ring_menu_draw_title_header_marker, $8D:A0B6 ring_menu_draw_cursor_arrow_prompt and $8D:B1B5
 * alchemy_target_cursor_draw (knowledge entries of those names), RTL, 16-bit A, X, Y: menu sprites at fixed places.
 *
 * Each puts a sprite frame's address in DP $26, its place in $02, $04 and its attributes in $06, and ends in the sprite
 * assembler. The one at (234, 136) picks its frame by the low bit of the first word of save RAM ($30:6000: the slot saved
 * last), from the 3-byte pointers at $8D:A0E3.
 */

/*
 * Routine Rating & Verification:
 * - Target Routine:   ring_menu_draw_title_header_marker ($8DA099) [RTL]
 * - Test Method:      G1 differential testing (trampoline + 4th MB bridge in snes9x / cpu65816)
 * - Initial ROM ASM:  11 instructions (29 bytes)
 * - Compiled C ASM:   141 instructions [Calypsi 65816 -O1 --speed]
 * - Code Expansion:   12.8x instructions vs ROM
 * - ASM Closeness:    100% state parity per call (A, X, Y, S, D, DB, P, WRAM, I/O order match ROM)
 * - Rating Hash:      575fec8564ca6676
 * - Rating Status:    VALID (unmodified since rating)
 */
#include "soe.h"

#define DP_X          0x02
#define DP_Y          0x04
#define DP_ATTRIBUTES 0x06
#define DP_SCRATCH    0x12
#define DP_FRAME      0x26          /* 24-bit */
#define SPRITE_BANK   0x00CCu
#define SLOT_FRAMES   0x8DA0E3u
#define SAVE_RAM      0x306000u

void direct_sprite_draw_oam_bind(soe_regs r);                   /* $80:9033 */

/* Only the direct page and save RAM by long address; the assembler sets its own DB. */
SOE_DB_GATE(ring_menu_draw_title_header_marker) { (void)r; return true; }
SOE_DB_GATE(ring_menu_draw_cursor_arrow_prompt) { (void)r; return true; }
SOE_DB_GATE(alchemy_target_cursor_draw) { (void)r; return true; }

static void draw_at(soe_regs r, uint16_t attributes, uint16_t x, uint16_t y)
{
    DP16(r, DP_ATTRIBUTES) = attributes;
    DP16(r, DP_X) = x;
    DP16(r, DP_Y) = y;
    r->a = y;
    soe_nz16(r, y);
    direct_sprite_draw_oam_bind(r);
}

SOE_BIND(ring_menu_draw_title_header_marker, 0x8DA099, RTL)
{
    SOE_AT(0xA099);
    DP16(r, DP_FRAME) = 0x3995;
    DP16(r, DP_FRAME + 2) = SPRITE_BANK;
    draw_at(r, 0x003A, 0x00C2, 0x000E);
}

SOE_BIND(ring_menu_draw_cursor_arrow_prompt, 0x8DA0B6, RTL)
{
    uint16_t slot;

    SOE_AT(0xA0B6);
    slot = LONG16(SAVE_RAM) & 0x0001;
    DP16(r, DP_SCRATCH) = slot;
    soe_carry(r, false);
    r->x = soe_adc16(r, (uint16_t)(slot << 1), slot);
    DP16(r, DP_FRAME) = ROM16(SLOT_FRAMES + r->x);
    DP16(r, DP_FRAME + 1) = ROM16(SLOT_FRAMES + 1u + r->x);
    draw_at(r, 0x003A, 0x00EA, 0x0088);
}

SOE_BIND(alchemy_target_cursor_draw, 0x8DB1B5, RTL)
{
    SOE_AT(0xB1B5);
    DP16(r, DP_FRAME) = 0x39B4;
    DP16(r, DP_FRAME + 2) = SPRITE_BANK;
    draw_at(r, 0x0036, 0x00A0, 0x000E);
}
