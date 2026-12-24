/*
 * $90:80D2 entity_anim_frame_advance_step, RTL, 16-bit A, 16-bit X and Y.
 * Entity sprite animation frame counter step.
 *
 * Core sprite animation step routine that increments the frame counter in the entity record, advancing the animation
 * playback position for characters, NPCs, and visual effects.
 *
 * Drafted from the asm by tools/c-to-rom/draft.mts; the description is the knowledge entry's (likely).
 */
#include "soe.h"
#include "soe_ram.h"

SOE_BIND(entity_anim_frame_advance_step, 0x9080D2, RTL)
{
    uint8_t before;
    uint8_t before_2;
    bool kept;

    SOE_AT(0x80D2);
    ABSI16(r, 0x000Eu, r->y)++;
    r->x = ABSI16(r, DIRECT_PAGE_BLOCK_ADDR, r->y);
    DP16(r, 0x5Du) = r->x;
    r->p |= SOE_M;
    DP8(r, 0x5Fu) = ABSI8(r, 0x0002u, r->y);
    r->a = r->d;
    soe_set_a8(r, LONG8(SOE_DPPTR(r, 0x5Du)));
    before = SOE_A8(r);
    SOE_AT(0x80E7);
    DP16(r, 0x5Du) = (uint16_t)(r->x + 1u);
    soe_set_a8(r, (uint8_t)(before << 1));
    r->x = r->a;
    SOE_LOAD(0x80E9, r->x);
    soe_nz16(r, r->x);
    soe_carry(r, (before & 0x80u) != 0);
    if ((before & 0x80u) == 0) {
        do {
            SOE_AT_LOOP(0x80EC, r);
            soe_call_rts(0x900000u | LONG16(0x900000u | (0x8000u + r->x)), r);
            r->a = r->d;
            soe_set_a8(r, LONG8(SOE_DPPTR(r, 0x5Du)));
            before_2 = SOE_A8(r);
            DP8(r, 0x5Du)++;
            soe_set_a8(r, (uint8_t)(before_2 << 1));
            soe_carry(r, (before_2 & 0x80u) != 0);
            if (DP8(r, 0x5Du) == 0) {
                SOE_AT(0x80F7);
                DP8(r, 0x5Eu)++;
            }
            SOE_AT(0x80F9);
            r->x = r->a;
            SOE_LOAD(0x80F9, r->x);
            kept = r->p & SOE_C;
            soe_nz16(r, r->x);
        } while (!kept);
    }
    SOE_AT(0x80FC);
    soe_call_rts(0x900000u | LONG16(0x900000u | (0x8000u + r->x)), r);
    ABSI8(r, 0x0005u, r->y)--;
    r->x = r->y;
    soe_nz8(r, ABSI8(r, 0x0005u, r->y));
    if (ABSI8(r, 0x0005u, r->y) == 0) {
        SOE_AT(0x8108);
        ABSI8(r, 0x0005u, r->x) = 1u;
        soe_set_a8(r, 1u);
        r->p &= (uint8_t)~SOE_M;
        r->a = DP16(r, 0x5Du);
        ABSI16(r, DIRECT_PAGE_BLOCK_ADDR, r->x) = r->a;
        soe_nz16(r, r->a);
        return;
    }
    SOE_AT(0x8105);
    r->p &= (uint8_t)~SOE_M;
}
