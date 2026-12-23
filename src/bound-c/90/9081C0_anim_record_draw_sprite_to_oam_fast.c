/*
 * $90:81C0 anim_record_draw_sprite_to_oam_fast (knowledge entry of that name), RTL, 16-bit A, X, Y.
 *
 * Draws the animation record X at the place in DP $02, $04. A = its sprite frame's address with Z as the load left it: 0 is
 * nothing to draw. The frame (bank in record + 8) goes to DP $26, the record's palette bits (+ $0C) into the attributes DP
 * $06, and the sprite assembler does the rest. $90:81BD (anim_record_draw_sprite_to_oam) is one instruction before it, the
 * LDA $0006,x, and falls in.
 */

/*
 * Routine Rating & Verification:
 * - Target Routine:   anim_record_draw_sprite_to_oam_fast ($9081C0) [RTL]
 * - Test Method:      G1 differential testing (trampoline + 4th MB bridge in snes9x / cpu65816)
 * - Initial ROM ASM:  10 instructions (23 bytes)
 * - Compiled C ASM:   178 instructions [Calypsi 65816 -O1 --speed]
 * - Code Expansion:   17.8x instructions vs ROM
 * - ASM Closeness:    100% state parity per call (A, X, Y, S, D, DB, P, WRAM, I/O order match ROM)
 * - Rating Hash:      81c42b2e58053ad6
 * - Rating Status:    VALID (unmodified since rating)
 */
#include "soe.h"
#include "soe_ram.h"

#define DP_ATTRIBUTES 0x06
#define DP_FRAME      0x26          /* 24-bit */

void direct_sprite_draw_oam_bind(soe_regs r);                   /* $80:9033 */

/* The record is read through DB: with a system bank there it lies in ROM (or in the low WRAM mirror). The sprite assembler
 * sets its own DB. */
SOE_DB_GATE(anim_record_draw_sprite_to_oam_fast)
{
    return (r->db & 0x40) != 0 || r->x < 0x1FF0u || (r->x >= 0x8000u && r->x < 0xFFF0u);
}

SOE_BIND(anim_record_draw_sprite_to_oam_fast, 0x9081C0, RTL)
{
    uint8_t attributes;

    SOE_AT(0x81C0);
    if (r->p & SOE_Z) { SOE_AT(0x81EF); return; }
    SOE_AT(0x81C2);
    DP16(r, DP_FRAME) = r->a;
    DP8(r, DP_FRAME + 2) = ABSI8(r, ENTITY_RECORD_SPRITE_BANK_OFF, r->x);
    soe_set_a8(r, ABSI8(r, ENTITY_RECORD_PALETTE_SLOT_OFF, r->x));
    soe_nz8(r, SOE_A8(r));
    attributes = DP8(r, DP_ATTRIBUTES);
    soe_bit_imm(r, SOE_A8(r), attributes);                      /* TSB: Z = no common bit */
    DP8(r, DP_ATTRIBUTES) = attributes | SOE_A8(r);
    direct_sprite_draw_oam_bind(r);
}
