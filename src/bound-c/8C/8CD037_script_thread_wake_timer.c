/*
 * $8C:D037 script_thread_wake_timer (knowledge/routines/script_thread_wake_timer.md),
 * RTS, 16-bit A, X, Y.
 *
 * Compares the 32-bit FIELD_FRAME_COUNTER ($0B19..$0B1C) against a script thread's 32-bit
 * sleep deadline (+$05,y .. +$08,y). If (now - deadline) >= 0 (signed 32-bit), tail-jumps to
 * script_thread_wake_bytes_match+$10 ($8C:D096); otherwise returns.
 */
#include "soe.h"
#include "soe_ram.h"

#define THREAD_DEADLINE_LO 0x0005u
#define THREAD_DEADLINE_HI 0x0007u

SOE_BIND(script_thread_wake_timer, 0x8CD037, RTS)
{
    SOE_AT(0xD037);
    uint16_t y = r->y;
    uint16_t now_lo = ABS16(r, FIELD_FRAME_COUNTER_ADDR);
    uint16_t dl_lo = ABSI16(r, THREAD_DEADLINE_LO, y);
    uint32_t diff_lo = (uint32_t)now_lo - (uint32_t)dl_lo;
    bool borrow = now_lo < dl_lo;

    uint16_t now_hi = ABS16(r, FIELD_FRAME_COUNTER_ADDR + 2u);
    uint16_t dl_hi = ABSI16(r, THREAD_DEADLINE_HI, y);
    uint32_t diff_hi = (uint32_t)now_hi - (uint32_t)dl_hi - (borrow ? 1u : 0u);
    uint16_t res_hi = (uint16_t)diff_hi;
    bool c = (diff_hi <= 0xFFFFu) && (now_hi >= dl_hi + (borrow ? 1u : 0u));

    r->a = res_hi;
    soe_nz16(r, res_hi);
    soe_carry(r, c);
    bool v = ((now_hi ^ dl_hi) & (now_hi ^ res_hi) & 0x8000u) != 0u;
    if (v) r->p |= SOE_V; else r->p &= (uint8_t)~SOE_V;
    if ((res_hi & 0x8000u) == 0u) {
        SOE_AT(0xD047);
        soe_call_rts(0x8CD096u, r);
    }
}
