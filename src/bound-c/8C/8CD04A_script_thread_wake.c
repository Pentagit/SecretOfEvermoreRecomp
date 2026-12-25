/*
 * $8C:D04A script_thread_wake_busy_bits, $8C:D065 script_thread_wake_camera_still and $8C:D086 script_thread_wake_bytes_match
 * (knowledge entries of those names), RTS, 16-bit A, X, Y; with their common end $D096 and script_thread_resume $D09C.
 *
 * What a sleeping script thread waits for. Once a tick the scheduler calls the thread's test with Y = its record. While the
 * test says no it just returns. When it says yes the thread is running again (state 2 in record + 3), its script pointer
 * (record + 0, 24-bit) goes to DP $82, and the opcode dispatcher at $D0A6 goes on with it and returns for it.
 *   $D04A  one of the busy bits it waits for (record + 5) is set in record + 9: the common bits are cleared and it wakes;
 *   $D065  the camera's target (DP $BF, $C1, low bytes) is where it was a tick ago (record + 5, + 6);
 *   $D086  two bytes are equal, $107E and $10CE at the index in record + 5: a map object has reached its wanted state.
 */

/*
 * Routine Rating & Verification:
 * - Target Routine:   script_thread_wake_busy_bits ($8CD04A) [RTS]
 * - Test Method:      G1 differential testing (trampoline + 4th MB bridge in snes9x / cpu65816)
 * - Initial ROM ASM:  27 instructions (63 bytes)
 * - Compiled C ASM:   436 instructions [Calypsi 65816 -O1 --speed]
 * - Code Expansion:   16.1x instructions vs ROM
 * - ASM Closeness:    100% state parity per call (A, X, Y, S, D, DB, P, WRAM, I/O order match ROM)
 * - Rating Hash:      786aff3267378c1c
 * - Rating Status:    VALID (unmodified since rating)
 */
#include "soe.h"
#include "soe_ram.h"

#define THREAD_SCRIPT     0x00u     /* 24-bit */
#define THREAD_STATE      0x03u
#define THREAD_OPERAND    0x05u
#define THREAD_BUSY_BITS  0x09u
#define THREAD_RUNNING    0x0002u

#define DP_SCRIPT_PC      0x82      /* 24-bit */
#define DP_CAMERA_X       0xBF
#define DP_CAMERA_Y       0xC1

/** $D096: the thread runs again, from its script pointer. The dispatcher finishes the routine. */
static void run_again(soe_regs r)
{
    ABSI16(r, THREAD_STATE, r->y) = THREAD_RUNNING;
    DP16(r, DP_SCRIPT_PC) = ABSI16(r, THREAD_SCRIPT, r->y);
    r->a = ABSI16(r, THREAD_SCRIPT + 1u, r->y);
    DP16(r, DP_SCRIPT_PC + 1) = r->a;
    soe_nz16(r, r->a);
    soe_call_rts(0x8CD0A6u, r);                             /* script_vm_opcode_dispatch */
}

SOE_BIND(script_thread_wake_busy_bits, 0x8CD04A, RTS)
{
    SOE_AT(0xD04A);
    r->a = ABSI16(r, THREAD_OPERAND, r->y) & ABSI16(r, THREAD_BUSY_BITS, r->y);
    soe_nz16(r, r->a);
    if (r->a == 0) return;
    SOE_AT(0xD053);
    ABSI16(r, THREAD_BUSY_BITS, r->y) ^= r->a;
    run_again(r);
}

SOE_BIND(script_thread_wake_camera_still, 0x8CD065, RTS)
{
    bool still;

    SOE_AT(0xD065);
    soe_set_a8(r, DP8(r, DP_CAMERA_X));
    soe_cmp8(r, SOE_A8(r), ABSI8(r, THREAD_OPERAND, r->y));
    still = (r->p & SOE_Z) != 0;
    if (still) {
        SOE_AT(0xD06E);
        soe_set_a8(r, DP8(r, DP_CAMERA_Y));
        soe_cmp8(r, SOE_A8(r), ABSI8(r, THREAD_OPERAND + 1u, r->y));
        if (r->p & SOE_Z) {
            SOE_AT(0xD082);
            run_again(r);
            return;
        }
    }
    SOE_AT(0xD075);
    ABSI8(r, THREAD_OPERAND, r->y) = DP8(r, DP_CAMERA_X);
    soe_set_a8(r, DP8(r, DP_CAMERA_Y));
    ABSI8(r, THREAD_OPERAND + 1u, r->y) = SOE_A8(r);
    soe_nz8(r, SOE_A8(r));
}

SOE_BIND(script_thread_wake_bytes_match, 0x8CD086, RTS)
{
    SOE_AT(0xD086);
    r->x = ABSI16(r, THREAD_OPERAND, r->y);
    soe_set_a8(r, ABSI8(r, TERRAIN_FRAME_INDICES_ADDR, r->x) ^ ABSI8(r, TERRAIN_THRESHOLDS_ADDR, r->x));
    soe_nz8(r, SOE_A8(r));
    if (SOE_A8(r) != 0) return;
    SOE_AT(0xD096);
    run_again(r);
}
