/*
 * $90:878C alchemy_icon_palette_greyout_check, RTS, 8-bit A, 16-bit X and Y.
 * Ring-menu formula icon disabled palette validator (animation opcode 0x56).
 *
 * Animation opcode `0x56` execution handler for ring menu formula icons. Evaluates whether the player possesses
 * sufficient ingredients by calling `$91:CE38`. If available casts is zero, assigns the disabled greyscale palette
 * `$D0:A8EB` into entity `+$0C` to grey out the formula icon; otherwise preserves the normal vibrant palette. Full
 * disassembly and clean C reconstruction: `docs/disassembly/combat/alchemy-xp-growth.md`.
 *
 * Drafted from the asm by tools/c-to-rom/draft.mts; the description is the knowledge entry's (confirmed).
 */
#include "soe.h"
#include "soe_ram.h"

SOE_BIND(alchemy_icon_palette_greyout_check, 0x90878C, RTS)
{
    uint8_t caller_db;
    uint16_t saved_y;

    SOE_AT(0x878C);
    r->p &= (uint8_t)~SOE_M;
    r->a = LONG16(SOE_DPPTR(r, 0x5Du));
    DP16(r, 0x5Du) += 2u;
    r->x = ABS16(r, ALCHEMY_RING_BROWSE_MODE_ADDR);
    soe_nz16(r, r->x);
    if (r->x != 0) {
        SOE_AT(0x87B7);
        r->p |= SOE_M;
        soe_carry(r, true);
        return;
    }
    SOE_AT(0x879B);
    caller_db = r->db;
    r->db = 0x80u;
    soe_nz8(r, 0x80u);
    soe_call_rtl(0x91CE38u, r);   /* alchemy_formula_calc_available_casts */
    r->db = caller_db;
    soe_cmp16(r, r->a, 1u);
    if ((int16_t)(r->a - 1u) >= 0) {
        SOE_AT(0x87B7);
        r->p |= SOE_M;
        soe_carry(r, true);
        return;
    }
    SOE_AT(0x87AB);
    saved_y = r->y;
    SOE_PUSH(0x87AB, saved_y);
    r->a = 0xA8EBu;
    soe_nz16(r, r->a);
    soe_call_rtl(0x90CEEDu, r);   /* sprite_vram_3slot_cache_alloc */
    ABSI16(r, 0x000Cu, saved_y) = r->a;
    r->y = saved_y;
    soe_nz16(r, r->y);
    SOE_AT(0x87B7);
    r->p |= SOE_M;
    soe_carry(r, true);
}
