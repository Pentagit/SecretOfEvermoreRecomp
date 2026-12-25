/*
 * $8C:81D4 apu_wait_ready_timeout (knowledge/routines/apu_wait_ready_timeout.md), RTS.
 *
 * SPC700 ready state polling loop with 65,536-cycle timeout recovery.
 * Polls APU port $2142 against sequence byte DP $9F.
 * Saves and clears APU communication lock $0E65 during polling, then restores it.
 * Re-synchronizes DP $9F on timeout.
 */

#include "soe.h"
#include "soe_ram.h"

#define APUIO2      0x2142u

/* The body is a draft (tools/c-to-rom/draft.mts --replace): the hand-written one was off where the recordings do not go
 * (the recomp's bind check: registers, flags or clocks). */
SOE_BIND(apu_wait_ready_timeout, 0x8C81D4, RTS)
{
    uint16_t saved_x;
    uint8_t io_value;

    SOE_AT(0x81D4);
    r->p |= SOE_M;
    r->x = ABS16(r, APU_IPC_MUTEX_LOCK_ADDR);
    ABS8(r, APU_IPC_MUTEX_LOCK_ADDR) = 0u;
    saved_x = r->x;
    SOE_PUSH(0x81DE, saved_x);
    soe_set_a8(r, DP8(r, 0x9Fu));
    r->x = 0u;
    soe_nz8(r, SOE_A8(r));
    for (;;) {
        SOE_AT_LOOP(0x81E4, r);
        io_value = soe_db_read8(r, APUIO2);
        soe_cmp8(r, SOE_A8(r), io_value);
        if (SOE_A8(r) == io_value) {
            SOE_AT(0x81F6);
            ABS16(r, APU_IPC_MUTEX_LOCK_ADDR) = saved_x;
            r->p &= (uint8_t)~SOE_M;
            r->x = saved_x;
            soe_nz16(r, r->x);
            return;
        }
        SOE_AT(0x81EE);
        r->x--;
        soe_nz16(r, r->x);
        if (r->x == 0) {
            break;
        }
    }
    SOE_AT(0x81F1);
    soe_set_a8(r, soe_db_read8(r, APUIO2));
    DP8(r, 0x9Fu) = SOE_A8(r);
    SOE_AT(0x81F6);
    ABS16(r, APU_IPC_MUTEX_LOCK_ADDR) = saved_x;
    r->p &= (uint8_t)~SOE_M;
    r->x = saved_x;
    soe_nz16(r, r->x);
}
