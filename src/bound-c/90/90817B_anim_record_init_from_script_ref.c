/*
 * $90:817B anim_record_init_from_script_ref (knowledge/routines/anim_record_init_from_script_ref.md), RTL, 16-bit A, X, Y.
 *
 * In: X = animation offset into $C4:0000 table, Y = entity record (DB-relative).
 * 1. Loads word from $C40000,X and stores to rec+3 (restart offset) and rec+0 (script ptr low word).
 * 2. Stores DP register D to rec+$0E (TDC; STA $000E,y).
 * 3. Switches to 8-bit A (SEP #$20).
 * 4. Loads byte from $C40002,X and stores to rec+2 (script ptr bank).
 * 5. Stores 1 to rec+5 (timer).
 * 6. Switches back to 16-bit A (REP #$20).
 * Leaves A = (D & 0xFF00) | 1, N=0, Z=0.
 */

#include "soe.h"
#include "soe_ram.h"

/* The body is a draft (tools/c-to-rom/draft.mts --replace): the hand-written one was off where the recordings do not go
 * (the recomp's bind check: registers, flags or clocks). */
SOE_BIND(anim_record_init_from_script_ref, 0x90817B, RTL)
{
    SOE_AT(0x817B);
    r->a = ROM16(0xC40000u + r->x);
    ABSI16(r, 0x0003u, r->y) = r->a;
    ABSI16(r, DIRECT_PAGE_BLOCK_ADDR, r->y) = r->a;
    ABSI16(r, 0x000Eu, r->y) = r->d;
    r->a = r->d;
    ABSI8(r, 0x0002u, r->y) = ROM8(0xC40002u + r->x);
    ABSI8(r, 0x0005u, r->y) = 1u;
    soe_set_a8(r, 1u);
    soe_nz8(r, SOE_A8(r));
}
