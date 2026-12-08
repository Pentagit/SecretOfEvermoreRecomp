/*
 * Routine: screen_shake_init_medium_profile ($90:9B3B)
 * Enable the active shake/weather subsystem ($14E4 = 1), set medium shake
 * amplitude/parameters ($7E22FA = $14, $7E22FB = $14), and clear $2417/$2419 through DB. Called with DB $90
 * (replays 01 and 02), where those two stores land on unmapped addresses: dead writes, the camera world origin at
 * $7E:2417/$7E:2419 stays (screen_shake_init_light_profile has the same). Kept as bus accesses through soe_io_*.
 */

/*
 * Routine Rating & Verification:
 * - Target Routine:   screen_shake_init_medium_profile ($909B3B) [RTS]
 * - Test Method:      G1 differential testing (trampoline + 4th MB bridge in snes9x / cpu65816)
 * - Initial ROM ASM:  11 instructions (29 bytes)
 * - Compiled C ASM:   53 instructions [Calypsi 65816 -O1 --speed]
 * - Code Expansion:   4.8x instructions vs ROM
 * - ASM Closeness:    100% state parity per call (A, X, Y, S, D, DB, P, WRAM, I/O order match ROM)
 * - Rating Hash:      316e8780e44f8703
 * - Rating Status:    VALID (unmodified since rating)
 */
#include "soe.h"
#include "soe_ram.h"

SOE_BIND(screen_shake_init_medium_profile, 0x909B3B, RTS) {
    ABS16(r, WEATHER_SYSTEM_ACTIVE_FLAG_ADDR) = 0x0001u;
    RAM8(0x22FAu) = 0x14u;
    RAM8(0x22FBu) = 0x14u;
    soe_io_write16(CAMERA_WORLD_ORIGIN_X_ADDR, 0x0000u);   /* STZ $2417 under DB $90: unmapped */
    soe_io_write16(CAMERA_WORLD_ORIGIN_Y_ADDR, 0x0000u);

    r->a = 0x0014u;
    soe_nz8(r, 0x14u);
    r->p &= (uint8_t)~SOE_M;
}

