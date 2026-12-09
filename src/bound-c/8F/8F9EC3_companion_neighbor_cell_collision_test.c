/*
 * $8F:9EC3 companion_neighbor_cell_collision_test (knowledge/routines/companion_neighbor_cell_collision_test.md), RTS,
 * 16-bit A, X, Y.
 *
 * Can the follower take one metatile step from the cell ($66, $67) in direction A (an even index 0..$E, the order of
 * companion_metatile_raycast_line_stepper: 0 up, 2 up-right, 4 right, 6 down-right, 8 down, $A down-left, $C left,
 * $E up-left)? First the map's edge: a step that would leave column or row 0..$FF is refused at once (C clear, A = the
 * direction). Otherwise it is the line stepper's walk of one step from $9F14 on (C set when the step can be taken,
 * clear when not), the stepper's own stack pair (direction, 1) pushed here.
 *
 * The edge tests go through the table at $8F:A3E8, eight handlers that share their tails; any other A jumps through
 * whatever follows the table, which no caller passes and this C does not describe.
 * SOE_FUZZ_A(0xFFF1, 0x0000)
 */

/*
 * Routine Rating & Verification:
 * - Target Routine:   companion_neighbor_cell_collision_test ($8F9EC3) [RTS]
 * - Test Method:      G1 differential testing (trampoline + 4th MB bridge in snes9x / cpu65816)
 * - Initial ROM ASM:  5 instructions (10 bytes)
 * - Compiled C ASM:   206 instructions [Calypsi 65816 -O1 --speed]
 * - Code Expansion:   41.2x instructions vs ROM
 * - ASM Closeness:    100% state parity per call (A, X, Y, S, D, DB, P, WRAM, I/O order match ROM)
 * - Rating Hash:      fe280177b728ae09
 * - Rating Status:    VALID (unmodified since rating)
 */
#include "soe.h"
#include "soe_ram.h"
#include "raycast.h"

#define DP_CELL_COLUMN 0x66
#define DP_CELL_ROW    0x67

enum { STEP_UP = 0x0, STEP_UP_RIGHT = 0x2, STEP_RIGHT = 0x4, STEP_DOWN_RIGHT = 0x6,
       STEP_DOWN = 0x8, STEP_DOWN_LEFT = 0xA, STEP_LEFT = 0xC, STEP_UP_LEFT = 0xE };

/** LDA dp (8-bit): true when the cell byte is 0, the first column or row. */
static bool at_first(soe_regs r, uint8_t dp)
{
    uint8_t v = DP8(r, dp);

    soe_set_a8(r, v);
    soe_nz8(r, v);
    return v == 0;
}

/** LDA dp; INC A (8-bit): true when the cell byte is $FF, the last column or row. */
static bool at_last(soe_regs r, uint8_t dp)
{
    uint8_t v = (uint8_t)(DP8(r, dp) + 1u);

    soe_set_a8(r, v);
    soe_nz8(r, v);
    return v == 0;
}

SOE_BIND(companion_neighbor_cell_collision_test, 0x8F9EC3, RTS)
{
    uint16_t direction = r->a;
    bool blocked;
    RaycastLoop l;

    SOE_AT(0x9EC3);
    SOE_PUSH(0x9EC3, direction);                             /* PHA; PEA $0001: the stepper's (direction, steps) */
    r->x = direction;                                        /* TAX */
    r->p |= SOE_M;                                           /* SEP #$20 */

    /* JMP ($A3E8,x). A handler whose first test passes falls into the next one's code: the fall-through is marked,
     * since both tests branch to $9EFF. */
    switch (direction) {
    case STEP_UP_LEFT:
        SOE_AT(0x9ECD);
        if (at_first(r, DP_CELL_COLUMN)) { blocked = true; break; }
        SOE_AT(0x9ED1);
        blocked = at_first(r, DP_CELL_ROW);
        break;
    case STEP_UP:
        SOE_AT(0x9ED1);
        blocked = at_first(r, DP_CELL_ROW);
        break;
    case STEP_DOWN_RIGHT:
        SOE_AT(0x9ED8);
        if (at_last(r, DP_CELL_COLUMN)) { blocked = true; break; }
        SOE_AT(0x9EDD);
        blocked = at_last(r, DP_CELL_ROW);
        break;
    case STEP_DOWN:
        SOE_AT(0x9EDD);
        blocked = at_last(r, DP_CELL_ROW);
        break;
    case STEP_UP_RIGHT:
        SOE_AT(0x9EE5);
        if (at_first(r, DP_CELL_ROW)) { blocked = true; break; }
        SOE_AT(0x9EE9);
        blocked = at_last(r, DP_CELL_COLUMN);
        break;
    case STEP_RIGHT:
        SOE_AT(0x9EE9);
        blocked = at_last(r, DP_CELL_COLUMN);
        break;
    case STEP_DOWN_LEFT:
        SOE_AT(0x9EF1);
        if (at_last(r, DP_CELL_ROW)) { blocked = true; break; }
        SOE_AT(0x9EF6);
        blocked = at_first(r, DP_CELL_COLUMN);
        break;
    default: /* STEP_LEFT */
        SOE_AT(0x9EF6);
        blocked = at_first(r, DP_CELL_COLUMN);
        break;
    }
    r->p &= (uint8_t)~SOE_M;                                 /* REP #$20 on both ways */

    if (blocked) {
        SOE_AT(0x9EFF);
        r->a = direction;                                    /* PLA; PLA */
        soe_nz16(r, direction);
        soe_carry(r, false);                                 /* the caller tests C */
        return;
    }
    SOE_AT(0x9EFA);                                          /* JMP $9F14: the stepper, one step */
    l.direction = direction;
    l.steps = 1;
    raycast_first_cell(r);
    while (raycast_step(r, &l)) { }
}
