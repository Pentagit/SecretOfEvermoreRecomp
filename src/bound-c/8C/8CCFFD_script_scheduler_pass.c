/*
 * $8C:CFFD script_scheduler_pass, RTL, 16-bit A, 16-bit X and Y.
 * Script scheduler — one pass over every running script thread.
 *
 * One pass per field tick. Threads run in run-list order; each runs until an instruction handler returns carry clear
 * (its turn is over) — carry set means the next instruction follows at once. The handler for a thread is picked by its
 * slot state (`+3`) from the word table at `$8C:D029`:
 *
 * Drafted from the asm by tools/c-to-rom/draft.mts; the description is the knowledge entry's (confirmed).
 */
#include "soe.h"
#include "soe_ram.h"

SOE_OWN_DB(script_scheduler_pass)

SOE_BIND(script_scheduler_pass, 0x8CCFFD, RTL)
{
    uint8_t caller_db;

    SOE_AT(0xCFFD);
    r->a = ABS16(r, DISPATCH_MUTEX_LOCK_ADDR);
    soe_nz16(r, r->a);
    if (r->a != 0) {
        SOE_AT(0xD028);
        return;
    }
    SOE_AT(0xD002);
    r->a++;
    ABS16(r, DISPATCH_MUTEX_LOCK_ADDR) = r->a;
    caller_db = r->db;
    r->db = 0x7Eu;
    r->x = 0u;
    soe_nz16(r, r->x);
    for (;;) {
        SOE_AT_LOOP(0xD01F, r);
        r->y = RAM16(SCRIPT_SLOT_QUEUE_TAIL_ADDR + r->x);
        if (r->y == 0) {
            break;
        }
        SOE_AT(0xD011);
        DP16(r, 0x80u) = r->x;
        DP16(r, 0x7Eu) = r->y;
        r->x = RAM16(0x0003u + r->y);
        SOE_LOAD(0xD015, r->x);
        soe_nz16(r, r->x);
        soe_call_rts(0x8C0000u | LONG16(0x8C0000u | (0xD029u + r->x)), r);
        r->x = (uint16_t)(DP16(r, 0x80u) + 2u);
        soe_nz16(r, r->x);
    }
    SOE_AT(0xD024);
    RAM16(DISPATCH_MUTEX_LOCK_ADDR) = 0u;
    r->db = caller_db;
    soe_nz8(r, caller_db);
    SOE_AT(0xD028);
}
