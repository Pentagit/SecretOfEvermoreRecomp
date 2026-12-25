/*
 * $8C:D05C script_thread_wake_trigger_done, RTS, 16-bit A, 16-bit X and Y.
 * Thread state 8 (waiting for the step-on trigger script): wake when $2429 changes.
 *
 * The scheduler handler for a thread in state 8, started by `wait(1)`. It compares the active step-on trigger script id
 * `$7E:2429` (TRIGGER_SCRIPT_LOCK) with the value stored in slot `+5`; while they are equal the thread keeps waiting,
 * and when `$2429` differs it takes the wake path `$8C:D096`.
 *
 * Drafted from the asm by tools/c-to-rom/draft.mts; the description is the knowledge entry's (confirmed).
 */
#include "soe.h"
#include "soe_ram.h"

SOE_WRAM_DB(script_thread_wake_trigger_done)

SOE_BIND(script_thread_wake_trigger_done, 0x8CD05C, RTS)
{
    SOE_AT(0xD05C);
    r->a = ABS16(r, TRIGGER_SCRIPT_LOCK_ADDR);
    soe_cmp16(r, r->a, ABSI16(r, 0x0005u, r->y));
    if (r->a != ABSI16(r, 0x0005u, r->y)) {
        SOE_AT(0xD096);
        ABSI16(r, 0x0003u, r->y) = 2u;
        DP16(r, 0x82u) = ABSI16(r, DIRECT_PAGE_BLOCK_ADDR, r->y);
        r->a = ABSI16(r, 0x0001u, r->y);
        DP16(r, 0x83u) = r->a;
        soe_nz16(r, r->a);
        do {
            SOE_AT_LOOP(0xD0A6, r);
            r->a = LONG16(SOE_DPPTR(r, 0x82u));
            DP16(r, 0x82u)++;
            r->a = (uint16_t)((r->a & 0x00FFu) << 1);
            r->x = r->a;
            SOE_LOAD(0xD0AE, r->x);
            soe_nz16(r, r->x);
            soe_carry(r, false);
            soe_call_rts(0x8C0000u | LONG16(0x8C0000u | (0xE8BDu + r->x)), r);
        } while (r->p & SOE_C);
        SOE_AT(0xD0B4);
        r->a = DP16(r, 0x83u);
        soe_nz16(r, r->a);
        if (r->a == 0) {
            SOE_AT(0xD0C2);
            return;
        }
        SOE_AT(0xD0B8);
        r->x = DP16(r, 0x7Eu);
        SOE_LOAD(0xD0B8, r->x);
        ABSI16(r, 0x0001u, r->x) = r->a;
        r->a = DP16(r, 0x82u);
        ABSI16(r, DIRECT_PAGE_BLOCK_ADDR, r->x) = r->a;
        soe_nz16(r, r->a);
        SOE_AT(0xD0C2);
        return;
    }
    SOE_AT(0xD064);
}
