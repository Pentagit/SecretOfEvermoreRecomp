/* Reconstructed from Secret of Evermore (USA) [$90CD80..$90CDD9].
 * Verification: Gate G1 (reference + fuzzed wram, regs, P).
 */

#include "soe.h"
#include "soe_ram.h"

void palette_steal_slot_4_bind(soe_regs r);   /* $90:CE92 */

static inline void set_nz16(soe_regs r, uint16_t v) {
    r->p = (uint8_t)((r->p & ~(SOE_FLAG_N | SOE_FLAG_Z)) |
                     (v == 0 ? SOE_FLAG_Z : 0) |
                     ((v & 0x8000u) ? SOE_FLAG_N : 0));
}

static inline void cmp16(soe_regs r, uint16_t a, uint16_t b) {
    uint16_t d = (uint16_t)(a - b);
    r->p = (uint8_t)((r->p & ~(SOE_FLAG_N | SOE_FLAG_Z | SOE_FLAG_C)) |
                     (a >= b ? SOE_FLAG_C : 0) |
                     (d == 0 ? SOE_FLAG_Z : 0) |
                     ((d & 0x8000u) ? SOE_FLAG_N : 0));
}

SOE_ENTRY_DB(sprite_palette_allocator, 0x90CE20)

/* The body is a draft (tools/c-to-rom/draft.mts --replace): the hand-written one was off where the recordings do not go
 * (the recomp's bind check: registers, flags or clocks). */
SOE_BIND(sprite_palette_allocator, 0x90CD80, RTL)
{
    uint16_t saved_y;
    uint16_t saved_a;

    SOE_AT(0xCD80);
    r->x = 8u;
    soe_cmp16(r, r->a, ABSI16(r, SOUND_COMMAND_MAILBOX_ADDR, 8u));
    if (r->a == ABSI16(r, SOUND_COMMAND_MAILBOX_ADDR, 8u)) {
        SOE_AT(0xCDA8);
        return;
    }
    SOE_AT(0xCD88);
    r->x = 0x000Au;
    soe_cmp16(r, r->a, ABSI16(r, SOUND_COMMAND_MAILBOX_ADDR, 0x000Au));
    if (r->a == ABSI16(r, SOUND_COMMAND_MAILBOX_ADDR, 0x000Au)) {
        SOE_AT(0xCDA8);
        return;
    }
    SOE_AT(0xCD90);
    r->x = 0u;
    soe_cmp16(r, r->a, ABSI16(r, SOUND_COMMAND_MAILBOX_ADDR, 0u));
    if (r->a == ABSI16(r, SOUND_COMMAND_MAILBOX_ADDR, 0u)) {
        SOE_AT(0xCDA8);
        return;
    }
    SOE_AT(0xCD98);
    r->x = 2u;
    soe_cmp16(r, r->a, ABSI16(r, SOUND_COMMAND_MAILBOX_ADDR, 2u));
    if (r->a == ABSI16(r, SOUND_COMMAND_MAILBOX_ADDR, 2u)) {
        SOE_AT(0xCDA8);
        return;
    }
    SOE_AT(0xCDA0);
    r->x = 4u;
    soe_cmp16(r, r->a, ABSI16(r, SOUND_COMMAND_MAILBOX_ADDR, 4u));
    if (r->a != ABSI16(r, SOUND_COMMAND_MAILBOX_ADDR, 4u)) {
        SOE_AT(0xCDA9);
        saved_y = r->y;
        SOE_PUSH(0xCDA9, saved_y);
        saved_a = r->a;
        SOE_PUSH(0xCDAA, saved_a);
        soe_call_rtl(0x90CE20u, r);   /* oam_dynamic_sprite_palette_slot_release */
        r->x = 8u;
        if (ABS16(r, PALETTE_CYCLE_STEP_3_ADDR) != 0) {
            SOE_AT(0xCDB7);
            r->x = 0x000Au;
            if (ABS16(r, PALETTE_CYCLE_STEP_4_ADDR) != 0) {
                SOE_AT(0xCDBF);
                r->x = 0u;
                if (ABS16(r, SOUND_COMMAND_MAILBOX_ADDR) != 0) {
                    SOE_AT(0xCDC7);
                    r->x = 2u;
                    if (ABS16(r, PALETTE_CYCLE_STEP_0_ADDR) != 0) {
                        SOE_AT(0xCDD7);
                        r->a = saved_a;
                        r->y = saved_y;
                        soe_nz16(r, r->y);
                        palette_steal_slot_4_bind(soe_pass(r));
                        return;
                    }
                }
            }
        }
        SOE_AT(0xCDCF);
        ABSI16(r, SOUND_COMMAND_MAILBOX_ADDR, r->x) = saved_a;
        r->a = saved_a;
        r->y = saved_y;
        soe_nz16(r, r->y);
        soe_call_rtl(0x90CF3Au, r);   /* load_sprite_palette */
        return;
    }
    SOE_AT(0xCDA8);
}
