/*
 * $90:DE5E projectile_pool_update (knowledge/routines/projectile_pool_update.md), RTL, 16-bit A, X, Y.
 *
 * Runs every live projectile once a frame. The pool is 8 records of $2C bytes from $6387 (DB-relative: the caller's DB,
 * $7E from the entity pass) up to $64E7. A record is live when its +$10 (the owner) is not 0: then DP $4C = the owner
 * and its kind's handler runs, JSR ($D967,x) with X = its +$26 (an even index), A = Y = the record.
 *
 * Leaves A = $64E7 with C set and N Z from the last CMP; X and Y as the last live record's handler (or the empty
 * record's load) left them, Y = a record.
 */

/*
 * Routine Rating & Verification:
 * - Target Routine:   projectile_pool_update ($90DE5E) [RTL]
 * - Test Method:      G1 differential testing (trampoline + 4th MB bridge in snes9x / cpu65816)
 * - Initial ROM ASM:  14 instructions (29 bytes)
 * - Compiled C ASM:   176 instructions [Calypsi 65816 -O1 --speed]
 * - Code Expansion:   12.6x instructions vs ROM
 * - ASM Closeness:    100% state parity per call (A, X, Y, S, D, DB, P, WRAM, I/O order match ROM)
 * - Rating Hash:      96c21d41db098203
 * - Rating Status:    VALID (unmodified since rating)
 */
#include "soe.h"
#include "soe_ram.h"

#define PROJECTILE_POOL_FIRST     0x6387u
#define PROJECTILE_RECORD_SIZE    0x002Cu
#define PROJECTILE_POOL_END       PROJECTILE_POOL_POST_BUFFER_ADDR
#define PROJECTILE_OWNER_OFF      0x10u
#define PROJECTILE_KIND_OFF       0x26u   /* index into the handler table */
#define PROJECTILE_KIND_HANDLERS  0x90D967u

#define DP_ACTOR 0x4C

SOE_BIND(projectile_pool_update, 0x90DE5E, RTL)
{
    uint16_t slot = PROJECTILE_POOL_FIRST, owner, kind;

    SOE_AT(0xDE5E);
    for (;;) {
        SOE_AT(0xDE61);
        r->a = slot;
        r->y = slot;                                         /* TAY */
        owner = ABSI16(r, PROJECTILE_OWNER_OFF, slot);
        r->x = owner;
        soe_nz16(r, owner);
        if (owner == 0) {
            SOE_AT(0xDE71);
        } else {
            SOE_AT(0xDE67);
            DP16(r, DP_ACTOR) = owner;
            kind = ABSI16(r, PROJECTILE_KIND_OFF, slot);
            r->x = kind;
            soe_nz16(r, kind);
            SOE_LOAD(0xDE69, kind);
            SOE_PUSH(0xDE6C, slot);                          /* PHY */
            soe_call_rts(0x900000u | ROM16(PROJECTILE_KIND_HANDLERS + kind), r);
            /* PLA: A = the record again */
        }
        soe_carry(r, false);
        slot = soe_adc16(r, slot, PROJECTILE_RECORD_SIZE);
        r->a = slot;
        soe_cmp16(r, slot, PROJECTILE_POOL_END);
        if (r->p & SOE_C) break;                             /* BCC $DE61 */
    }
}
