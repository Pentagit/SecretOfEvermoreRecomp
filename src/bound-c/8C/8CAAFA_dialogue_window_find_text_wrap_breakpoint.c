/*
 * $8C:AAFA dialogue_window_find_text_wrap_breakpoint, RTL, 16-bit A, 16-bit X and Y.
 * Scan line wrap breakpoint table for dialogue text formatting.
 *
 * Dialogue text line wrap locator. Increments line length target in `<$12`. Scans line break/width table at `$7E:2000,X`
 * until entry >= target length is found, returning the split index in X.
 *
 * Drafted from the asm by tools/c-to-rom/draft.mts; the description is the knowledge entry's (confirmed).
 */
#include "soe.h"
#include "soe_ram.h"

SOE_BIND(dialogue_window_find_text_wrap_breakpoint, 0x8CAAFA, RTL)
{
    SOE_AT(0xAAFA);
    r->p |= SOE_M;
    soe_set_a8(r, (uint8_t)(SOE_A8(r) + 1u));
    DP8(r, 0x12u) = SOE_A8(r);
    r->x = 0u;
    soe_nz8(r, SOE_A8(r));
    for (;;) {
        SOE_AT_LOOP(0xAB05, r);
        soe_set_a8(r, RAM8(AUDIO_CHAN_VOL_ATTEN_ADDR + r->x));
        soe_cmp8(r, SOE_A8(r), DP8(r, 0x12u));
        if ((int8_t)(SOE_A8(r) - DP8(r, 0x12u)) >= 0) {
            SOE_AT(0xAB0D);
            r->p &= (uint8_t)~SOE_M;
            return;
        }
        SOE_AT(0xAB04);
        r->x++;
        soe_nz16(r, r->x);
    }
}
