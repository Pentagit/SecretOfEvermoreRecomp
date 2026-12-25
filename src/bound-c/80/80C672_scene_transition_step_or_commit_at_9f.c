/*
 * $80:C672 scene_transition_step_or_commit_at_9f, RTS, 16-bit A, 16-bit X and Y.
 * Scene transition step counter advance and completion check.
 *
 * Advances the scene transition progress counter `$14BA`. When the counter reaches threshold `$009F` (159 steps), jumps
 * to `$80:E002` to commit room/map loading and finalize screen fading.
 *
 * Drafted from the asm by tools/c-to-rom/draft.mts; the description is the knowledge entry's (confirmed).
 */
#include "soe.h"
#include "soe_ram.h"

SOE_BIND(scene_transition_step_or_commit_at_9f, 0x80C672, RTS)
{
    uint16_t before;

    SOE_AT(0xC672);
    r->a = ABS16(r, MODE7_SCENE_TRANSITION_STEP_ADDR);
    soe_cmp16(r, r->a, 0x009Fu);
    if (r->a != 0x009Fu) {
        SOE_AT(0xC67D);
        ABS16(r, MODE7_SCENE_TRANSITION_STEP_ADDR)++;
        soe_nz16(r, ABS16(r, MODE7_SCENE_TRANSITION_STEP_ADDR));
        return;
    }
    SOE_AT(0xC67A);
    SOE_AT(0xE002);
    DP16(r, 0x02u) = ((ABS16(r, MODE7_CENTER_X_ADDR) >> 3) + 1u) & 0x007Fu;
    r->a = ABS16(r, MODE7_CENTER_Y_ADDR) >> 2;
    before = r->a;
    r->a = ((before >> 1) + 1u) & 0x007Fu;
    DP16(r, 0x04u) = r->a;
    r->p |= SOE_M;
    r->x = 0xE061u;
    soe_nz16(r, r->x);
    soe_carry(r, (before & 1u) != 0);
    for (;;) {
        SOE_AT_LOOP(0xE02A, r);
        soe_set_a8(r, ABSI8(r, DIRECT_PAGE_BLOCK_ADDR, r->x));
        soe_cmp8(r, SOE_A8(r), DP8(r, 0x02u));
        if ((int8_t)(SOE_A8(r) - DP8(r, 0x02u)) < 0) {
            SOE_AT(0xE031);
            soe_set_a8(r, ABSI8(r, 0x0001u, r->x));
            soe_cmp8(r, SOE_A8(r), DP8(r, 0x04u));
            if ((int8_t)(SOE_A8(r) - DP8(r, 0x04u)) < 0) {
                SOE_AT(0xE038);
                DP8(r, 0x02u)--;
                DP8(r, 0x04u)--;
                soe_set_a8(r, ABSI8(r, 0x0002u, r->x));
                soe_cmp8(r, SOE_A8(r), DP8(r, 0x02u));
                if ((int8_t)(SOE_A8(r) - DP8(r, 0x02u)) >= 0) {
                    SOE_AT(0xE043);
                    soe_set_a8(r, ABSI8(r, 0x0003u, r->x));
                    soe_cmp8(r, SOE_A8(r), DP8(r, 0x04u));
                    if ((int8_t)(SOE_A8(r) - DP8(r, 0x04u)) >= 0) {
                        break;
                    }
                }
                SOE_AT(0xE021);
                DP8(r, 0x02u)++;
                DP8(r, 0x04u)++;
            }
        }
        SOE_AT(0xE025);
        r->x += 5u;
        soe_nz16(r, r->x);
    }
    SOE_AT(0xE04A);
    r->a = r->d;
    soe_set_a8(r, ABSI8(r, 0x0004u, r->x));
    soe_nz8(r, SOE_A8(r));
    if ((int8_t)SOE_A8(r) < 0) {
        SOE_AT(0xE057);
        r->p &= (uint8_t)~SOE_M;
        RAM16(MODE7_FLIGHT_STATUS_FLAG_ADDR) = 0xFFFFu;
        r->a = 0xFFFFu;
        soe_nz16(r, r->a);
        return;
    }
    SOE_AT(0xE050);
    r->p &= (uint8_t)~SOE_M;
    RAM16(MODE7_FLIGHT_STATUS_FLAG_ADDR) = r->a;
}
