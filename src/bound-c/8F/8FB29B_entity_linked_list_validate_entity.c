/*
 * $8F:B29B entity_linked_list_validate_entity (knowledge/routines/entity_linked_list_validate_entity.md), RTS, 16-bit A, X, Y.
 *
 * Move active entity $4C to front of linked list rooted at anchor:
 * In: X = current search node / anchor, Y = list anchor head.
 * 1. Pushes Y (list anchor).
 * 2. Traverses forward pointer chain +$5E,X; if chain ends with 0 without finding $4C, triggers BRK/STP.
 * 3. When found (Y == $4C):
 *    - CPY $4C sets carry flag (Y >= $4C).
 *    - Unlinks node: prev->next = curr->next.
 *    - Pulls anchor into X.
 *    - Slices node to head: curr->next = anchor->next; anchor->next = curr.
 * Leaves A = curr, X = anchor, Y = curr, N Z from curr, Carry = 1 from CPY.
 */

/*
 * Routine Rating & Verification:
 * - Target Routine:   entity_linked_list_validate_entity ($8FB29B) [RTS]
 * - Test Method:      G1 differential testing (trampoline + 4th MB bridge in snes9x / cpu65816)
 * - Initial ROM ASM:  17 instructions (36 bytes)
 * - Compiled C ASM:   267 instructions [Calypsi 65816 -O1 --speed]
 * - Code Expansion:   15.7x instructions vs ROM
 * - ASM Closeness:    100% state parity per call (A, X, Y, S, D, DB, P, WRAM, I/O order match ROM)
 * - Rating Hash:      82757f6b6d8a21a7
 * - Rating Status:    VALID (unmodified since rating)
 */
#include "soe.h"

SOE_BIND(entity_linked_list_validate_entity, 0x8FB29B, RTS)
{
    const uint16_t anchor = r->y;                            /* PHY: pulled into X at the end */
    const uint16_t target = DP16(r, 0x4C);
    uint16_t prev = r->x, curr;

    SOE_AT(0xB29B);
    curr = ABSI16(r, 0x005E, prev);
    r->y = curr;
    soe_nz16(r, curr);
    if (curr == 0) {                                         /* an empty list: the asm's BRK */
        SOE_AT(0xB2AB);
        soe_stp();
        return;
    }
    for (;;) {
        SOE_AT(0xB2A1);   /* at the top: the entry falls into $B2A1, so a mark at the end of the body would stand for
                           * that fall-in and the walk would charge one pass too few */
        soe_cmp16(r, curr, target);                          /* CPY $4C */
        if (curr == target) {
            SOE_AT(0xB2AC);
            break;
        }
        prev = curr;                                         /* TYX */
        r->x = prev;
        curr = ABSI16(r, 0x005E, prev);
        r->y = curr;
        soe_nz16(r, curr);
        if (curr == 0) {                                     /* $4C is not in the list: BRK */
            SOE_AT(0xB2AB);
            soe_stp();
            return;
        }
    }

    ABSI16(r, 0x005E, prev) = ABSI16(r, 0x005E, curr);       /* prev->next = curr->next */
    r->x = anchor;                                           /* PLX */
    ABSI16(r, 0x005E, curr) = ABSI16(r, 0x005E, anchor);     /* curr->next = anchor->next */
    r->a = curr;                                             /* TYA: N Z from curr; C stays CPY's (set) */
    soe_nz16(r, curr);
    ABSI16(r, 0x005E, anchor) = curr;                        /* anchor->next = curr */
}
